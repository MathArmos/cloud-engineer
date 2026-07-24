# Caderno — Manage Sessions and State (ADK · Google Skills)

> Fonte: Google Skills — submódulo sobre **estado de sessão** da trilha *Develop Agents with Agent Development Kit (ADK)* (Path 3). Referência da doc oficial: <https://google.github.io/adk-docs/sessions/state.md>.
> Submódulo **prático** (hands-on em ADK/Python) sobre como um agente lembra e rastreia informação entre turnos: **session state**, **templating `{var}`** e **namespaces de estado** (`temp:`/`user:`/`app:`).
> Caderno de estudo paralelo ao material ACE — **não é conteúdo de prova**.

---

## Visão geral

A pergunta central do submódulo: **como o agente lembra e usa informação ao longo da conversa, e como o seu código consulta esses valores?** A resposta tem três peças:

| Lição | Mecanismo | Dimensão que controla | Ideia central |
|-------|-----------|-----------------------|---------------|
| L1 | `session.state` + `output_key` | **Memória estruturada acessível ao código** | Dicionário chave-valor que persiste por turno; `output_key` salva a resposta do agente automaticamente |
| L2 | Templating `{var}` na `instruction` | **Injeção do state no prompt** | O ADK substitui `{key}` pelo valor de `session.state["key"]` antes de chamar o LLM |
| L3 | Namespaces (`temp:`/`user:`/`app:`) | **Tempo de vida e escopo do dado** | Prefixos definem por quanto tempo o valor persiste — turno, sessão, usuário ou app |

Fio condutor: **state ≠ histórico de conversa.** O histórico dá contexto ao LLM; o state guarda valores exatos que o **código** lê para tomar decisões programáticas. Os dois se complementam.

---

## Lição 1 — Session State (`session.state` + `output_key`)

### O problema
O histórico de conversa é texto: ótimo como contexto para o LLM, mas o **código não consegue consultar** valores exatos (`if state.get("name"):`). É preciso uma camada estruturada.

### O que é
`session.state` é um **dicionário Python** de pares chave-valor, acessível após rodar o agente via `Runner`. Serve para personalizar a interação, rastrear progresso de tarefa multi-turno, acumular dados e tomar decisões informadas.

```python
from google.adk.agents import LlmAgent
from google.adk.runners import Runner
from google.adk.sessions import InMemorySessionService

agent = LlmAgent(
    model="gemini-2.5-flash",
    instruction="Extract the user's name. Return ONLY the name.",
    output_key="user_name",   # salva a resposta final em state["user_name"]
)

session_service = InMemorySessionService()
session = session_service.create_session(app_name="my_app", user_id="user1")
runner = Runner(agent=agent, app_name="my_app", session_service=session_service)
runner.run(user_id="user1", session_id=session.id, new_message="My name is Alex")

print(session.state)                          # {'user_name': 'Alex'}
print(session.state.get("user_name", "Guest"))  # leitura segura com default
```

### State vs. histórico de conversa

| Característica | Histórico de conversa | Session state |
|---|---|---|
| O que é | Mensagens de texto (usuário + agente) | Dicionário chave-valor |
| LLM pode ler | ✅ (automático) | ✅ (via templating `{var}`, L2) |
| Código pode consultar | ❌ | ✅ (`session.state.get("key")`) |
| Usar para | Contexto para o LLM | Valores exatos para o código |

> **Não use state** apenas para dar contexto ao LLM — o histórico já faz isso. Use quando o **código** precisa do valor exato.

### `output_key`
Da doc: *"Se definida, o conteúdo de texto da resposta final do agente é salvo automaticamente no state da sessão sob essa chave."* É a forma mais simples de persistir a saída do agente sem código manual — essencial para passar resultados entre agentes/etapas de um workflow.

### Pontos-chave
1. State é dicionário: `session.state`.
2. Use `.get(key, default)` para leitura segura.
3. State persiste por **todos os turnos da mesma sessão**.
4. O código consulta o state para decidir o roteamento/fluxo.

---

## Lição 2 — State Templating com `{var}`

### O problema
Como tornar a `instruction` dinâmica sem reescrever o código do agente a cada valor novo?

### Como funciona
Da doc: *"Envolva a chave entre chaves: `{key}`. O framework substitui o placeholder pelo valor de `session.state['key']` antes de passar a instrução ao LLM."* É a **forma recomendada** de dar contexto ao agente.

```python
session.state["user_name"] = "Alex"
session.state["user_language"] = "Spanish"

agent = LlmAgent(
    model="gemini-2.5-flash",
    instruction="Hello {user_name}. Please respond in {user_language}.",
)
# O LLM recebe: "Hello Alex. Please respond in Spanish."
```

A resolução acontece **antes de cada invocação**, com os valores **atuais** do state, e é **case-sensitive** (`{name}` ≠ `{Name}`).

### Sintaxe opcional (previne erro)

| Sintaxe | Comportamento se a chave faltar |
|---------|---------------------------------|
| `{var}` | **Erro** (modo estrito — chave obrigatória) |
| `{var?}` | Resolve para `""` (vazio) |
| `{var?default text}` | Usa `"default text"` |
| `{premium_user?You have premium access.}` | Bloco condicional: o texto **só aparece** se a chave existir e for truthy |

```python
instruction = """
You are a friendly assistant.
- Name: {user_name?there}
- Language: {user_language?English}
{membership_tier?Your membership level is: {membership_tier}}
Respond in {user_language?English}.
"""
# Sem state → "Hello there..."; com state parcial/completo → adapta sozinho.
```

> **Insight-chave:** templating torna a instrução dinâmica **sem mudar o código** do agente. A sintaxe opcional é o que evita quebrar quando um campo não foi preenchido.

---

## Lição 3 — State Namespaces (`temp:` / sessão / `user:` / `app:`)

### O problema
Nem todo dado deve viver pelo mesmo tempo. Um passo intermediário não deveria sobreviver ao turno; uma preferência de idioma deveria sobreviver à conversa toda.

### A solução: prefixos definem escopo + persistência

| Namespace | Prefixo | Tempo de vida | Escopo | Exemplo |
|---|---|---|---|---|
| Temporary | `temp:` | Só o turno (invocação) atual | Descartado após a invocação | `temp:current_step = "validating"` |
| Session | *(nenhum)* | Conversa atual | Perdido quando a sessão termina | `topic = "refunds"` |
| User | `user:` | Todas as sessões do usuário | Persiste entre conversas (`user_id`) | `user:theme = "dark"` |
| App | `app:` | Global p/ todos os usuários | Persiste por toda a aplicação (`app_name`) | `app:api_url = "..."` |

> **Persistência ≠ escopo.** Mesmo `user:`/`app:` se perdem no restart com `InMemorySessionService`; só persistem de verdade com `SessionService` durável (`Database`, `VertexAI`). O prefixo controla o **escopo**; o serviço controla a **durabilidade**.

### Comportamento observado (teste dos 4 namespaces)
```
Turno 1 → temp:step some | topic/​user:theme/​app:version persistem
Turno 2 (mesma sessão) → topic ainda existe
Nova sessão (mesmo user) → topic some; user:theme e app:version persistem
```

### Árvore de decisão — por quanto tempo o dado precisa viver?
- Só **agora** (turno atual)? → `temp:`
- Só **esta conversa**? → sessão (sem prefixo)
- Em **todas as conversas deste usuário**? → `user:`
- **Global** para todos? → `app:`

> **Boa prática:** use o **escopo mais estreito** necessário. Não persista dado por mais tempo que o preciso — vira lixo de estado.

Todos os namespaces funcionam com o templating da L2: `{app:name?MyApp}`, `{user:language?English}`, `{topic?none}`, `{temp:step?start}`.

---

## Quizzes / pontos que caem em prova

> Documentado pós-conclusão das lições.

- **State vs. histórico?** → Histórico = contexto p/ o LLM (não consultável por código); state = valores exatos consultáveis via `session.state.get()`.
- **Função do `output_key`?** → Salva automaticamente a resposta final do agente no state sob a chave dada.
- **Leitura segura do state?** → `session.state.get(key, default)`.
- **`{var}` vs `{var?}`?** → `{var}` dá **erro** se a chave faltar; `{var?}` resolve para vazio; `{var?default}` usa o default.
- **Quando o templating é resolvido?** → **Antes de cada invocação**, com os valores atuais do state (case-sensitive).
- **Prefixo que sobrevive a sessões diferentes do mesmo usuário?** → `user:`.
- **`temp:` persiste entre turnos?** → Não — é descartado ao fim da invocação.
- **Persistência depende só do prefixo?** → Não — depende do `SessionService` (`InMemory` perde no restart até para `user:`/`app:`).

---

## Conexão com os produtos do usuário

O **Guardian Agent** (`backend-portaria`) não usa o ADK Python, mas os três mecanismos têm equivalente direto — e algumas armadilhas específicas do nosso multi-tenant.

**L1 — Session state.** A distinção "histórico vs. state" já existe no projeto: o histórico ≈ o que o `ConversationService` monta e envia ao Gemini (sujeito ao token budget da Fase 7); o "state" ≈ valores estruturados que o *código* consulta fora do LLM (`residentId`, `callerRole`, `tenantId` no `context`, + o módulo `session`). Lição central: **nunca guardar no histórico do LLM um valor que o código precisa ler com exatidão** — vale para qualquer fluxo multi-turno novo (ex.: rastrear etapa de pré-cadastro ou de abertura de ocorrência).

**L2 — Templating `{var}`.** O `SystemPromptBuilder` já faz à mão o que o `{var}` automatiza: injeta regras do condomínio, FAQ, dados do residente/síndico e `callerRole` na instrução de sistema. Transferível:
- **Defaults seguros (`{var?default}`)** — sempre ter fallback para campo opcional ausente, nunca injetar `undefined`/`null` no prompt (= o erro do modo estrito `{var}`).
- **Blocos condicionais (`{premium?...}`)** — seções que só aparecem com dado (bloco de regras só quando `condominiumRules` está populado; bloco de síndico só quando `callerRole === 'SYNDIC'`). Hoje feito com `if` em TS — mesma ideia.
- **Segurança:** valores interpolados vêm de dados do tenant → lembrar do **TM-001 (delimitadores)**. Injetar valor de contexto direto na instrução é exatamente o vetor de prompt injection que os delimitadores mitigam.

**L3 — Namespaces.** A taxonomia de tempo de vida mapeia assim:

| Namespace ADK | Equivalente no Guardian |
|---|---|
| `temp:` | Variáveis locais dentro de uma execução do `WhatsAppWorker`/`ToolExecutorService` — vivem só no processamento da mensagem. |
| sessão | Módulo `session` + janela de conversa por telefone (rate limit sliding window, histórico de turnos) no Redis (volátil). |
| `user:` | Dados do `Resident`/`Syndic` no Postgres — perfil/preferências que persistem entre todas as conversas daquele telefone. **É o nosso "user state", já durável.** |
| `app:` | Config por `tenant`/condomínio (`condominiumRules`, FAQ, feature flags) + `ConfigModule` (env). |

Armadilhas específicas:
- **Princípio do escopo mais estreito:** não promover estado de turno para o Postgres "por garantia" — vira lixo de estado e risco LGPD. Se é `temp:`, mantém em memória do worker.
- **Multi-tenant:** o `app:` do ADK é global para a app inteira. No Guardian o análogo correto é **por tenant, nunca global** — um valor "app-scoped" que vaze entre condomínios **é** uma falha de isolamento (vide audits de tenant isolation). Todo "app state" nosso carrega `tenantId`.
- **Persistência ≠ escopo:** o ADK separa as duas (`InMemory` perde no restart). No Guardian: sessão vive em Redis (tolera perda) e user/app no Postgres (durável) — vale ser explícito sobre qual estado tolera perda no restart.

Resumo: este submódulo é o vocabulário formal (ADK) das decisões que o Guardian já tomou no `ConversationService` + `SystemPromptBuilder` + módulo `session`.

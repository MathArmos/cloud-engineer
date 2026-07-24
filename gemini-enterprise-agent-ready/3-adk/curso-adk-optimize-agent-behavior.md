# Caderno — Optimize Agent Behavior (ADK · Google Skills)

> Fonte: Google Skills — submódulo **"Optimize Agent Behavior"** da trilha *Develop Agents with Agent Development Kit (ADK)* (Path 3). Código de origem dos arquivos: `T-DEVAGENTOPT`.
> Submódulo **prático** (hands-on em ADK/Python) sobre os quatro botões que moldam o comportamento de um `LlmAgent`: **instrução, saída estruturada, modelo/geração e planejamento**.
> Caderno de estudo paralelo ao material ACE — **não é conteúdo de prova**.

---

## Visão geral

O submódulo responde a uma pergunta central: **como controlar o comportamento de um agente sem reescrever o agente?** A resposta são quatro parâmetros do `LlmAgent`, cada um cobrindo uma dimensão:

| Lição | Parâmetro | Dimensão que controla | Ideia central |
|-------|-----------|----------------------|---------------|
| L1 | `instruction` | **Como o agente pensa/se comporta** | 5 padrões reutilizáveis (Identidade, Missão, Metodologia, Limites, Exemplos) |
| L2 | `output_schema` + `output_key` | **Formato da saída** | Pydantic `BaseModel` força JSON válido; `output_key` salva no state |
| L3 | `generate_content_config` | **Modelo e parâmetros de geração** | Pro p/ baseline, Flash p/ produção; temperature/safety/sampling |
| L4 | `planner` | **Profundidade de raciocínio** | `BuiltInPlanner` liga o *thinking* do Gemini para problemas multietapa |

Fio condutor: a documentação do ADK diz que `instruction` é **o parâmetro mais crítico** para moldar comportamento — as outras três lições são ajustes finos sobre ele.

---

## Lição 1 — Instruções estruturadas

### O problema
Instruções vagas ("seja útil") produzem comportamento inconsistente. A solução do ADK é **instrução estruturada em markdown** (headings/listas melhoram a compreensão do LLM).

### O que `instruction` deve definir (4 elementos)
1. **Tarefa/objetivo principal** — o que o agente realiza.
2. **Personalidade/persona** — como ele se apresenta.
3. **Restrições de comportamento** — o que nunca deve fazer.
4. **Formato de saída** — como as respostas se estruturam.

A `instruction` pode ser uma **string** (mais comum), um **template** com `{var}` para injeção de state, ou uma **função** que retorna string (avançado).

### Os 5 padrões (combináveis)

| # | Padrão | Template | Para que serve |
|---|--------|----------|----------------|
| 1 | **Identidade** | `Você é [Nome], um(a) [Cargo] com [Experiência].` | Persona/tom consistentes, estabelece autoridade |
| 2 | **Missão** | `[Objetivo] ao mesmo tempo em que [restrição/qualidade].` | Foco no objetivo, evita *scope creep* |
| 3 | **Metodologia** | `# Como Você Trabalha` + 3-5 passos `**Verbo** - [o que envolve]` | Fluxo de trabalho previsível e depurável |
| 4 | **Limites (Boundaries)** | seções de Escopo / Qualidade / Privacidade | Anti-alucinação + segurança específica do papel |
| 5 | **Exemplos (few-shot)** | `Quando [cenário]: User: "..." You: "..."` | LLM faz *pattern-match* do tom e formato desejados |

### Padrão 4 em detalhe (o mais relevante p/ segurança)
As três subseções típicas:
- **Limites de escopo:** nunca agir fora do domínio / prometer o que não cumpre / tocar dado sensível.
- **Limites de qualidade:** sempre basear em dados/ferramentas; nunca fabricar; admitir incerteza; nunca adivinhar.
- **Limites de privacidade/segurança:** nunca vazar dado protegido; nunca pedir dado inapropriado; sempre manter padrões de proteção.

> **Insight-chave:** os limites em nível de instrução **operam SOBRE** as configurações de segurança do LLM — somam uma camada de controle específica do papel, **não substituem nem conflitam** com o *safety* do modelo. (Foi exatamente a pergunta do quiz.)

### Hands-on (resumo)
Agente "Alex Chen, Especialista Sênior de Suporte" combinando os 5 padrões: identidade + missão (resolver problemas técnicos) + metodologia (Acolher → Esclarecer → Resolver → Verificar) + boundaries (nunca dar senha, nunca falar de outro cliente, escalar billing/produto/eng/segurança) + few-shots (login, fora de escopo, teste de limite, info insuficiente). Testar com `adk web`.

### Boas práticas ADK p/ instruções
Ser claro e específico · usar markdown · dar exemplos few-shot (crítico p/ edge cases, tom e formato) · explicar **quando e por que** usar cada ferramenta.

---

## Lição 2 — Saída estruturada com Pydantic

### O problema
Texto livre é difícil de fazer *parse* com segurança. A solução é **forçar JSON** via schema.

### Como funciona
Define-se um **Pydantic `BaseModel`** e passa-se a **classe** (não instância) para `output_schema`. A resposta final do agente passa a ser obrigatoriamente um JSON em conformidade; respostas inválidas são **rejeitadas automaticamente**.

```python
from pydantic import BaseModel, Field

class ProductInfo(BaseModel):
    product_name: str = Field(description="Nome do produto")
    price: float = Field(description="Preço em USD")
    storage: str = Field(description="Capacidade de armazenamento")
    color: str = Field(default="Not specified", description="Cor, se mencionada")

root_agent = LlmAgent(
    model="gemini-2.5-flash",
    instruction="""...responda APENAS com JSON no formato {...}, sem texto extra.""",
    output_schema=ProductInfo,        # força esta estrutura exata
    output_key="extracted_product"    # salva em session.state["extracted_product"]
)
```

### Regras que caem em prova
- **Deve herdar de `BaseModel`** — dicionários (`{"name": "string"}`) ou classes comuns **não funcionam**.
- **Passe a classe**, não a instância: `output_schema=ProductInfo`.
- Use `Field(description=...)` — ajuda o LLM a entender cada campo.
- **A instrução ainda precisa orientar o formato JSON** — o `output_schema` valida, mas você diz ao agente *o que* produzir. (Pergunta do quiz: "nada de especial" está **errado**.)
- O schema é um **contrato**: só os campos definidos aparecem. Quer `metadata`/`errors`/paginação? Defina explicitamente.

### `output_key`
Salva a resposta final no **state da sessão** sob a chave dada (`session.state["..."]`). Essencial para passar dados entre agentes em fluxos multiagente.

### Tipos suportados
Básicos (`str`, `int`, `float`, `bool`) · Coleções (`List[T]`, `Dict[str, T]`) · `Optional[T]` (anuláveis) · Aninhados (outros `BaseModel`).

### Por que importa
Saída sempre válida, mesma estrutura toda vez, campos ausentes recebem default, fácil de consumir no código da aplicação.

---

## Lição 3 — Modelo estratégico e `generate_content_config`

### Regra de ouro de seleção de modelo

| Modelo | Quando | Características |
|--------|--------|----------------|
| **Gemini 2.5 Pro** | Prototipagem, baseline de qualidade, criatividade/raciocínio complexo | Contexto 2M tokens; melhor raciocínio |
| **Gemini 2.5 Flash** | Produção de alto volume, custo/velocidade prioritários | ~2x mais rápido, ~10x mais barato, contexto 1M; raciocínio bom p/ tarefas diretas |

> Ao migrar de Pro → Flash, faça **gap analysis** para confirmar que o Flash atende à qualidade exigida.

### `GenerateContentConfig`
Importe de `google.genai`: **`from google.genai import types`**, depois `types.GenerateContentConfig(...)`. (Pergunta do quiz — os imports `google.genai.config`, `google.adk.agents`, `google.generativeai.types` estão **errados**.) Controla `temperature`, `max_output_tokens`, `top_p`, `top_k` e `safety_settings`.

### Temperature (aleatoriedade)

| Faixa | Tipo | Uso |
|-------|------|-----|
| 0.0–0.3 | Determinística | Extração de dados, classificação, fatos |
| 0.4–0.7 | Equilibrada | Suporte, tutoria, conversa geral |
| 0.8–1.0 | Criativa | Escrita criativa, brainstorming, copy |

Agente de extração factual → `temperature=0.1`.

### Safety settings (limiares, do mais ao menos estrito)

| Threshold | Bloqueia |
|-----------|----------|
| `BLOCK_LOW_AND_ABOVE` | **Mais estrito** — até baixa probabilidade |
| `BLOCK_MEDIUM_AND_ABOVE` | Média e alta |
| `BLOCK_ONLY_HIGH` | Só alta probabilidade |
| `BLOCK_NONE` | Sem filtro (não recomendado em produção) |

Categorias: `HARM_CATEGORY_DANGEROUS_CONTENT`, `_HARASSMENT`, `_HATE_SPEECH`, `_SEXUALLY_EXPLICIT`.
> Modelos não-Gemini (Claude, GPT) têm API/parâmetros de safety próprios — consultar a doc do provedor.

### Sampling
- `max_output_tokens` — tamanho máximo da resposta (default varia por modelo).
- `top_p` — *nucleus sampling*: considera tokens que somam os top P% de probabilidade.
- `top_k` — amostra só dos K tokens seguintes mais prováveis.

### Hands-on (resumo)
Dois agentes contrastantes: **factual** (Flash, `temp=0.1`, `max=500`, safety `BLOCK_LOW_AND_ABOVE`) vs **criativo** (Pro, `temp=0.9`, `max=2000`, safety `BLOCK_MEDIUM_AND_ABOVE`). Mesmo prompt → factual repete a mesma resposta; criativo varia a cada execução. Lição: **configure por tarefa, não one-size-fits-all.**

---

## Lição 4 — Planejamento com `BuiltInPlanner`

### O problema
Sem planejamento, o agente dá respostas rasas a problemas que exigem decomposição (ex.: "comprar ou alugar carro?" → resposta genérica, sem contas, sem comparar cenários).

### A solução
O parâmetro **`planner`** (singular, não `planners=`) habilita raciocínio multietapa. `BuiltInPlanner` aproveita o **recurso nativo de *thinking* do Gemini**.

```python
from google.adk.planners import BuiltInPlanner
from google.genai import types

agent = LlmAgent(
    model="gemini-2.5-flash",
    planner=BuiltInPlanner(
        thinking_config=types.ThinkingConfig(
            include_thoughts=True,   # mostra o raciocínio interno na resposta
            thinking_budget=2048     # tokens p/ pensar (512-2048 típico)
        )
    ),
    instruction="Ajude usuários a tomar decisões"  # nota: instrução fica SIMPLES
)
```

### `ThinkingConfig` — os 2 parâmetros

| Parâmetro | O que controla |
|-----------|----------------|
| `include_thoughts` | Se `True`, a resposta **inclui o processo de raciocínio interno** do agente (ótimo p/ debug). Foi a pergunta do quiz. |
| `thinking_budget` | Nº de tokens que o modelo pode usar p/ pensar (**não** entram na resposta final). Mais alto = análise mais profunda; mais baixo = mais rápido. |

> **Insight-chave:** a `instruction` permanece **simples** ("ajude a decidir"). Você **não** precisa escrever "decomponha em fases, considere trade-offs" — o planejamento habilita esse raciocínio estruturado **automaticamente**.

### Os dois planners

| Planner | Para | Saída |
|---------|------|-------|
| **`BuiltInPlanner`** | Modelos **Gemini** (2.0/2.5 Flash/Pro) com *thinking* nativo | Raciocínio natural; visibilidade via `include_thoughts`; profundidade via `thinking_budget` |
| **`PlanReActPlanner`** | Modelos **não-Gemini** sem *thinking*; fluxos *tool-heavy* | Estrutura imposta: `PLANNING → ACTION → REASONING → FINAL_ANSWER` |

### Quando usar planejamento

| Use planejamento ✅ | Pule o planejamento ❌ |
|---------------------|------------------------|
| Problemas multietapa | Perguntas simples e diretas |
| Análise de trade-offs | Buscas factuais rápidas ("capital da França") |
| Decisão complexa | Tarefas de etapa única |
| Depurar o raciocínio do agente | Respostas sensíveis a latência |

> Com o planner ligado, **perguntas simples ainda recebem respostas diretas** — o agente adapta a complexidade à tarefa.

---

## Quizzes (resolvidos)

> Documentado pós-conclusão das lições. Respostas corretas marcadas.

**L1 — Instruções**
- Como os limites em nível de instrução se relacionam com o safety do LLM? → **Operam sobre o safety, somando controle específico do papel** (não substituem nem conflitam).
- 4 elementos que `instruction` deve definir? → **Tarefa principal, personalidade, restrições, formato de saída.**

**L2 — Saída estruturada**
- O que incluir nas instruções ao usar `output_schema`? → **Orientação sobre o formato/estrutura JSON esperados.**
- Função de `output_key`? → **Armazena a resposta final no state da sessão sob a chave dada.**
- Tipo de objeto p/ `output_schema` em Python? → **Uma classe Pydantic `BaseModel`.**

**L3 — Modelo estratégico**
- Import p/ `GenerateContentConfig`? → **`from google.genai import types`**, depois `types.GenerateContentConfig`.
- Threshold mais estrito? → **`BLOCK_LOW_AND_ABOVE`.**
- Temperature p/ extração factual? → **`0.1` (baixa, p/ consistência).**

**L4 — Planejamento**
- O que `include_thoughts` controla? → **Se o raciocínio interno do agente entra na resposta.**
- Quando usar `BuiltInPlanner`? → **Problemas complexos multietapa que exigem raciocínio estruturado.**

---

## Conexão com os produtos do usuário

O **Guardian Agent** (`backend-portaria`) já aplica, em TypeScript/Vertex AI, os quatro botões deste submódulo — útil mapear 1:1:

- **L1 (Instrução):** `SystemPromptBuilder` é exatamente o padrão dos 5 blocos — identidade do porteiro, missão (85% de resolução automática), metodologia, **boundaries de segurança** (TM-001 delimiters, nunca executar bloqueio via tool) e few-shots. A `buildPlatformFaq()` é a Camada 1 do treinamento.
- **L2 (Saída estruturada):** o projeto usa **Structured Outputs** (Fase 5.5) no `MessageDispatcherService`. Equivalente TS do `output_schema`/Pydantic = `responseSchema` do `@google/genai` (ou Yup/Zod). Mesmo conceito de "schema como contrato + validação automática".
- **L3 (Modelo):** o stack roda **Gemini 2.5 Flash via Vertex AI** — exatamente a recomendação "Flash p/ produção de alto volume, custo sensível". Para os fluxos determinísticos (function calling, structured outputs), **temperature baixa** é o ajuste coerente. O equivalente TS de `GenerateContentConfig` é o objeto `generationConfig`/`safetySettings` no `GeminiService`.
- **L4 (Planejamento):** o `BuiltInPlanner`/*thinking* **não** cabe no caminho quente do WhatsApp (adiciona latência e tokens — anti-padrão "tempo real" da tabela). Faz sentido em tarefas **assíncronas**: relatórios para a diretoria e análise de ocorrências (o pivô de "agentes autônomos para informação"), não na resposta em tempo real ao morador.

Resumo: este submódulo é o vocabulário formal (ADK/Python) das decisões que o Guardian já tomou no `ConversationService` + `ToolExecutorService`.

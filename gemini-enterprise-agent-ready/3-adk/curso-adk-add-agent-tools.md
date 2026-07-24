# Caderno — Add Agent Capabilities With Tools (ADK · Google Skills)

> Fonte: Google Skills — submódulo **"Add Agent Capabilities With Tools"** da trilha *Develop Agents with Agent Development Kit (ADK)* (Path 3). Código de origem dos arquivos: `T-DEVAGENTTOOL`.
> Submódulo **prático** (hands-on em ADK/Python) sobre como dar capacidades a um `LlmAgent` via **ferramentas**: tipos de tool, built-in, MCP, custom function tools e o design de instrução que orquestra tudo.
> Caderno de estudo paralelo ao material ACE — **não é conteúdo de prova**.

---

## Visão geral

Um LLM sozinho raciocina mas **não age** nem acessa dado em tempo real. *Tools* resolvem isso. O fio condutor de todo o submódulo:

> **O LLM decide QUANDO chamar e QUAL tool usar; a tool executa O QUE fazer.** O LLM não tem lógica própria dentro da tool — ele só seleciona e interpreta o resultado.

| Lição | Tema | Ideia central |
|-------|------|---------------|
| L1 | **Tools — fundamentos** | processo de 5 passos; 3 tipos de tool |
| L2 | **Built-in Tools** | `google_search`, `BuiltInCodeExecutor`; **1 built-in por agente** |
| L3 | **MCP** | `McpToolset`; Stdio vs SSE; `tool_filter` |
| L4 | **Custom Function Tools** | assinatura + docstring + dict com `status` |
| L5 | **Strategic Instruction Design** | a instrução orquestra: seleção, erro, sequência, escalação |
| Lab | **Currency agent via MCP** | adicionar `get_crypto_price` (Coinbase) a um agente existente |

Decisão de qual tipo usar (resumo que costura as lições):
- Precisa de **busca web / execução de código**? → **built-in**.
- Já existe um **servidor MCP** com a funcionalidade? → **MCP tools**.
- É **lógica de negócio / sistema proprietário** seu? → **custom function tool**.

---

## Lição 1 — Tools (fundamentos)

### Processo de 5 passos
1. **Reasoning** — o LLM percebe que precisa de uma capacidade externa.
2. **Selection** — escolhe *qual* tool, com base em nome + docstring + schema.
3. **Invocation** — chama a tool com os parâmetros.
4. **Observation** — recebe o resultado estruturado.
5. **Finalization** — sintetiza a resposta final ao usuário.

### Os 3 tipos de tool

| Tipo | O que é | Exemplo |
|------|---------|---------|
| **Built-in** | prontas, mantidas pelo time do ADK | `google_search`, `BuiltInCodeExecutor` |
| **Function tools** | funções Python customizadas suas | `calculate_shipping_cost()` |
| **Agent-as-tool** | outro agente especializado como tool | especialista de suporte técnico |

> Em Python o ADK **empacota a função automaticamente** como `FunctionTool` ao passá-la na lista `tools` — não há wrapper manual.

---

## Lição 2 — Built-in Tools

Ferramentas prontas, mantidas pelo ADK.

| Tool | Função | Restrição |
|------|--------|-----------|
| `google_search` | busca web + grounding | só **Gemini 2.0+** |
| `BuiltInCodeExecutor` | executa Python | usa `code_executor=`, **não** `tools=` |
| outras | Vertex AI Search/RAG, BigQuery, Spanner, Bigtable | — |

### Regras que caem em prova
- **Política do Google Search:** se usar grounding, é **obrigatório exibir as sugestões de busca** (`renderedContent` / `rendered_content`) na UI do app.
- **Limite crítico:** só **um** built-in por root/single agent. Não dá pra misturar dois built-in entre si nem built-in com custom tools. Contornos: `bypass_multi_tools_limit=True` (avançado) ou arquitetura multi-agente com `AgentTool`.
- **Quando preferir built-in vs custom:** built-in p/ capacidades comuns (você só importa e usa, manutenção é do ADK); custom p/ lógica específica do negócio (você mantém, controle total).

---

## Lição 3 — MCP (Model Context Protocol)

Padrão aberto criado pela **Anthropic** (nov/2024), hoje sob a Linux Foundation; OpenAI adotou em mar/2025. É o **"USB para ferramentas de IA"** — uma linguagem padronizada para LLMs conversarem com dados/serviços externos.

### Dois padrões de uso
1. **Consumir** servidores MCP existentes (ADK como **client**) — o caso comum.
2. **Expor** tools do ADK via servidor MCP (avançado).

### `McpToolset`
Vai na lista `tools` e **auto-descobre** as tools do servidor.

| Conexão | Quando | Como |
|---------|--------|------|
| `StdioConnectionParams` | dev/local | roda o servidor MCP como **subprocesso local** |
| `SseConnectionParams` | produção | conecta a um **servidor HTTP remoto** |

- **`tool_filter`** — segurança: expõe só um **subconjunto** das tools do servidor (princípio do menor privilégio / só leitura).

---

## Lição 4 — Custom Function Tools

Você escreve uma função Python e ela vira capacidade do agente. **4 passos:** você escreve → ADK inspeciona (nome, docstring, params, type hints) → ADK gera o schema → agente usa.

### Os 4 elementos críticos

**1. Assinatura importa**
- **Nome descritivo** verbo-substantivo: `get_shipping_cost`, não `process()`.
- **Type hints obrigatórios** — sem eles o LLM não sabe que tipos passar.
- **Tipos JSON-serializáveis:** `str, int, float, bool, list, dict`. Evitar classes customizadas, `datetime`, file handles.
- **Sem defaults** — "defaults não são usados de forma confiável pelos modelos"; use todos os parâmetros obrigatórios.

**2. Docstrings são críticas** — a docstring **é** a descrição enviada ao LLM. Template:
```python
def tool_name(param1: type1, param2: type2) -> dict:
    """[Resumo de uma linha].

    [Quando usar esta tool.]

    Args:
        param1 (type1): [descrição]
    Returns:
        dict: On success: {'status': 'success', ...}
              On error:   {'status': 'error', 'error_message': '...'}
    """
```

**3. Retorne dict com `status`** — `'success'` / `'error'` / `'pending'`. O `status` diz ao LLM se deu certo e o que fazer; a `error_message` guia a resposta sem alucinar.

**4. Estado (preview L6)** — tools podem ler/gravar `session.state` via `ctx`. Namespaces: `temp:` (turn) · sem prefixo (sessão) · `user:` (entre sessões) · `app:` (global).

### Múltiplas tools
Liste todas em `tools=[...]`; o agente orquestra em sequência, encadeando o resultado de uma como entrada da próxima. A **instrução guia a ordem** (ex.: travel agent → `search_flights` → `search_hotels` → `calculate_trip_budget`).

---

## Lição 5 — Strategic Instruction Design

Tools boas não bastam — a **instrução** é onde se orquestra. Foca em **quando e como** usar (a docstring cuida do *o quê*).

### Padrões de instrução
| Padrão | Forma |
|--------|-------|
| **Seleção** | "Use X quando ocorrer cenário Y" |
| **Result handling** | "Se status='success' então...; se error então..." |
| **Sequência** | "Primeiro use X p/ verificar, depois use Y p/ agir" |
| **Ação por tipo de erro** | tratamento distinto p/ cada `error_type` |

### Error handling (a doc do ADK exige)
Instrução deve dizer se o agente **tenta de novo, desiste ou pede mais info**. Estratégias:
- **Retry vs. give up:** `temporary_failure` → retry 1x; `not_found` → não repetir, pedir verificação; `permission_denied` → escalar já.
- **Ação por erro:** cada `error_type` → resposta + ação específicas.
- **Graceful degradation:** cadeia de fallback (order_id → email → phone → escalar).

### Agent-as-tool (preview)
Outro agente como tool, p/ subtarefa que exige **raciocínio/instruções próprias** (não lógica determinística). `from google.adk.tools.agent_tool import AgentTool` → `tools=[AgentTool(agent=especialista)]`.

| Aspecto | Function tool | Agent-as-tool |
|---------|---------------|----------------|
| Implementa | lógica predefinida | raciocínio/decisão |
| Ideal p/ | cálculos, lookups, API | subtarefas com julgamento |

### Checklist de qualidade
Tool: nome verbo-substantivo · type hints · docstring completa · `status` no retorno · `error_type` específico. Instrução: seleção · workflow sequencial · ação por erro · critério de escalação · estilo de comunicação.

---

## Lab — Adicionar ferramentas de câmbio a um agente usando MCP

> Lab Qwiklabs (`GML016`, ~20 min). Demonstra na prática o padrão "consumir servidor MCP" da L3: um `currency-agent` que só sabia moedas fiduciárias ganha uma tool de cripto via servidor MCP.

### Arquitetura
Três processos em terminais separados:
1. **Servidor MCP** (`uv run mcp-server/server.py`) — expõe as tools de câmbio.
2. **Servidor A2A** (`uv run uvicorn currency_agent.agent:a2a_app --host localhost --port 10000`).
3. **Agente** (`adk run currency_agent`) — consome o MCP.

### A modificação (Tarefa 3)
Adicionar uma tool no `mcp-server/server.py`:
```python
@mcp.tool()
def get_crypto_price(currency_pair: str = "BTC-USD") -> dict:
    """Obtém o preço atual de um par de criptomoedas."""
    url = f"https://api.coinbase.com/v2/prices/{currency_pair}/spot"
    response = httpx.get(url)
    return response.json()["data"]
```
"Antes": o agente não sabe o preço do Bitcoin. "Depois" (reiniciando MCP + A2A): responde via `get_crypto_price`.

### Armadilhas reais encontradas (vale registrar)
- **`gcloud: command not found`** — o SDK estava instalado em `/root/google-cloud-sdk/bin` mas fora do `PATH`. Fix: `export PATH=$PATH:/root/google-cloud-sdk/bin` (e gravar no `~/.bashrc` p/ valer nos terminais novos). O primeiro comando falhou e derrubou todos os seguintes em cascata (a pasta `currency-agent` nunca foi baixada).
- **`403 PERMISSION_DENIED` no `aiplatform.endpoints.predict`** — a conta **ativa do `gcloud`** estava certa, mas o SDK Python (`google-genai`) usa **ADC**, que por padrão pega a SA do *metadata server* da VM (`student-theia@...`, sem acesso ao projeto). Fix: forçar o ADC para a chave do projeto — `export GOOGLE_APPLICATION_CREDENTIALS=/home/student/currency-agent/keys.json`. **Lição transferível:** `gcloud auth list` ≠ credencial que o SDK usa.
- **Tradução PT-BR do lab quebrou comandos:** "uv executar" → `uv run`; "adk executar agente_de_moeda" → `adk run currency_agent`; "toque .env" → `touch .env`. Sempre usar o comando original.
- **Indentação ao colar a tool:** o lab colou `response = httpx.get(url)` e `return ...` na mesma linha → `SyntaxError`. Separar em duas linhas; conferir `import httpx` no topo.
- **Uma pergunta por vez** no prompt `[user]:` — colar duas linhas faz a segunda cair no bash (`bash: Qual: command not found`).

---

## Quizzes (resolvidos)

> Respostas corretas marcadas.

**L1 — Tools**
- Que informação o LLM usa p/ decidir qual tool acionar? → **nome + docstring + schema dos parâmetros** (e a restrição de **1 built-in por root agent** caiu como item factual no quiz desalinhado).

**L2 — Built-in**
- O que é necessário ao usar o Google Search como grounding? → **exibir as sugestões de busca (search suggestions) na UI**, conforme política do Google.
- Por que escolher built-in em vez de custom? → **capacidades comuns prontas e mantidas pelo ADK** (sem implementar/manter você).

**L3 — MCP**
- Quando preferir MCP a custom function tools? → **quando um servidor MCP preexistente já oferece a funcionalidade.**
- Finalidade do `tool_filter`? → **selecionar um subconjunto das tools do servidor MCP a expor ao agente.**
- Stdio vs SSE? → **Stdio roda o servidor MCP localmente como subprocesso; SSE conecta a um servidor HTTP remoto.**

**L4 — Custom Function Tools**
- Elemento mais importante p/ o LLM saber quando/como usar a tool? → **a descrição da docstring.**
- Por que retornar dict com `status`? → **ajuda o LLM a saber se a tool teve sucesso e decidir a próxima ação.**
- Por que type hints são obrigatórios? → **o ADK gera o schema (que o LLM usa p/ chamar a tool) a partir deles.**

**L5 — Strategic Instruction Design**
- Padrão recomendado p/ uso sequencial? → **especificar explicitamente a sequência na instrução ("First use X, then Y").**
- Por que especificar error handling na instrução? → **o LLM precisa de orientação sobre como responder quando a tool falha/retorna erro.**
- Quando usar agent-as-tool? → **quando a subtarefa exige raciocínio especializado ou instruções diferentes do agente principal.**

---

## Conexão com os produtos do usuário

O **Guardian Agent** (`backend-portaria`) já implementa, em TypeScript/Vertex AI, quase tudo deste submódulo — útil mapear 1:1:

- **L1/L4 (tools + custom functions):** o `ToolExecutorService` é o equivalente do registro de function tools — `registerAccess`, `openControlRequest`, `queryResidentDevice`, etc. A disciplina de **retornar resultado estruturado com status** (em vez de jogar exceção crua no LLM) é exatamente o padrão `{'status': ...}` da L4. Vale auditar se toda tool sinaliza erro de forma que o LLM saiba **recuperar/escalar** em vez de só repetir.
- **L2 (built-in):** o stack **não** usa built-in do ADK (é `@google/genai` + function calling próprio), mas a regra "1 built-in por agente" é um bom argumento de design caso um dia se adote busca/grounding — provavelmente via agente dedicado.
- **L3 (MCP):** o Matheus **já é client MCP** no dia a dia (Claude Code com Linear/Gmail/Calendar). Para o pivô de "agentes autônomos para informação/relatórios", o padrão **consumir servidor MCP** (`McpToolset` + `tool_filter` p/ menor privilégio) é o caminho natural de integração com fontes externas — e o `tool_filter` ecoa as boundaries de segurança que o projeto já leva a sério.
- **L5 (instrução estratégica):** é literalmente o que o `SystemPromptBuilder` + fallbacks do `ToolExecutorService` + `EscalationService` fazem — seleção de tool, tratamento de erro do Situator, sequência (verificar antes de agir) e caminhos de escalação. O porteiro virtual não pode alucinar quando uma integração falha; a L5 formaliza essa disciplina.
- **Lab (MCP currency agent):** as armadilhas de **ADC vs conta gcloud** e **PATH do SDK** são diretamente aplicáveis ao deploy GCP do Guardian — o backend roda keyless/ADC no Vertex AI, então entender que "a credencial ativa do CLI ≠ a credencial do SDK" evita exatamente o tipo de `403 PERMISSION_DENIED` visto no lab.

Resumo: este submódulo é o vocabulário formal (ADK/Python) do que o Guardian já pratica em `ConversationService` + `ToolExecutorService`, e o padrão MCP aponta o caminho para a camada de "agentes de informação" do roadmap.

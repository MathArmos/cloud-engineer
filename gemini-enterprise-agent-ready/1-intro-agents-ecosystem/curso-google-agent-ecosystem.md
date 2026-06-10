# Curso — Introduction to Agents and Google's Agent Ecosystem (T-GCAGNT-B)

> Fonte: Google Skills — "Understand Google Cloud Agents" (T-GCAGNT-B v1.1).
> Curso **prático/ecossistema**: quais produtos do Google Cloud usar para construir, implantar e governar agentes, e onde cada tipo de agente gera valor de negócio.
> **Não é conteúdo ACE** — caderno de estudo paralelo, igual a `curso-ai-agents-fundamentals.md`.

## Como este curso se relaciona com os outros cadernos

| Caderno | Pergunta central | Natureza |
|---------|------------------|----------|
| `curso-ai-agents-fundamentals.md` | *O que é / como funciona / quando usar* | Teórico, agnóstico de produto |
| **`curso-google-agent-ecosystem.md`** (este) | *Onde aplicar + quais produtos Google usar* | Ecossistema Google Cloud |
| `curso-gemini-enterprise.md` (a criar, se quiser) | *Como o Gemini Enterprise funciona por dentro* | Produto específico |

São cursos **diferentes e complementares**: fundamentos → valor de negócio/ferramentas → produto. Não se sobrepõem.

---

## Visão geral das lições

| Lição | Tema | Status |
|-------|------|--------|
| L1 | Enterprise use cases for AI Agents — 6 tipos por impacto de negócio | ✅ documentada |
| L2 | Developing agents with Google Cloud — stack/plataformas Google | ✅ documentada |
| L3 | (a receber, se houver) | ⬜ |
| L4 | (a receber, se houver) | ⬜ |
| Quiz | Quiz final (2 questões, passing 50%) — 2/2 | ✅ |

---

## Lição 1 — Enterprise use cases for AI Agents

### Ideia central
O valor de um agente vem do **impacto de negócio** que ele gera (fechar venda, escrever código melhor, proteger dados), não da tecnologia em si. O curso categoriza agentes pelo valor que criam para a empresa — 6 categorias amplas.

### As 6 categorias de agentes (por impacto de negócio)

| # | Categoria | O que faz | Produto Google típico citado |
|---|-----------|-----------|------------------------------|
| 1 | **Customer service** | Experiências personalizadas; entende e resolve necessidades do cliente | Conversational Agents (Generative Responses, Generative Playbooks) |
| 2 | **Employee productivity** | Automatiza tarefas repetitivas, responde dúvidas de funcionários, edita/traduz conteúdo | Gemini Enterprise (plataforma unificada: busca generativa, automação de workflow, síntese de conteúdo) |
| 3 | **Creative** | Gera conteúdo, imagens e ideias; design, escrita, personalização, campanhas | — |
| 4 | **Code** | Geração de código e assistência; acelera onboarding em novas linguagens/codebases | — |
| 5 | **Data** | Análise de dados complexa; encontra e age sobre insights mantendo integridade factual | — |
| 6 | **Security** | Reforça postura de segurança; previne, detecta e responde ao longo do ciclo de vida da segurança | — |

> **Conexão com KPIs:** cada categoria mapeia para uma métrica que importa (developer velocity, threat response time, etc.). Entender o problema que o agente resolve e como medi-lo garante valor real, não caso de uso hipotético.

### Agentic workflow (componentes → workflow)
Os componentes do agente (**modelo, ferramentas, orquestração, runtime**) se juntam num **agentic workflow**, que está virando central no modo de operar das grandes empresas.

**Caso real — Zebra Technologies (CTO Tom Bianculli):**
- Contexto: Korn Ferry prevê escassez de ~85 milhões de trabalhadores globalmente até o fim da década → necessidade de automação inteligente no front-line (varejo, logística, armazém).
- Produto: **Zebra Companion** (varejo), com 4 agentes:
  1. **Knowledge assistant** — SOPs/políticas/procedimentos da loja na mão do trabalhador.
  2. **Merchandising agent** — garante que a prateleira esteja "guest-ready".
  3. **Sales agent** — venda assistida ao cliente.
  4. **Device agent** — troubleshooting e interoperabilidade do portfólio de dispositivos.
- Usa **Gemini**; combina voz, visão e contexto (wearables) trazendo a interface para a "realidade física".

### Takeaway L1
Customer, employee, creative, data, code e security agents mapeiam diretamente para KPIs do negócio. Saber o problema e a métrica → garante entrega de valor.

---

## Lição 2 — Developing agents with Google Cloud

### Ideia central
Para construir e escalar agentes você precisa de uma **plataforma unificada**. O Google Cloud oferece um **stack de IA em camadas** — de no-code/low-code até frameworks profissionais de código — adequando a ferramenta a *quem constrói* e ao *nível de controle/complexidade* exigido.

### Ofertas por perfil de usuário (3 abas)

**Aba 1 — Ferramentas para business users (no-code):**
- **AppSheet** — transforma planilha em app funcional; descreva o app e ele é gerado (com *Gemini for App Creation*).
- **Agent Designer** (parte do app Gemini Enterprise) e **ADK Visual Agent Builder** — designer visual de workflow.
- **Customer Engagement Suite / Contact Center as a Service (CCaaS)** — business users constroem virtual agents visualmente, especialmente com **Conversational Agents**.

**Aba 2 — Construir mais rápido com assistência (no-code/low-code):**
- **Agent Search** e o **app Gemini Enterprise** — soluções no-code/low-code com embeddings de ponta e hybrid search.
- **Application integrations** — centenas de conexões a fontes de dados/ferramentas governadas em escala global.
- **Opal** e outras interfaces de console — montar agentes/workflows completos ou mix-and-match (híbrido de código + serviços configurados).

**Aba 3 — Frameworks profissionais de código (code-first):**
- **ADK (Agent Development Kit)** — sistemas multi-agente complexos; base de open source, open tools, open LLM, open runtime.
- **Genkit** — qualquer aplicação de IA (além de agentes).
- **Gemini Enterprise Agent Platform** — plataforma centralizada para build, scale, govern e optimize do ciclo de vida ponta-a-ponta.
- Aceleradores: **Gemini Code Assist**, **Jules**, **Firebase Studio**.

### As camadas da plataforma (acordeão)

| Camada | Para quem | O que oferece |
|--------|-----------|---------------|
| **Off-the-shelf (SaaS)** | Usar agentes prontos | App **Gemini Enterprise**: enterprise connectors, knowledge graph, agentes pré-construídos e custom, policy enforcement, descoberta de agentes |
| **Business users** | Construir sem código | **Conversational Agents** (parte do Customer Engagement Suite): runtime gerenciado, analytics integrado, CI/CD, mistura fluxos determinísticos com LLMs |
| **Developer platform** | Controle granular | **Gemini Enterprise Agent Platform**: ADK, Agent Garden, Agent Engine, Gemini API |
| **Enterprise governance** | Atravessa todas | Controles de governança: agentes (no-code ou high-code) operam com segurança, confiabilidade e compliance |

### Detalhe do Gemini Enterprise Agent Platform (developer platform)
- **ADK** — conjunto de ferramentas para devs; tools/integrações via **Agent Garden**; orquestração "outerloop" dos agentes.
- **Agent Runtime (Agent Engine)** — runtime totalmente gerenciado: monitoring, trace logging, **long-term memory**, **session management**, **Example Store** (few-shot examples), **Agentic Autorater** (QA e avaliação de performance).
- **Gemini API** — acesso ao motor multimodal e às ferramentas "inner-loop" (code interpreter, search), com modelos Gemini otimizados para raciocínio/planejamento agêntico.

### Escolhendo a plataforma certa

A melhor depende de **quem constrói** e do **nível de controle/complexidade**:

| Produto | Quando escolher |
|---------|-----------------|
| **App Gemini Enterprise** | Agentes out-of-the-box ou produtividade de funcionário (chat + search). Entrada mais simples para casos internos de time |
| **Conversational Agents** | Low-code, conversa enterprise totalmente gerenciada; bots de voz/chat de atendimento ou assistência a agentes humanos. Ideal p/ multi-turn estruturado |
| **CX Agent Studio** | Plataforma visual para jornadas **não-lineares e multicanal**; state management avançado, troca súbita de tópico (ex.: suporte → vendas), retém contexto entre web chat e telefonia |
| **Gemini Enterprise Agent Platform (ADK)** | Devs que precisam customizar a lógica em código; deploy no Agent Runtime |

Interfaces possíveis para interações user-facing: text chatbots, apps web/mobile custom, experiências em vídeo (Gemini Live API).

### Flashcards de produto (atividade da lição)

| Descrição | Produto |
|-----------|---------|
| UI no-code e hub centralizado para descobrir/criar/rodar agentes focados em produtividade interna do funcionário | **Gemini Enterprise** |
| Framework code-first open-source que simplifica dev ponta-a-ponta de sistemas multi-agente complexos, com controle programático via Python SDK | **Agent Development Kit (ADK)** |
| Plataforma abrangente com tools para grounding em dados corporativos, gestão de lifecycle e deploy num runtime gerenciado chamado Agent Engine | **Vertex AI Agent Builder** |
| Construir apps de IA customer-facing (voz/chat bots) usando modelo visual de fluxo state-machine confiável | **Conversational Agents** |

> ⚠️ Nota de nomenclatura: o curso usa "Vertex AI Agent Builder", "Gemini Enterprise Agent Platform" e "Agent Builder" de forma quase intercambiável para a mesma camada de developer platform — o Google está renomeando essa família. **Agent Engine** = runtime gerenciado; **ADK** = framework client-side.

### Takeaway L2
O stack de IA unificado do Google oferece **múltiplos caminhos** para o mesmo fim — de no-code/low-code a frameworks profissionais e à plataforma que o ADK provê. A escolha é guiada por *quem constrói* × *quanto controle*.

---

## Lição 3 — (a receber)

_Aguardando conteúdo._

---

## Lição 4 — (a receber)

_Aguardando conteúdo._

---

## Quiz (Passing score: 50%) — ✅ 2/2

**Q1. Qual o benefício principal de mapear tipos de agente diretamente a KPIs?**
- ✅ **Correta:** garante que o agente entrega valor de negócio real, em vez de ficar um caso de uso hipotético.
- ❌ "function without human-in-the-loop" — autonomia é característica do agente, não efeito do mapeamento de KPI.
- ❌ "eliminates orchestration" — orquestração é componente essencial; KPI não a remove.
- ❌ "converts high-code into no-code" — sem relação com conversão de código.
- *Origem: Lição 1 (takeaway).*

**Q2. Chefe não-técnico quer criar agente custom sem saber programar — qual categoria no Gemini Enterprise?**
- ✅ **Correta:** **No-code agents** (qualquer pessoa do negócio constrói sem código).
- ❌ Google-built agents — prontos out-of-the-box, não custom.
- ❌ High-code agents — para devs que escrevem código.
- ❌ Third-party partner agents — integram agentes de parceiros externos.
- *Origem: Lição 2 (camada "business users" / tipos de agente).*

> Resultado: 2/2 sem chute. Nenhum flashcard gerado (reservados a erros).

---

## Conexão com os produtos do usuário

O backend `backend-portaria` (Guardian Agent) é um agente **code-first** equivalente ao que o ADK/Agent Platform endereça: orquestração própria (`ConversationService` + `ToolExecutorService`), function calling, memória de sessão, long-term retention (LGPD). Mapeando para o vocabulário deste curso:
- **Categoria de negócio (L1):** principalmente *customer service* + *employee productivity* (atende moradores e síndicos).
- **Camada (L2):** *developer platform* — controle total em código, não no-code. Se um dia migrar para GCP-native, o **Agent Engine** cobriria runtime/session/memory que hoje são feitos à mão (Redis/BullMQ, `MessageRetentionWorker`).
- **Conversational Agents** seria a alternativa "low-code" — descartada porque o Guardian precisa de lógica de negócio custom (tenant isolation, `callerRole`, tools Situator).

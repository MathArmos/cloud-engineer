# Curso — Fundamentos de Agentes de IA (Google Skills)

> Fonte: Google Skills — "Intro to AI Agents" (Developing AI Agents Fundamentals), 4 módulos, ~60 min.
> Curso **teórico** de fundamentos: o que são agentes, como funcionam e quando usar.
> **Não é conteúdo ACE** — documentado aqui como caderno de estudo paralelo. Para o exame de certificação, ver `modulos/`.

---

## Visão geral

O curso responde três perguntas, uma por módulo (mais o módulo de recapitulação):

| Módulo | Pergunta | Ideia central |
|--------|----------|---------------|
| M1 | O que é um agente? | 5 características essenciais; evolução LLM → function calling → agente |
| M2 | Como funciona por dentro? | 3 componentes (modelo, ferramentas, orquestração) + agent loop |
| M3 | Quando usar (e não usar)? | Critérios de decisão; anti-padrões; árvore de decisão |
| M4 | Recapitulação | Analogias, equação do agente, cartão de referência |

---

## Módulo 1 — O que é um agente

### O problema: a lacuna entre saber e fazer

A IA sempre deu **conselho**, mas a **execução** ficava com o humano. Analogia: um consultor de classe mundial que não consegue atender o telefone, mandar e-mail ou apertar um botão por você. Agentes existem para fechar essa lacuna.

### A evolução em 3 etapas

| Etapa | Tecnologia | Capacidade | Limitação |
|-------|-----------|-----------|-----------|
| 1 | LLM API | Só texto | Congelado no tempo, desconectado do mundo; não interage com sistemas externos |
| 2 | LLM + Function Calling | Usa ferramentas | Você orquestra tudo; cada chamada exige instrução explícita |
| 3 | Agente de IA | Persegue objetivos | (adiciona autonomia) |

Progressão: **LLM API → (+ Funções) → Function Calling → (+ Autonomia) → Agente**

Exemplo "reservar viagem para Paris":
- **LLM:** "Aqui está como reservar..." (só conselho)
- **Function Calling:** "Posso buscar voos se você me der as datas, depois hotéis se me der a área..." (capacidade sem autonomia)
- **Agente:** "Achei 3 voos compatíveis com sua agenda, casei com hotéis no seu orçamento, pronto para reservar. Posso prosseguir?"

### Definição (whitepaper do Google)

Um agente de IA generativa é uma aplicação que tenta atingir um objetivo **observando o mundo e agindo sobre ele** usando as ferramentas à disposição. Agentes são autônomos, podem agir sem intervenção humana (sobretudo quando recebem objetivos claros) e podem ser proativos.

### As 5 características essenciais

1. **Comportamento orientado a objetivos (goal-directed)** — trabalham rumo a metas; entendem a diferença entre estado atual e desejado e agem para fechar a lacuna.
2. **Operação autônoma** — dado o objetivo, determinam os passos sozinhos, sem instrução explícita por ação.
3. **Iniciativa proativa** — raciocinam sobre o próximo passo mesmo sem instrução explícita.
4. **Consciência ambiental (environmental awareness)** — observam o ambiente (pedidos do usuário, respostas de API, estado do banco, mensagens de erro) e atualizam um modelo do mundo.
5. **Uso de ferramentas (tool use)** — interagem com o mundo real via APIs, bancos, serviços externos; vão além de gerar texto.

> Nem tudo que usa LLM + ferramentas é agente. Function calling = só a característica 5. Agente = as 5 em conjunto.

### Problemas que só agentes resolvem
Exigem as 5 características em conjunto: fluxos multi-etapa complexos; resolução dinâmica de problemas; gestão contínua de tarefas (ex.: "monitore o preço e reserve quando cair abaixo de X"); experiências integradas entre vários sistemas.

---

## Módulo 2 — Como funciona por dentro (3 componentes)

### Ideia central
As **5 características emergem de apenas 3 componentes** trabalhando juntos. Analogia do carro: toda marca tem motor, rodas e direção.

| Componente | Apelido | Função | Características que gera |
|-----------|---------|--------|-------------------------|
| Model (Modelo) | Cérebro (pensar) | Decisão centralizada, raciocínio | Decisão autônoma + consciência ambiental |
| Tools (Ferramentas) | Mãos (fazer) | Ação no mundo real | Uso de ferramentas |
| Orchestration (Orquestração) | Processo (conectar) | Ciclo que liga pensar e agir | Orientação a objetivos + proatividade |

A orquestração fica no centro, conectando a inteligência do modelo à capacidade das ferramentas.

### O problema de construir sem estrutura
Plugar um LLM em APIs sem essa arquitetura leva a código rígido e frágil — milhares de linhas de `if-then-else` para cada cenário. Ex.: "agende reunião com a Sarah" exige saber quem é a Sarah, checar duas agendas, achar horário comum, enviar convite, atualizar agendas, confirmar — e tratar todas as falhas. A raiz não é a tarefa ser complexa, é resolver complexidade com código rígido em vez de comportamento inteligente.

### Componente 1 — Modelo (cérebro): faz 3 coisas
1. **Entender a intenção** — extrai o objetivo da linguagem natural e trata ambiguidade (ex.: "Paris, França ou Paris, Texas?").
2. **Tomar decisões** — a cada passo decide o próximo (buscar voo ou hotel? pedir info ou usar padrão?).
3. **Aprender com feedback** — interpreta resultados/erros e ajusta (voo caro → outras datas; erro de API → outro serviço). Isso torna o agente robusto.

### Componente 2 — Ferramentas (mãos): 3 tipos
1. **Integrações prontas (pre-built integrations)** — acesso já empacotado a serviços externos (Google Flights, API de clima). O agente diz o que quer; a integração trata os detalhes.
2. **Funções customizadas (custom functions)** — usam o código da sua aplicação. O agente prepara o pedido, mas **sua aplicação executa**. Ideal quando se precisa de controle (ex.: aprovação humana antes de comprar) ou da própria lógica de negócio.
3. **Recuperação de informação de bancos de dados** — conhecimento além do treino (docs, histórico de clientes, catálogo). O agente sabe **como achar**, não precisa saber tudo de antemão.

> O poder real vem de **encadear (chain) várias chamadas de ferramentas** para um objetivo maior.

### Componente 3 — Orquestração (processo): o agent loop

```
Perceive (Perceber) -> Think (Pensar) -> Act (Agir) -> Check (Verificar)
        ^                                                    |
        |------------------ Not done -------------------------
                                                             |
                                                          Done -> Result
```

- **Perceive:** entende a situação atual.
- **Think:** raciocina o próximo passo.
- **Act:** usa a ferramenta.
- **Check:** terminou? Não → volta ao Perceive. Sim → resultado.

**Frameworks de raciocínio** que guiam o "think/act": **ReAct** (reasoning + acting), **chain-of-thought**, **tree-of-thoughts**. Mudam *como* pensar, mas o padrão central permanece: perceive → think → act → check.

### Como os três se unem
Modelo = inteligência (quebra o objetivo em passos). Orquestração = processo (gerencia o ciclo). Ferramentas = capacidade (executam ações). Juntos = agente que persegue objetivos de forma autônoma.

---

## Módulo 3 — Quando usar (e quando não usar)

### O problema: a ferramenta certa para o trabalho certo
Dois erros simétricos:
- **Over-engineering:** construir um agente sofisticado para um FAQ ("qual o horário?", "como resetar senha?").
- **Under-engineering:** tratar devoluções de clientes (histórico, política, reembolso, estoque, crédito) com `if-then` até o código virar inviável — aí sim era caso de agente.

O problema nunca é a tecnologia; é **saber quando usá-la**.

### O que torna um problema "agent-shaped"
Agentes brilham quando se precisa de: (1) comportamento orientado a objetivos em vez de respostas simples; (2) raciocínio multi-etapa com ações externas; (3) resolução adaptativa que lida com variações; (4) integração entre múltiplos sistemas.

### Onde agentes brilham (3 casos + gatilho)

| Caso | Gatilho | Resumo |
|------|---------|--------|
| Resposta automática a incidentes | event-triggered | Detecta erro em produção, analisa logs, checa deploys, define severidade, cria ticket, roteia para on-call, faz rollback, atualiza stakeholders |
| Assistente de pesquisa e análise | chat-triggered | "Análise competitiva dos 3 concorrentes": identifica, coleta notícias/dados, analisa, compila reviews, gera relatório com citações — sintetiza, não só busca |
| Business intelligence diário | time-triggered | Toda manhã: puxa métricas, compara com metas, acha anomalias, gera resumo executivo, adapta formato, envia briefings |

### Onde NÃO faz sentido (anti-padrões)

| Anti-padrão | Por quê | Use no lugar |
|-------------|---------|--------------|
| Perguntas e respostas simples | Não exige raciocínio/planejamento | FAQ / retrieval simples |
| Chamada única de API | "Clima de hoje" — agente é "helicóptero para atravessar a rua" | Function calling / API direta |
| Alto volume, baixa complexidade | 10.000 operações iguais; agente só adiciona latência e custo | Automação tradicional |
| Fluxos determinísticos | Regra fixa sem variação ("se > $100, frete grátis") | Workflow automation |
| Tempo real / sensível a latência | Agente pensa antes de agir; loop adiciona latência | Sistemas especializados em velocidade |

### Árvore de decisão

```
Start -> Múltiplas etapas?
  ├─ Não -> Raciocínio complexo?
  │          ├─ Não -> USE SIMPLE API
  │          └─ Sim -> Ações externas?
  │                     ├─ Não -> USE LLM
  │                     └─ Sim -> USE AGENT
  └─ Sim -> Precisa adaptar?
            ├─ Não -> USE WORKFLOW AUTOMATION
            └─ Sim -> USE AGENT
```

As 4 perguntas-chave (sim à maioria = problema agent-shaped):
1. Exige múltiplas etapas dependentes? (orquestração)
2. Precisa adaptar com base no que descobre? (autônomo + proativo)
3. Precisa raciocinar sobre a melhor abordagem? (modelo como decisor)
4. Precisa agir em sistemas externos? (ferramentas + consciência ambiental)

---

## Módulo 4 — Recapitulação e cartão de referência

### Modelos mentais

**As três analogias**
| Tecnologia | Analogia | Comportamento |
|-----------|----------|---------------|
| LLMs | Consultores | Dão conselho, não implementam |
| LLMs com funções | Assistentes com ferramentas | Usam ferramentas quando mandados |
| Agentes | Funcionários de confiança | Você dá o objetivo, eles se viram |

**A equação do agente:** `Agente = Modelo + Ferramentas + Orquestração` (os três são essenciais).

**O modelo do restaurante:** Modelo = cozinheiro (sabe receitas, decide); Ferramentas = equipamento (cozinha de fato); Orquestração = processo (pedir, planejar, cozinhar, servir).

**O framework de decisão:** múltiplas etapas + adaptação + raciocínio + ações externas = sim → use agente.

### 5 verdades-chave
1. Agentes ≠ chatbots — são sistemas autônomos que percebem, raciocinam e agem.
2. Arquitetura importa — Modelo + Ferramentas + Orquestração juntos criam o resultado.
3. Ferramentas = superpoderes — sem elas, o modelo mais inteligente não toca o mundo.
4. Nem tudo precisa de agente — às vezes automação simples é a resposta certa.
5. Autonomia é a chave — a marca definidora é o comportamento autônomo orientado a objetivos.

### Cartão de referência rápida

**O que é um agente?** Sistema autônomo que atinge objetivos observando e agindo no ambiente.

**Três componentes:** Modelo (raciocínio) · Ferramentas (fazer) · Orquestração (processo).

**Agent loop:** Perceber → pensar → agir → verificar → repetir até concluir.

| Quando usar | Quando NÃO usar |
|-------------|-----------------|
| Fluxos multi-etapa | Operações únicas e simples |
| Necessidade de adaptação | Fluxos determinísticos |
| Necessidade de raciocínio | Requisitos de tempo real |
| Ações em sistemas externos | FAQ / Q&A simples |

**Exemplos de ferramentas:** integrações prontas (conexões a serviços externos); funções customizadas (aproveitam o código da aplicação); recuperação de informação (acessam bancos de dados).

### Trade-offs a considerar
Latência, custo e complexidade. Comece simples e adicione capacidade de agente onde houver valor claro.

---

## Conexão com os produtos do usuário

O backend `backend-portaria` (Guardian Agent) é um caso real de **decisão consciente entre function calling e agente**: o porteiro virtual usa LLM com function calling (`registerAccess`, `openControlRequest`, `queryResidentDevice`, etc.) orquestrado por `ConversationService` + `ToolExecutorService`, aproximando-se do padrão de agente (loop de tool calls, consciência de contexto via `callerRole`/`tenantId`, recuperação de informação de banco). Útil reler este curso ao avaliar quais fluxos do produto justificam autonomia plena (agente) versus orquestração controlada (function calling) — exatamente o critério do Módulo 3.

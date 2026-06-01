# Deploy Portaria em GCP — pesquisa e decisões

> **Cenário real:** colocar em produção na GCP os dois produtos da Virtual Portaria Remota:
> 1. **Guardian Agent** (`backend-portaria`) — porteiro virtual via WhatsApp (Node/TS + Express + Prisma/Postgres + Redis/BullMQ + LLM + Meta Cloud API). **Escopo:** o agente **só atende no WhatsApp** — registra eventos/ocorrências e encaminha para operadores. **Não aciona fechadura, porta nem portão.**
> 2. **Painel web** (`frontend-portaria`) — SPA Vite/React para operadores/qualidade
>
> **Status:** fase de **pesquisa**. Este doc consolida o levantamento e as decisões travadas; é o insumo direto do PRD → spec.
> **Âncoras de estudo:** [3.3 Cloud Run](../../modulos/03-deploy/3.3-cloud-run.md), [5.2 Service Accounts](../../modulos/05-access-security/5.2-service-accounts.md).
> **Origem da discussão:** `backend-portaria/.claude/docs/context/production-readiness-gaps.md` (gaps de operação confirmados no código).

---

## 1. Fato arquitetural que governa todo o desenho

Os 4 workers BullMQ (`WhatsAppWorker`, `SituatorEventsWorker`, `ReviewWorker`, `MessageRetentionWorker`) rodam **no mesmo processo do HTTP** — `src/server.ts` os inicia via `import`, e o `package.json` só tem `start: node dist/server.js`. Um processo serve HTTP **e** consome as 4 filas.

Por que isso é o nó górdio em Cloud Run (confirmado pelo módulo 3.3):

- Cloud Run **escala a zero** e dá **CPU throttled para ~zero em idle**. *"Background tasks NÃO funcionam confiavelmente quando idle."*
- Logo, worker BullMQ in-process **para de consumir o Redis** quando o serviço dorme → mensagem de morador fica na fila sem resposta.
- O mesmo acoplamento quebra o **graceful shutdown**: SIGTERM dá só **10s**; cortar o processo mata request HTTP em andamento **e** job no meio (ex.: `registerAccess` = `POST /api/remote-events` no Situator gravado pela metade, ou resposta WhatsApp não enviada).

**Decisão derivada:** separar um entrypoint `worker.ts` dedicado → API e worker viram **2 serviços Cloud Run da mesma imagem**, com o `worker` em `min-instances=1` + **CPU always-allocated** (consome Redis continuamente). É exatamente a saída que o módulo 3.3 aponta para async contínuo.

---

## 2. Mapa componente → serviço GCP

| Componente atual | Serviço GCP | Por quê (e por que não a alternativa) |
|---|---|---|
| API Express (`server.ts`) | **Cloud Run** (serviço `api`, escala 0→N) | Container HTTP serverless, HTTPS automático, pay-per-use. Webhook Meta/Situator ganha URL estável `*.run.app`. GKE seria overkill p/ um produto; VM exigiria patching/scaling manual |
| Workers BullMQ | **Cloud Run** (serviço `worker`, `min-instances=1`, CPU always-on) | Mesma imagem, entrypoint `worker.ts`. Always-on porque worker de fila é processo contínuo, não request-driven |
| PostgreSQL + Prisma | **Cloud SQL for PostgreSQL** | Managed, backups, HA. Conexão por **IP privado via VPC connector** (Caminho B do módulo 10.18) |
| Redis (BullMQ + rate limit + dedup) | **Memorystore for Redis** | Decisão do usuário. IP privado → exige Serverless VPC Access connector |
| Storage de arquivos (hoje DO Spaces, S3-compat) | **Cloud Storage (GCS)** | Migrar `SpacesService` de `@aws-sdk/client-s3` para `@google-cloud/storage` nativo → fica **keyless** (ADC via SA), elimina `DO_SPACES_*` |
| Frontend SPA (Vite/React) | **a decidir** (Firebase Hosting / GCS+CDN / Cloud Run nginx) | Entra quando o repo vier pro workspace |
| Segredos | **Secret Manager** | Ver mapa na seção 5 |
| Imagens Docker | **Artifact Registry** | `REGION-docker.pkg.dev/...`. Container Registry (`gcr.io`) está deprecated |
| Build/deploy | **Cloud Build** | `gcloud builds submit` ou `gcloud run deploy --source .` |
| Logs | **Cloud Logging** | `pino` já emite JSON estruturado em stdout → ingere nativamente |

### Detalhe de rede — 1 VPC connector serve os dois

Como Memorystore **obriga** um Serverless VPC Access connector, o Cloud SQL conecta **pelo mesmo connector** via IP privado. Uma peça de rede serve Redis privado + Postgres privado.

```
                 ┌─────────────────────────────┐
   Internet ───► │  Cloud Run: api (0→N)        │
   (Meta/painel) └──────────────┬──────────────┘
                                │ egress
                 ┌──────────────▼──────────────┐
                 │  Serverless VPC Access       │  (/28, southamerica-east1)
                 │  connector                   │
                 └───────┬─────────────┬────────┘
                         │             │
              ┌──────────▼───┐   ┌─────▼──────────┐
              │ Memorystore  │   │ Cloud SQL      │
              │ (Redis, priv)│   │ (Postgres,priv)│
              └──────▲───────┘   └────────────────┘
                     │
                 ┌───┴──────────────────────────┐
                 │ Cloud Run: worker (min=1,     │
                 │ CPU always-on) — consome filas│
                 └───────────────────────────────┘
```

---

## 3. Decisões travadas (entram no PRD)

| # | Decisão | Implicação que arrasta |
|---|---|---|
| 1 | **2 serviços Cloud Run** (api + worker) a partir da mesma imagem | Refactor: extrair `worker.ts`; worker com `min-instances=1` + CPU always-on |
| 2 | **Storage → GCS** (SDK nativo, keyless) | Refatorar `SpacesService`; migrar objetos existentes; trocar `DO_SPACES_CDN_BASE_URL` |
| 3 | **Redis → Memorystore** | VPC connector obrigatório (custo always-on); região southamerica-east1 |
| 4 | **Domínio/DNS/TLS** | **A decidir** — webhook Meta + painel precisam de URL estável |
| 5 | **LLM → Gemini via Vertex AI** | Auth por SA/IAM (sem API key); remove dep `openai`; modelo exato (`GEMINI_MODEL`) a confirmar |

---

## 4. Migração OpenAI → Gemini (Vertex AI)

A arquitetura CSMR pagou dividendo: o LLM já está atrás da interface `ILLMService`. `OpenAIService` é só um **adapter** que traduz DTOs neutros (`LLMMessage`, `LLMResponse`, `LLMToolCall`, `LLMToolDefinition`) ⇄ formato OpenAI. O resto (`ConversationService`, pipeline, tools) fala com a interface, nunca com a OpenAI.

**Trabalho real** = escrever `GeminiService implements ILLMService` + trocar 1 linha no `AgentFactory`. Os 3 pontos onde Gemini ≠ OpenAI:

- **Function calling**: `functionDeclarations` / `functionCall` (≠ `tool_calls`)
- **Structured Outputs**: `responseSchema` + `responseMimeType` (≠ `response_format`)
- **Token budget (Fase 7)**: revalidar truncamento de histórico com tokenizer do Gemini

**Ganho de segurança:** Vertex = *"Environment-provided service account"* (módulo 5.2) → token via metadata server / ADC, **sem chave**. `OPENAI_API_KEY` some; vira a role IAM `roles/aiplatform.user` na SA do Cloud Run.

---

## 5. Mapa de segredos (Secret Manager vs keyless vs env)

Com Vertex + GCS-nativo + Cloud SQL/Memorystore privados, sobram poucos segredos de longa duração.

| Categoria | Itens |
|---|---|
| **Secret Manager** (sensível) | `META_APP_SECRET`, `META_WEBHOOK_VERIFY_TOKEN`, `META_ACCESS_TOKEN`, `SITUATOR_TOKEN`, `SITUATOR_WEBHOOK_TOKEN`, `JWT_SECRET`, `REDIS_PASSWORD`, senha do Postgres (`DATABASE_URL`) |
| **Keyless via SA/IAM** (somem como segredo) | Gemini/Vertex (`roles/aiplatform.user`), GCS (`roles/storage.objectAdmin` no bucket), opcional auth IAM do Cloud SQL |
| **Env var comum** (não-sensível) | `META_PHONE_NUMBER_ID`, `META_TEMPLATE_*`, `SITUATOR_BASE_URL`, `SITUATOR_WEBHOOK_*` ids, `PORT`, `TENANT_ID`, `LLM_*`, `WHATSAPP_WORKER_CONCURRENCY`, `LGPD_*`, `BCRYPT_ROUNDS`, `CB_*` |

**Boas práticas (módulo 3.3 bloco 9):** secret como **env var → pinar versão** (não usar `latest`); secret como **volume mount → `latest` OK**. SA precisa de `roles/secretmanager.secretAccessor` no secret.

---

## 6. Verificado no código (fechado)

| Item | Achado | Arquivo |
|---|---|---|
| Container contract (PORT) | `process.env.PORT \|\| 3000` — já lê PORT (Cloud Run injeta 8080) ✅ | `src/server.ts:31` |
| Conexão Redis | 1 `IORedis` compartilhado, `maxRetriesPerRequest: null` (exigência BullMQ) | `src/lib/redis.ts` |
| Conexão Prisma | `@prisma/adapter-pg` (`PrismaPg`) sobre `pg` Pool via `DATABASE_URL` | `src/database/prisma.ts` |
| Workers in-process | 4 `import` de worker no boot do HTTP | `src/server.ts:8-11` |
| Filas: política de retry | WhatsApp `attempts:1`; Review e Situator `attempts:3` | `src/lib/queues/*Queue.ts` |

---

## 7. Backlog de verificação (abertos — carregar até a spec)

> Antídoto contra "ficar cego": o que ainda **não** está resolvido.

**Peso alto**
- [ ] **Disponibilidade do Gemini em `southamerica-east1`** — se o modelo só existir em `us-central1`/global: latência extra **e** residência de dados (LGPD — dados de moradores BR saindo do país)
- [ ] **Go-live blockers do gaps-doc**: `/healthz` + `/readyz` (validando Postgres+Redis); graceful shutdown SIGTERM ordenado; error tracking/alerting (Sentry?); CI rodar `build`+lint; Dockerfile de produção

**Médio**
- [x] `WhatsAppQueue attempts:1` — **intencional** (evita evento/mensagem duplicados; pipeline não-idempotente). Dedup de entrada já existe (`wamid`, 24h, `MetaWebhookService`). Tratativa go-live: **fallback p/ humano no evento `failed`** (hoje só faz `console.error`) via `EscalationService`, para não deixar morador no silêncio. Opção retry-idempotente (split de estágios) = Tier 2, condicionada a idempotência no Situator.
- [ ] TLS in-transit no Memorystore → config `tls: {}` no ioredis
- [ ] `max` do pool `pg` vs `--max-instances` (módulo 10.19: limite 100 conn/service; cold start × pools)
- [ ] SDK Vertex: `@google-cloud/vertexai` vs `google-genai` (`vertexai:true`)
- [ ] Auth local em dev: `gcloud auth application-default login` (ADC, sem SA key em disco)
- [ ] Renomear `CircuitBreaker('OpenAI')` → Gemini + ajustar testes (`OpenAIService.cb.test.ts`, `pipeline.smoke.test.ts`)
- [ ] Fluxo `prisma migrate deploy` + seed em prod; validar restore real de backup

**Decisão pendente**
- [ ] #4 Domínio/DNS/TLS (webhook Meta + painel)
- [ ] Frontend: host (Firebase Hosting / GCS+CDN / Cloud Run nginx) — quando vier pro workspace
- [ ] Kill switch global "rotear TUDO para operador humano" (pior caso do porteiro LLM = liberar acesso indevido com confiança)

---

## 8. Evolução por escala

| Tier | Cenário | Config |
|---|---|---|
| **Tier 1 — go-live** (1 número, poucos condomínios) | Custo mínimo | `api` escala 0→N (ou min=1 p/ evitar cold start no webhook); `worker` min=1; Cloud SQL menor tier; Memorystore Basic 1GB |
| **Tier 2 — tração** | Latência + resiliência | `api` min=1..2; pool pg dimensionado; Memorystore Standard (HA); alerting ativo |
| **Tier 3 — escala** | Volume alto | Avaliar PgBouncer; max-instances controlado p/ proteger DB; revisar concurrency; eventual migração de fila p/ Pub/Sub se BullMQ virar gargalo |

---

## 9. Perguntas de feira (respostas prontas)

**"Por que separou API e worker em dois Cloud Run?"**
Porque worker de fila é processo contínuo e Cloud Run dá CPU só durante request — em idle o worker pararia de consumir o Redis. Separei: a API escala a zero (paga por uso) e o worker fica em `min-instances=1` com CPU always-allocated, consumindo as filas o tempo todo. Mesma imagem, dois entrypoints.

**"Como o backend fala com o banco e o Redis sem expor IP público?"**
Memorystore e Cloud SQL ficam com IP privado na VPC. O Cloud Run vive fora da VPC, então uso um Serverless VPC Access connector (/28, mesma região) e roteio o egress por ele. Um connector só atende os dois.

**"Onde ficam as chaves?"**
O mínimo possível. LLM (Vertex), Storage (GCS) e idealmente o Cloud SQL autenticam pela Service Account anexada ao Cloud Run, via metadata server — keyless, rotação é problema do Google. Só o que é irredutivelmente segredo (tokens Meta/Situator, JWT, senhas) vai pro Secret Manager, com a SA tendo `secretAccessor` só nesses.

**"Trocar OpenAI por Gemini não foi reescrever o agente?"**
Não. O LLM estava atrás de uma interface (`ILLMService`); só o adapter conhece o provider. Escrevi um `GeminiService` novo e troquei a fábrica — o pipeline de conversa não mudou.

# PRD — Deploy Portaria em GCP

> **Tipo:** Product Requirements Document. Define **o quê** e **por quê**; o *como* detalhado vai para a spec.
> **Pesquisa de base:** [README.md](README.md) (mapa de arquitetura, decisões técnicas, mapa de segredos, verificações no código).
> **Status:** rascunho para revisão. Data: 2026-06-01.

---

## 1. Resumo

Colocar em produção na Google Cloud os dois produtos da Virtual Portaria Remota:

1. **Guardian Agent** (`backend-portaria`) — porteiro virtual que **só atende no WhatsApp**: registra eventos/ocorrências e encaminha para operadores. Não aciona fechadura, porta nem portão.
2. **Painel web** (`frontend-portaria`) — SPA para operadores/qualidade.

Hoje ambos rodam só localmente (`docker-compose` para Postgres/Redis; sem Dockerfile de produção, sem deploy codificado). O objetivo é um deploy **serverless (Cloud Run)**, seguro e operável por um time de uma pessoa.

---

## 2. Problema / motivação

- Os produtos estão **maduros em segurança, resiliência e testes**, mas **não têm caminho de produção**: faltam health checks, graceful shutdown, error tracking, build no CI e artefato de deploy (ver `production-readiness-gaps.md`).
- A operação precisa de um número WhatsApp central atendendo múltiplos condomínios com URL estável para o webhook da Meta.
- Decisão estratégica de **padronizar na GCP** e **trocar o provider de LLM (OpenAI → Gemini/Vertex AI)** para unificar billing, auth (IAM) e residência de dados.

---

## 3. Objetivos e métricas de sucesso

| Objetivo | Métrica de sucesso |
|---|---|
| Backend em produção no Cloud Run | `api` e `worker` no ar; webhook Meta recebendo e respondendo mensagens reais |
| Workers processam filas de forma confiável | Worker consome filas mesmo sem tráfego HTTP (não dorme); zero mensagem de morador em silêncio total |
| Deploy seguro e reversível | Deploy codificado (Cloud Build); rollback por revisão; rollout sem downtime |
| Segredos fora do código | 100% dos segredos no Secret Manager ou keyless via SA; nenhum segredo em env hardcoded ou Git |
| Painel web acessível | Frontend servido com HTTPS e CDN; consumindo a API de produção |
| LLM migrado | Pipeline rodando 100% em Gemini/Vertex; dependência `openai` removida |

**Fora de métrica neste PRD:** a meta de produto de 85% de resolução automática (é métrica do agente, não do deploy).

---

## 4. Não-objetivos (out of scope)

- Reescrever a lógica de negócio do agente ou do painel.
- Migrar de Cloud Run para GKE/VM (decidido: Cloud Run).
- Trocar o motor de filas (BullMQ permanece; eventual Pub/Sub é Tier 3, fora deste ciclo).
- Multi-região / DR ativo-ativo (Tier 3).
- Automação completa de IaC (Terraform) — pode vir depois; este ciclo aceita `gcloud`/Cloud Build.

---

## 5. Escopo e produtos

| Produto | Entregável de deploy |
|---|---|
| `backend-portaria` (api) | Cloud Run service, escala 0→N, webhook público |
| `backend-portaria` (worker) | Cloud Run service, `min-instances=1`, CPU always-on |
| `frontend-portaria` | Host estático com HTTPS/CDN (opção a decidir) |
| Dados | Cloud SQL (Postgres) + Memorystore (Redis), ambos IP privado via VPC connector |
| Arquivos | Cloud Storage (migração do storage S3-compat atual) |

---

## 6. Requisitos

### 6.1 Funcionais (de deploy/operação)

| ID | Requisito |
|---|---|
| RF-1 | API e worker empacotados em imagem(ns) de container e publicados no Artifact Registry |
| RF-2 | Worker roda como serviço separado, consumindo filas continuamente (não escala a zero) |
| RF-3 | Webhook Meta/Situator acessível via HTTPS em URL estável; re-registro do webhook em produção |
| RF-4 | Frontend buildado e servido com HTTPS |
| RF-5 | Deploy executável por comando único e reversível por revisão |
| RF-6 | LLM servido por Gemini via Vertex AI (auth por SA) |
| RF-7 | Storage de arquivos em Cloud Storage |

### 6.2 Não-funcionais

| ID | Requisito | Origem |
|---|---|---|
| RNF-1 | **Liveness `/healthz` + readiness `/readyz`** (readyz valida Postgres + Redis) | gaps #1 |
| RNF-2 | **Graceful shutdown** em SIGTERM: parar HTTP → drenar workers → fechar Redis/Prisma (janela de 10s do Cloud Run) | gaps #2 |
| RNF-3 | **Fallback no `failed` do WhatsAppWorker**: rotear para humano via `EscalationService` (hoje só loga) — nunca deixar morador em silêncio | decisão `attempts:1` |
| RNF-4 | **Error tracking + alerting** (breaker aberto, fila empilhando, job falhado, Meta/LLM fora) | gaps #3 |
| RNF-5 | **CI roda `build` (tsc) + lint** além de teste/audit | gaps #4 |
| RNF-6 | **Segredos via Secret Manager** (env var pinando versão) ou keyless via SA | gaps #7 |
| RNF-7 | **Pool de conexões** Postgres dimensionado vs `max-instances` (limite 100 conn/service) | módulo 10.19 |
| RNF-8 | **Least privilege**: 1 SA dedicada por serviço, roles predefinidas mínimas | módulo 5.2 |
| RNF-9 | **Backup + restore validado** do Postgres; `prisma migrate deploy` em prod | gaps #8 |
| RNF-10 | **Residência de dados / LGPD**: dados de moradores não saem do Brasil sem decisão consciente | spike Gemini-região |

### 6.3 Segurança / IAM

- SA de runtime do `api` e do `worker` com: `roles/aiplatform.user` (Vertex), `roles/cloudsql.client`, `roles/secretmanager.secretAccessor` (só nos secrets necessários), `roles/storage.objectAdmin` (só no bucket).
- Nenhuma chave JSON de SA; auth via metadata server (ADC). Dev local via `gcloud auth application-default login`.

---

## 7. Decisões travadas

(Detalhe e justificativa em [README.md](README.md), seções 2–5.)

| # | Decisão |
|---|---|
| 1 | 2 serviços Cloud Run (api + worker), mesma imagem |
| 2 | Storage → Cloud Storage (SDK nativo, keyless) |
| 3 | Redis → Memorystore (VPC connector; região São Paulo) |
| 4 | Domínio/DNS/TLS → **a decidir** |
| 5 | LLM → Gemini via Vertex AI (sem API key; remove dep `openai`) |

---

## 8. Marcos de entrega (roadmap proposto)

Sequência por dependência. Cada marco vira um conjunto de tasks na spec.

| Marco | Conteúdo | Bloqueia |
|---|---|---|
| **M0 — Spikes/pré-requisitos** | Resolver região do Gemini + LGPD; decidir host do frontend e domínio (#4); criar projeto GCP + billing | tudo |
| **M1 — Prontidão de código** | `worker.ts` separado; `/healthz`+`/readyz`; graceful shutdown; fallback humano no `failed`; CI build+lint | M5 |
| **M2 — Migração de provider** | `GeminiService` (adapter Vertex); migrar `SpacesService`→GCS nativo; revalidar token budget; renomear breaker + testes | M5 |
| **M3 — Containerização** | Dockerfile(s) de produção; Cloud Build; Artifact Registry | M5 |
| **M4 — Infra GCP** | SAs por serviço; Cloud SQL; Memorystore; VPC connector; Secret Manager populado | M5 |
| **M5 — Deploy backend** | Deploy `api` + `worker`; re-registrar webhook Meta/Situator; smoke test em prod | M6 |
| **M6 — Frontend** | Build + deploy do painel; apontar para API de prod | — |
| **M7 — Observabilidade** | Alerting; dashboards; load test mínimo; runbook de rollback | — |

---

## 9. Riscos e questões abertas

| Item | Tipo | Tratativa |
|---|---|---|
| Disponibilidade do Gemini em `southamerica-east1` + LGPD | **Spike (peso alto)** | Verificar no console/docs antes de fechar M0 |
| Domínio/DNS/TLS (#4) | Decisão pendente | Resolver em M0 |
| Host do frontend (Firebase Hosting / GCS+CDN / Cloud Run) | Decisão pendente | Resolver em M0 (depende do repo entrar no workspace) |
| Idempotência do `registerAccess` no Situator | Investigação | Define se retry-idempotente (Tier 2) é viável; não bloqueia go-live |
| Custo-base (Memorystore + VPC connector + worker always-on + Cloud SQL) | Risco de custo | Estimar em M0; revisitar tiers na seção 8 do README |
| TLS in-transit no Memorystore | Config | Definir em M4 (`tls:{}` no ioredis se ativado) |

---

## 10. Dependências externas

- Conta/projeto GCP com billing ativo.
- Acesso à configuração do app Meta (re-registrar webhook com URL de prod).
- Credenciais/endpoint do Situator de produção.
- Repositório `frontend-portaria` adicionado ao workspace.

---

## 11. Próximo passo

Com o PRD aprovado, gerar a **spec** (Specify → Design → Tasks) começando por **M0 + M1**, que são os pré-requisitos e a prontidão de código — independentes de ter o projeto GCP provisionado, então dá para avançar já.

# Seção 4 — Ensuring successful operation of a cloud solution

> **Domínio 4 da prova ACE.** Gerenciar recursos no dia a dia: snapshots, scaling, lifecycle, monitoring, logging.

---

## Subseções

### 4.1 — Managing Compute Engine resources
**Workbook ACE — Diagnostic Questions:** 01, 02

**Tópicos principais:**
- **Snapshots de persistent disks:**
  - Listar: `gcloud compute snapshots list`
  - Criar: `gcloud compute disks snapshot`
  - Deletar snapshot com schedule: precisa **detach do schedule antes**
- Políticas de snapshot agendado

**Arquivos documentados:**
- [4.1-compute-engine.md](4.1-compute-engine.md) — Snapshots (incremental, só PDs, live, frequência mínima 10min), deletar schedule (detach primeiro), comandos list/describe/delete, imagens vs snapshots.

---

### 4.2 — Managing Google Kubernetes Engine resources
**Workbook ACE — Diagnostic Questions:** 03, 04, 05

**Tópicos principais:**
- **Objetos Kubernetes:**
  - **Pod** — menor unidade, 1+ containers
  - **Service** — endpoint estável para um conjunto de pods (ClusterIP / NodePort / LoadBalancer)
  - **Deployment** — gerencia ReplicaSets, define estado desejado
  - **Pod template** — usado dentro de Deployments
- **Ingress:** rotear HTTP(S) externo para Services
  - **Internal Application LB:** `kubernetes.io/ingress.class: "gce-internal"` ou annotation no Service com NEG
  - **External Application LB:** `kubernetes.io/ingress.class: "gce"`
- **kubectl declarativo vs imperativo:**
  - `kubectl apply -f file.yaml` → **declarativo** (idempotente, recomendado)
  - `kubectl create`, `kubectl run`, `kubectl replace` → imperativos

**Arquivos documentados:**
- [4.2-gke.md](4.2-gke.md) — Objetos K8s (Pod/Deployment/Service), LBs no GKE (L4 Service, L7 Ingress gce/gce-internal + NEG), kubectl imperativo vs declarativo, manifests.

---

### 4.3 — Managing Cloud Run resources
**Workbook ACE — Diagnostic Questions:** 06

**Tópicos principais:**
- **Autoscaling do Cloud Run:**
  - **Min instances** — instâncias sempre quentes (custa, mas evita cold start)
  - **Max instances** — limite superior (controla custo + protege backend)
  - **Concurrency** — requests por instância (limita conexões a DB!)
  - **CPU utilization** — gatilho de scale up
- Caso típico de prova: "limitar conexões ao DB" → ajustar **Max instances**

**Arquivos documentados:**
- [4.3-cloud-run.md](4.3-cloud-run.md) — Autoscaling settings (CPU 60%, concurrency 80, max/min instances), como limitar conexões ao DB (max instances), traffic splitting.

---

### 4.4 — Managing storage and database solutions
**Workbook ACE — Diagnostic Questions:** 07

**Tópicos principais:**
- **Lifecycle rules do Cloud Storage:**
  - Condições: `Age`, `CreatedBefore`, `MatchesStorageClass`, `IsLive`, `NumberOfNewerVersions`, `DaysSinceCustomTime`
  - Ações: `SetStorageClass`, `Delete`
  - Mover de Standard → Nearline depois de **data específica** = usar `CreatedBefore` + `MatchesStorageClass`

**Arquivos documentados:**
- [4.4-storage.md](4.4-storage.md) — Lifecycle rules (conditions: age/createdBefore/matchesStorageClass, actions: SetStorageClass/Delete), precedência de regras, exemplos práticos.

---

### 4.5 — Managing networking resources
**Workbook ACE — Diagnostic Questions:** 08

**Tópicos principais:**
- **Expansão de subnet:** `gcloud compute networks subnets expand-ip-range NAME --region X --prefix-length N`
- **Cálculo de CIDR:** /24 = 256 IPs, /23 = 512, /22 = 1024, /21 = 2048, /20 = 4096
- Regra: prefix MENOR = MAIS IPs (você só pode **expandir**, não reduzir)

**Arquivos documentados:**
- [4.5-networking.md](4.5-networking.md) — Expandir subnet (só expande, zero downtime, prefix menor = mais IPs), cálculo CIDR (2^(32-prefix) − 4), IPs ephemeral vs static, Cloud NAT.

---

### 4.6 — Monitoring and logging
**Workbook ACE — Diagnostic Questions:** 09

**Tópicos principais:**
- **Cloud Monitoring — alerting policies:**
  - Resource type + metric + condition (above/below) + threshold + duration
  - Trigger: **if any time series violates** (mais comum) vs **all time series**
  - Métrica certa: **CPU utilization** (não "CPU load")
- **Cloud Logging:** sinks, retention, exclusion filters

**Arquivos documentados:**
- [4.6-monitoring.md](4.6-monitoring.md) — **SLI/SLO/SLA (2026-05-21, curso Logging and Monitoring in Google Cloud)** — fundação do alerting antes de configurar policy: SLI (indicador, razão good/total — relação linear com experiência), SLO (SLI + alvo + janela; critério S.M.A.R.T.; tabela de noves com downtime/ano-mês-semana; fixed × rolling window), SLA (contrato externo com compensação; anatomia em 5 partes; exemplo billing 0,3% erro), pirâmide SLA→SLO→SLI, por que SLO > SLA (threshold de alerta fica em SLO pra ter respiro), consequências de violar SLO (freeze release + realocar engenharia + suporte executivo), implementação no GCP (Cloud Monitoring → Services → SLOs, comando `gcloud monitoring slos create`), 9 armadilhas de prova (SLI≠alvo, SLO≠SLA, alerta em SLO não SLA, 100% viola Achievable, janela é obrigatória pra Time-bound, etc.). Visão geral do Cloud Observability, Metrics scope (1-375 projetos, acesso unificado, scopes separados para isolamento), Cloud Monitoring (dashboards, alertas, uptime checks, Ops Agent, métricas customizadas), Cloud Logging (sinks: Storage/BigQuery/Pub/Sub, retenção 30 dias, fluxo Splunk via Pub/Sub+Dataflow), Error Reporting (agregação, plataformas incl. EC2, linguagens), Cloud Trace (distributed tracing, latência entre serviços), Cloud Profiler (CPU/mem em produção, baixo overhead). **Recap do módulo Monitoring (2026-05-21)** com 4 takeaways em PT-BR: (1) Scoping project como single-pane-of-glass — diagrama hub-and-spoke, até 375 monitored projects, métricas não migram (só agregação visual), comando `gcloud monitoring metrics-scopes projects add`, armadilhas (logs usam mecanismo separado); (2) Dashboards pre-built × custom com 5 princípios de design; (3) Uptime checks como first line of defense — sondagem black-box de múltiplas regiões, valida DNS+TCP+TLS+200+latência+content, frequência mínima 1min, combinação canônica com alert policy; (4) **PromQL** (conceito novo, recomendação Google atual) — Prometheus Query Language via Managed Service for Prometheus, comparativo MQL × PromQL, sintaxe (`rate()`/`sum by`/`histogram_quantile`), instant vs range vector, exemplo p99 latency, integração com Metrics Explorer/Alert Policies/Dashboards. 13 pegadinhas novas (scoping não move métricas, PromQL não precisa Prometheus self-hosted, `rate()` exige `[5m]`, uptime check mínimo 1min, etc.). **Lab — Monitoring Multiple Projects (2026-05-22)** em `## Labs`: cenário com 3 projetos (Monitoring/scoping + 2 workers com NGINX), Task 1 (criar VMs `worker-1-server`/`worker-2-server` com tag `http-server`, install NGINX), Task 2 (linkar workers no metrics scope — métricas agregam mas não migram, logs ficam de fora), Task 3 (labels `component=frontend` + `stage=dev`/`test`, resource group "Frontend Servers" por tag + subgroup AND "Frontend Dev"), Task 4 (uptime check `Applies To=Group`, sim de falha com VM stop — **armadilha crítica:** após 5min com label fora do critério, grupo solta a VM e uptime check "volta a passar" mesmo com server caído), Task 5 (dashboard custom com 2 widgets: Uptime usando aligner `Count true` + interval `5m`, CPU utilization filtrada por instance_name; load test com Apache Bench `ab -s 120 -n 500000 -c 500` rodando do worker-2 — Cloud Shell termina sessão por anti-abuse). Comandos-chave: `gcloud monitoring metrics-scopes projects add`, `gcloud monitoring uptime create --resource-type=gce-instance --group=GROUP_ID --period=1`, `gcloud compute instances add-labels`. 10 armadilhas novas do lab. **Estratégia de Alerting (2026-05-22, curso Logging and Monitoring in Google Cloud)** — segundo bloco do submódulo alerting strategy, vem depois de SLI/SLO/SLA: definição de alerta (notificação automatizada via notification channel; só dispara quando algo precisa mudar), time series como base de processamento (janelas sucessivas + matemática agregadora → ponto comparado a threshold), **error budget = 100% − SLO** com tabela traduzindo p/ horas-mês (99,9% = 43,8min/mês; 99,99% = 4,38min/mês), analogia financeira $1000/mês (alertar na projeção, não no estouro). 4 atributos que medem qualidade de alerta — **Precision** (quando alerto, problema é real? — prejudicada por falsos positivos), **Recall** (quando há problema, eu detecto? — prejudicada por falsos negativos), **Detection time**, **Reset time** — trade-offs: precision ↑ → recall ↓, janela menor → detection rápida mas precision baixa. Tabela comparativa janelas pequenas (10min) × longas (60min) com 5 dimensões; número concreto do material: SLO 99,9%/30d com janela 10min alerta em 0,6s e consome só 0,02% do budget. 3 estratégias: (1) **janelas curtas + N falhas sucessivas** (analogia do carro fazendo barulho — não para na pista; downside: queda 100% por 5min não detecta se exige 3×10min sustentado, erros em pulso passam); (2) **múltiplas conditions combinadas** (a falácia é escolher uma só — alert policy com condition curta + longa + burn rate em paralelo, padrão SRE Workbook; camada extra: condition → Pub/Sub → Cloud Run com lógica complexa → PagerDuty só se realmente crítico, desacopla detecção de escalonamento humano); (3) **severity levels + priorização por impacto** — CRITICAL (Slack+SMS+PagerDuty redundantes) × MEDIUM (Slack+email) × LOW/INFO (log/ticket, não acorda humano), canais aprimorados aceitam severity no payload (Email, Webhooks, Pub/Sub, PagerDuty), critério de priorização em 4 dimensões (impacto cliente, distância SLA, reversibilidade, tempo de resposta). 9 armadilhas novas (error budget é gatilho não relatório; janela menor ≠ sempre melhor; N falhas sucessivas só sobe precision não recall; precision E recall coexistem com múltiplas conditions; nem todo alerta acorda humano; Pub/Sub vira lógica intermediária em alerting; error budget = 100% − SLO não SLA − SLO; alerta dispara em tendência de violar SLO não SLI cru). **Criação de alert policies (2026-05-22, curso Logging and Monitoring in Google Cloud)** — bloco operacional "como criar alerts no GCP": anatomia da policy (4 partes — nome, conditions até 6, notifications opcionais, documentation), 4 interfaces (Console UI, gcloud CLI, Cloud Monitoring API, Terraform — padrão de prod), truque do schema (criar via UI + `gcloud monitoring policies describe` → copiar YAML/JSON), 2 tipos (metric-based via console × log-based via Logs Explorer ou API), os **5 steps da UI**: (1) Alert conditions — Metrics Explorer integrado com target/metric/filter/group/aggregate; (2) Configure triggers com **3 tipos de metric-based condition** — **metric-threshold** (above/below + duration), **metric-absence** (métrica parou de chegar — útil pra "cron parou"), **forecast** (projeção estatística — viabiliza burn rate alerting); (3) Notifications com canais diretos (email/SMS/Slack/Mobile Push) × integração (Webhook/Pub/Sub), user-defined labels entram no payload JSON → roteamento downstream por severity; (4) Documentation com playbook/landing link/dynamic labels (Markdown), filosofia "se for tão fácil, automatize"; (5) Web interface com event×incident + 3 estados (firing/acknowledged/closed) + snoozes. **Logs-based metrics** como ponte log→métrica→alerta (counter para contar entradas × distribution para extrair valor numérico, ex.: latency_ms). **Terraform** com exemplo `google_monitoring_alert_policy` (3 argumentos obrigatórios: display_name, combiner OR/AND, conditions), anatomia do `condition_threshold` (filter, duration, comparison COMPARISON_GT/LT/etc, aggregations com per_series_aligner=ALIGN_RATE), recurso separado `google_monitoring_notification_channel`. 13 armadilhas novas (notification é opcional, 3 tipos de condition, metric-absence pra cron parou, forecast pra alertar antes, combiner não tem default, até 6 conditions/policy, etc.).
- [curso-core-services.md § Módulo 4](curso-core-services.md#módulo-4--resource-monitoring) — Registro completo do módulo Resource Monitoring: 4.1 visão geral Observability, 4.2 Cloud Monitoring (metrics scope, alertas SRE, uptime checks, Ops Agent, custom metrics + autoscaling), 4.3 Cloud Logging, 4.4 Error Reporting, 4.5 Cloud Trace, 4.6 Cloud Profiler, 4.7 BindPlane + integração Splunk.

---

## Como vamos documentar

Cada arquivo: conceito → por que → quando usar → armadilha de prova → exemplo prático.
Erros de DQ → [../../flashcards.md](../../flashcards.md).

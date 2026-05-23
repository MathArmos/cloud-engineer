# Flashcards — Erros do Auto-teste

> Quando errar uma pergunta do auto-teste, registrar aqui. Revisar todo dia no warm-up (15min).

**Formato:**
```
### [Dia X — Tópico] Pergunta resumida
- **Errei porque:** <minha confusão>
- **Correto:** <resposta certa + por quê>
- **Por que as outras estão erradas:** <breve>
- **Mnemônico/dica:** <opcional>
```

---

### [1.1 — Hierarquia] Q1 do quiz Skills Boost / DQ 02 workbook: ordem da hierarquia GCP
- **Errei porque:** escolhi "Projeto, Organização, Pasta, Recurso" — coloquei Project no topo
- **Correto:** **Organização → Pasta → Projeto → Recurso**
- **Por que as outras estão erradas:** qualquer ordem que não comece em Organization e desça contendo (Folder → Project → Resource) está errada. Recursos moram em Projects, Projects em Folders/Orgs, Folders em Orgs
- **Mnemônico:** "Tudo mora dentro de algo. Org é o teto, Resource é o chão."

---

### [3.2 — Kubernetes] Q1 do quiz "Introduction to Containers and Kubernetes" / Curso Getting Started with GKE — Module 2 (2026-05-18): approach de gerenciamento do K8s
- **Errei porque:** marquei "Virtualization" — confundi "tecnologia que faz K8s rodar" com "approach de gerenciamento que K8s usa"
- **Correto:** **Declarative configuration**
- **Por que as outras estão erradas:**
  - **Virtualization** → é a tecnologia que cria VMs em cima de hardware físico. Não tem a ver com "descrever desired state e ser mantido"
  - **Imperative configuration** → o OPOSTO de declarative: você diz **COMO** fazer passo a passo, não O QUE quer. K8s **não usa** esse modelo (admins usam imperativo só pra fixes rápidos e exploração)
  - **Containerization** → é como você empacota o app (Docker, OCI), não como o orquestrador gerencia
- **Mnemônico:** "**Declarativo = receita do bolo final, não os passos do confeiteiro.**" Você descreve o estado desejado; K8s descobre os passos via watch loop. Analogia SQL: `SELECT * FROM users` é declarativo; um loop manual lendo linha a linha seria imperativo

---

### [3.2 — Kubernetes] Q2 do quiz "Introduction to Containers and Kubernetes" / Curso Getting Started with GKE — Module 2 (2026-05-18): nome dos "computadores" que rodam workloads num cluster GKE
- **Errei porque:** marquei "Containers" — confundi "o que roda nos computadores" com "os computadores em si"
- **Correto:** **Nodes**
- **Por que as outras estão erradas:**
  - **Containers** → é o que **roda dentro** dos pods, que rodam **dentro** dos nodes. Não são "computadores"
  - **Container images** → templates/arquivos a partir dos quais containers são criados (não rodam nada por si)
  - **Control planes** → gerenciam o cluster (apiserver/etcd/scheduler/controller-mgr), não rodam workloads do usuário
- **Mnemônico:** "**Pod mora em Node; Container mora em Pod; Image vira Container.**" O computador (VM) que hospeda os pods é sempre **Node** — esse termo é universal em K8s/GKE
- **Cuidado extra:** No GKE, **node K8s = VM do Compute Engine** que roda containers. Em K8s self-hosted, node pode ser bare metal. "Node" do GCP genérico (fora de K8s) também aparece como sinônimo de VM — contexto manda

---

### [1.1 — Hierarquia] Q4 do quiz "Introduction to Google Cloud" / Curso Getting Started with GKE (2026-05-17): melhor estrutura IAM para um app
- **Quase errei:** marquei inicialmente "criar novos projetos para cada aplicativo componente e, em seguida, criar **pastas dentro desses projetos** para os recursos" — caí na armadilha de inverter a hierarquia
- **Correto:** **"Criar uma nova pasta dentro do nó da organização e, em seguida, criar projetos dentro dessa pasta para os recursos"** → respeita Org → Folder → Project → Resource
- **Por que as outras estão erradas:**
  - "Pastas dentro de projetos" → **impossível** na hierarquia GCP. Folder fica acima do Project, nunca dentro
  - "Criar novo nó organizacional" → normalmente só existe **um Organization node** por empresa (vinculado ao Cloud Identity / Workspace domain); criar outro é exceção rara
  - "Projetos dentro de pastas departamentais" → válido estruturalmente, mas mistura "componentes do app" com "departamentos" — não é o desenho mais limpo para isolar um app
- **Mnemônico/padrão de prova:** "**Hierarquia GCP só desce.** Folder mora em Org, Project mora em Folder, Resource mora em Project. Inverter qualquer um = distrator."
- **Por que é insidioso:** a opção errada **parece razoável** porque imita a estrutura de pastas de filesystem (onde você cria pastas dentro de pastas dentro do projeto). No GCP, Project é o **contêiner de recursos**, não de Folders.

---

### [1.2 — Billing] Q2 do quiz / DQ 07 workbook: relação billing accounts ↔ projetos (pick two)
- **Errei porque:** pulei — não sabia a cardinalidade
- **Correto:** "**1 projeto → 1 billing account ativa**" + "**1 billing account → N projetos**" (relação N:1)
- **Por que as outras estão erradas:** "1 projeto pode ter várias billings" é falso direto. "Cloud Billing paga GCP+Workspace" é verdadeiro mas não responde "como aplicado a projetos" — descreve o que o serviço é
- **Mnemônico:** "Many projects share one bill, never the other way around."

---

### [1.2 — Billing] Q4 do quiz / DQ 08 workbook: dar visibilidade de budget alert sem dar billing access
- **Errei porque:** pulei — não conhecia o campo "custom email recipients"
- **Correto:** adicionar a pessoa em **custom email recipients** do budget (até 5 emails, sem precisar de role billing)
- **Por que as outras estão erradas:** mudar threshold rules → não muda QUEM recebe; Cloud Monitoring channels → sistema separado de Billing; Pub/Sub → overkill, é para automação programática
- **Padrão geral:** visibilidade sem acesso admin = mecanismo de notificação dedicado do recurso, nunca promover a role

---

### [1.1 — IAM] Q5 do quiz / DQ 01 workbook: Stella monitorando VMs (group + role predefinida)
- **Errei porque:** escolhi "atribua a política de visualizador à Stella" — confundi "viewer" solto com a role granular correta, e atribuí direto à pessoa em vez de grupo
- **Correto:** **adicionar Stella a um Google Group + vincular o grupo a `roles/compute.viewer`** (predefinida específica de Compute, não a basic `roles/viewer`)
- **Por que as outras estão erradas:** "roles/compute.viewer direto à pessoa" → não-escalável; "compute.instances.get" → permission isolada não é role; "viewer policy" → basic role ampla demais
- **Mnemônico:** "Group > User. Predefinida específica > basic genérica."

---

### [1.1 — IAM] Q7 do quiz / DQ 04 workbook: Jane gerenciando objetos em todos os projetos
- **Errei porque:** pulei — não sabia que dava pra atribuir role no nível organizacional via grupo
- **Correto:** **grupo + `roles/storage.objectAdmin` no nível organizacional** (herda pra todos os projetos automaticamente)
- **Por que as outras estão erradas:** `objectCreator` só cria, não gerencia; `Editor` no nível Org é poder absurdo; replicar setting por projeto/bucket não escala
- **Padrão de prova:** "em todos os projetos da org" = grupo + role predefinida + nível organizacional

---

### [1.1 — IAM] Q8 do quiz / DQ 05 workbook: least privilege para novos grupos
- **Errei porque:** pulei — não tinha clareza sobre a hierarquia de preferência das roles
- **Correto:** **predefinidas e custom como padrão, basic só em exceção**
- **Por que as outras estão erradas:** Owner ou Editor como default = poder demais; "Viewer mais restritiva" ainda é basic, abrange tudo do projeto; custom para usuários individuais viola "grupo > usuário"
- **Mnemônico:** "Predefinida > Custom > Basic. Group > User. Menor escopo possível."

---

### [1.1 — IAM] Knowledge Check Q2 (2026-05-11): basic role mais baixa que altera estado
- **Errei porque:** escolhi "Administrator", que **não existe** como basic role no GCP
- **Correto:** **Editor** (`roles/editor`)
- **Por que as outras estão erradas:**
  - "Administrator" — não é basic role; só aparece em nome de predefinidas tipo `storage.objectAdmin`
  - **Viewer** — só lê, não altera estado
  - **Owner** — altera estado, mas é a mais ALTA (Editor é a mais baixa que altera)
- **Mnemônico:** **Viewer (Vê) → Editor (Edita) → Owner (Onipotente).** Apenas três basic roles. Em ordem.

---

### [1.1 — Interfaces GCP] Knowledge Check Q1 (2026-05-11): interface para scripting CLI [acertei, mas registro para fixar]
- **Acertei.** Resposta correta: **Cloud Shell**
- **Conceito-chave:** "set of command line executables" = `gcloud`, `gsutil`, `bq`, `kubectl`. Eles vivem no Cloud SDK / gcloud CLI (instalado localmente) ou no Cloud Shell (browser, pré-instalado e autenticado)
- **Distinção importante:** Cloud Shell ≠ gcloud CLI. Cloud Shell é o AMBIENTE; gcloud CLI é o conjunto de EXECUTÁVEIS. O Cloud Shell tem o gcloud CLI pré-instalado
- **Outras 3 interfaces (não-CLI):** Cloud Console (web UI), REST API / Client Libraries (programático), Cloud Mobile App (Android/iOS)

---

### [2.x — Networking] Quiz (2026-05-11): Load balancing regional low-cost para app de 3 camadas
- **Resposta correta:** **Standard tier regional external Application Load Balancer** (frontend, internet → web tier) + **regional internal Application Load Balancer** (backend, web tier → backend)
- **Por que:** tráfego local (Minneapolis/us-central1) → não precisa de Premium tier (global). Standard = mais barato. External ALB para tráfego da internet; Internal ALB para comunicação interna entre camadas
- **Por que as outras estão erradas:**
  - Opção B: internal proxy NLB como frontend → frontend precisa ser **external**, não internal
  - Opção C: global external + premium tier → caro e desnecessário para tráfego regional
  - Opção D: premium tier global → caro, tráfego é local
- **Mnemônico:** "Local traffic = Standard tier regional. Internet-facing = External. Between tiers = Internal."

---

### [2.x — Data] Quiz (2026-05-11): análise de projeção de vendas trimestrais com SQL
- **Resposta correta:** **BigQuery**
- **Por que:** workload **analítico** em larga escala + analistas familiarizados com SQL. BigQuery é data warehouse SQL-native, projetado para analytical queries
- **Por que as outras estão erradas:**
  - Cloud SQL → OLTP (transacional), não escala para analytics massivos
  - Spanner → banco relacional global distribuído, foco em consistência transacional
  - Firestore → NoSQL, sem suporte nativo a SQL analítico
- **Mnemônico:** "Análise + SQL + grande escala = BigQuery. Sempre."

---

### [2.x — Networking] Quiz (2026-05-11): qual load balancer opera em Layer 7?
- **Resposta correta:** **Global Application Load Balancer**
- **Por que:** Layer 7 = camada de aplicação (HTTP/HTTPS). "Application" no nome = Layer 7
- **Por que as outras estão erradas:** Network Load Balancers (regional passthrough, global proxy, regional internal proxy) operam em **Layer 4** (TCP/UDP)
- **Mnemônico:** "**Application** LB = Layer **7**. **Network** LB = Layer **4**."

---

### [2.x — Compute] Quiz (2026-05-11): foco em código, desenvolvimento rápido, portabilidade
- **Resposta correta:** **Package to container image → Cloud Run**
- **Por que:** palavra-chave **"portable"** → containers são portáveis por natureza. Cloud Run = serverless, deploy rápido, sem gerenciar infra
- **Por que as outras estão erradas:**
  - Cloud Run functions → serverless mas menos portável (vendor-specific)
  - Compute Engine VM → exige gerenciar infra, não é rápido
  - GKE + kubectl → mais complexo, não é "foco em código rapidamente"
- **Mnemônico:** "Portável = Container. Rápido sem infra = Cloud Run."

---

### [2.x — Compute] Quiz (2026-05-11): microservices, controle total de containers, sem gerenciar control plane
- **Resposta correta:** **Google Kubernetes Engine (GKE)**
- **Por que:** GKE gerencia o control plane automaticamente. Você tem controle total sobre containers, autoscaling e confiabilidade. Projetado para microservices
- **Por que as outras estão erradas:**
  - Compute Engine → você gerencia tudo (inclusive infra de SO)
  - App Engine → PaaS, pouco controle sobre containers
  - Cloud Run → serverless, menor controle sobre orquestração de containers
- **Mnemônico:** "Controle de container + sem control plane = GKE."

---

### [2.x — Storage] Quiz (2026-05-11): dashboards históricos, time-based, analítico (escolha 2)
- **Resposta correta:** **BigQuery + Bigtable**
- **Por que:**
  - **BigQuery** → data warehouse SQL, perfeito para analytics e dashboards visuais
  - **Bigtable** → wide-column NoSQL, projetado para dados de **séries temporais** (time-series) em alta escala
- **Por que as outras estão erradas:**
  - Firestore → NoSQL documentos, não é analítico
  - Cloud SQL → OLTP, não escala para analytics histórico massivo
  - Cloud Storage → armazenamento de objetos, não é banco de dados analítico
- **Mnemônico:** "Histórico + analítico = BigQuery. Time-series em escala = Bigtable."

---

### [2.x — Compute] Quiz (2026-05-11): dependências específicas de SO
- **Resposta correta:** **Compute Engine (VMs)**
- **Por que:** único serviço que dá controle **total** sobre o sistema operacional. Você escolhe, configura e personaliza o SO completamente
- **Por que as outras estão erradas:**
  - GKE / Cloud Run → containers compartilham o kernel do host, sem controle total do SO
  - App Engine → PaaS, zero acesso ao OS
- **Mnemônico:** "Controle de OS = Compute Engine. Sempre."

---

### [2.x — Compute] Quiz (2026-05-11): Ubuntu customizado, menor tempo, mínimas mudanças de código
- **Resposta correta:** **Compute Engine VMs** (lift-and-shift)
- **Por que:** lift-and-shift puro = zero mudança de código. Custom machine images suportam qualquer customização de Ubuntu
- **Por que as outras estão erradas:**
  - Kubernetes → exige containerização + orquestração, alto esforço
  - App Engine → exige adaptar o app ao modelo App Engine, possíveis mudanças de código
  - Cloud Run → exige containerização (Dockerfile), etapa extra
- **Mnemônico:** "Ubuntu customizado + zero mudança de código = Compute Engine lift-and-shift."

---

### [2.x — Storage] Quiz (2026-05-11): storage class para análise frequente de grandes volumes de dados
- **Acertei.** Resposta correta: **Standard**
- **Ordem das classes (mais → menos acessado):**
  | Classe | Frequência | Obs |
  |---|---|---|
  | Standard | Frequente/contínuo | Sem taxa de recuperação |
  | Nearline | ~1x/mês | Taxa por acesso |
  | Coldline | ~1x/trimestre | Taxa maior |
  | Archive | ~1x/ano | Taxa bem alta |
- **Mnemônico:** "**S**empre → **N**ovamente → **C**om → **A**traso = Standard → Nearline → Coldline → Archive"

---

### [5.2 — Service Accounts] Quiz (2026-05-12): cenário correto para usar Service Account
- **Acertei, mas hesitei entre A (individual GKE pods) e C (interactive analysis).**
- **Resposta correta:** **A — individual GKE pods** (mecanismo: Workload Identity vinculando KSA ↔ GSA, sem chaves expostas)
- **Por que C é armadilha:** "interactive" = HUMANO no teclado rodando queries / abrindo console. Humano usa **suas próprias credenciais** (`gcloud auth login`), nunca SA
- **Por que B erra:** dados de usuário em nome do usuário → **OAuth 2.0 user credentials**, não SA
- **Por que D erra:** devs locais → `gcloud auth application-default login` com a conta deles; distribuir chave de SA para dev é anti-padrão (vaza no Git, perde rastreabilidade)
- **Regra-mãe:** **humano no loop → credencial humana; código/container/VM/batch → Service Account**
- **Mnemônico:** "**I**nteractive = **I**ndivíduo (humano). **P**od = **P**rocesso (máquina)."

---

### [5.2 — Auth client-side] Quiz Q4 (2026-05-12): mobile app lendo Pub/Sub privado
- **Errei (não tinha ideia, precisei de eliminação guiada).**
- **Resposta correta:** **OAuth 2.0 user credentials** — usuário loga, consente, app recebe access token curto (1h) emitido em nome do usuário
- **Por que as outras erram:**
  - **API key** → só identifica projeto chamador para APIs PÚBLICAS (Maps, Translate). Não autoriza dado privado, não autentica usuário
  - **Service account key** → embarcar chave JSON no APK = desastre. Decompilação extrai a chave, vaza para sempre
  - **Environment provided service account** → só funciona dentro de **ambiente Google Cloud** (VM/GKE/Cloud Run via metadata server). Celular do usuário não tem metadata server
- **Matriz mestre — onde o código roda determina a credencial:**
  | Onde roda | Credencial |
  |---|---|
  | Celular/browser + dado do usuário | OAuth 2.0 user credentials |
  | Celular/browser + API pública | API key |
  | VM/GKE/Cloud Run/Function | Environment-provided SA |
  | Servidor on-premises | Workload Identity Federation |
- **Regra de ouro:** client-side **nunca** embarca secret de longa duração. Sempre token curto via OAuth
- **Mnemônico:** "Cliente = OAuth. Servidor GCP = SA do ambiente. Nunca chave JSON em APK."
- **Nuance arquitetural (do PDF oficial):** o app mobile **não** chama Pub/Sub diretamente. O fluxo é: Mobile → OAuth (token do usuário) → **backend seguro** → backend usa **própria SA** → Pub/Sub. A resposta da DQ continua OAuth, mas saiba que existe um backend no meio na arquitetura completa

---

### [5.2 — Auth interna GCP] Quiz (2026-05-12): app DENTRO do GCP autenticando em service APIs do GCP
- **Errei porque:** escolhi "Locally stored keys" interpretando "internal to Google Cloud environment" como "minhas chaves ficam guardadas internamente no ambiente". O enunciado fala da **localização da APLICAÇÃO** (roda dentro do GCP), não da localização da chave
- **Resposta correta:** **Temporary credentials** — tokens OAuth2 curtos (~1h) entregues pelo metadata server quando uma SA está anexada ao recurso (GCE/GKE/Cloud Run/Cloud Functions/App Engine). Rotação automática, zero secret em disco, ADC busca sozinho
- **Por que as outras estão erradas:**
  - **Locally stored keys** = chave JSON de SA no disco. O próprio Google diz "avoid service account keys whenever possible" — é fallback para apps **fora** do GCP que não têm metadata server. Usar dentro do GCP é trocar o seguro automático por arquivo estático sem rotação
  - **API keys** = só **identificam** o projeto (quota/billing), não **autenticam** principal. Maioria das APIs Cloud rejeita. Não dá pra anexar role IAM a uma API key
  - **User account credentials** = identidade de **humano** (`gcloud auth login`). Nunca pra app em produção: atrelada a pessoa, herda permissions amplas, exige fluxo interativo
- **Sinônimo importante:** "Temporary credentials" = "Environment-provided service account" (metadata server) — terminologia varia, conceito é o mesmo
- **Mnemônico:** "App dentro do GCP → SA anexada → metadata server → token temporário. Chave em disco só quando NÃO dá pra usar metadata server."
- **Matriz pra decorar:**
  | Quem? | Onde roda? | Credencial |
  |---|---|---|
  | Humano | Laptop | User account |
  | App | **Dentro GCP** | **Temporary credentials (metadata server)** ✅ |
  | App | Fora GCP | Workload Identity Federation > SA key |
  | App público | Qualquer | API Key (só APIs que aceitam) |

---

### [3.5 — Networking] Quiz "Virtual Networks" Q2 (2026-05-12): mínimo de IPs de uma VM
- **Errei porque:** marquei "Two: one internal + one external", assumindo que toda VM precisa de IP externo para funcionar/acessar internet
- **Correto:** **One: only an internal IP address** — externo é **opcional**
- **Por que externo não é obrigatório:**
  - Saída para internet (apt, docker pull, APIs) → roteada via **Cloud NAT** sem precisar de IP externo na VM
  - Acesso admin → **IAP TCP Forwarding** (túnel autenticado) em vez de SSH/RDP no IP público
  - Comunicação entre VMs internas → IP interno via VPC
- **Por que as outras erram:**
  - Two (interno + externo) → senso comum errado; externo é opcional
  - Three (interno + externo + alias) → alias é específico (ex.: GKE pods), opcional também
- **Padrão de produção:** VM criada com `--no-address` é o **default**. IP externo é exceção justificada.
- **Mnemônico:** "VM precisa de endereço **interno para existir**, externo só se for **conversar com fora** — e mesmo assim NAT + IAP cobrem 90% dos casos."

---

### [5.1 — Custom Roles] Quiz Q5 (2026-05-12): adicionar permissions a custom role existente
- **Errei porque:** escolhi "Delete the custom role and recreate" — pensei que recriar com novas permissions seria limpo
- **Resposta correta:** **Editar a definição da role localmente e rodar `gcloud iam roles update`**
- **Por que deletar/recriar quebra tudo:** todos os IAM bindings que apontavam para a role viram inválidos imediatamente. Todo principal (user/group/SA) que tinha a role **perde o acesso**. E o ID da role fica em quarentena 7-37 dias após delete — não pode reusar de cara
- **Por que as outras erram:**
  - "Criar nova role + migrar usuários" → trabalho duplicado, polui catálogo, janela de inconsistência
  - "Copiar + adicionar + deletar antiga" → o passo "deletar antiga" tem o MESMO problema do B (quebra bindings)
- **Fluxo correto:**
  ```bash
  gcloud iam roles describe ROLE_ID --project=PROJECT_ID --format=yaml > role.yaml
  # editar role.yaml adicionando as novas permissions
  gcloud iam roles update ROLE_ID --project=PROJECT_ID --file=role.yaml
  ```
- **Mnemônico:** "Custom role = **update**, nunca delete. Delete quebra bindings; update preserva tudo."

---

### [1.2 — Billing] Quiz Core Services Q3 (2026-05-14): o que acontece quando budget de $500 atinge 100%
- **Errei porque:** marquei "Todas as atividades do projeto serão suspensas". Intuição de que "se eu defini um teto, o teto é enforced". Outras clouds reforçam essa intuição errada (AWS Budgets actions, Azure Cost Management).
- **Correto:** **um email é enviado ao Billing Admin.** Budget alert é **apenas notificação**, **NUNCA** suspende serviço. A fatura continua subindo se ninguém agir.
- **Por que as outras estão erradas:**
  - "Nada acontece" → falso, o email É enviado
  - "Suspende todas as atividades" → ❌ ARMADILHA — alert nunca corta serviço
  - "Período de cortesia de 4 horas" → **inventado**, não existe
- **Como de fato cortar gasto (pra prova):** cadeia **Budget alert → Pub/Sub topic → Cloud Run function → desabilitar billing/deletar recurso**. Você (engenheiro) escreve a lógica; o GCP não faz por padrão.
- **Mnemônico:** "**No GCP, budget é régua, não disjuntor.** Alert = email. Cortar = você programa via Pub/Sub + Function."

---

### [4.6 — Cloud Trace] Quiz Observability Q1 (2026-05-14): propósito do Cloud Trace
- **Errei porque:** escolhi "reporting on resource consumption" — confundi com Cloud Monitoring (que mede CPU, memória, I/O)
- **Correto:** Cloud Trace = **reporting on latency** (quanto tempo cada parte de uma request leva, entre serviços)
- **Por que as outras estão erradas:**
  - Resource consumption → **Cloud Monitoring** (métricas de infraestrutura)
  - System errors → **Cloud Logging** + **Error Reporting**
  - Application errors → **Error Reporting** (agrega stack traces)
- **Mnemônico:** "**Trace = tempo** (latência). Nunca erros, nunca CPU. Trace rastreia o *caminho* e o *tempo* da request."

---

### [4.6 — SRE] Quiz Observability Q2 (2026-05-14): fundamento do SRE do Google
- **Errei porque:** escolhi "testing and release procedures" — associei SRE a DevOps/CI-CD automaticamente
- **Correto:** o fundamento do SRE é **monitoring** — sem visibilidade do sistema você não tem SLO, não tem error budget, não tem nada
- **Por que as outras estão erradas:**
  - Testing/release → práticas de engenharia/DevOps, não o fundamento de *operar* o sistema
  - Capacity planning → consequência do monitoring, não o fundamento
  - Root cause analysis → você só faz RCA *depois* que o monitoring alertou
- **Sequência mental SRE:** Monitoring (vejo) → Alerting (aviso) → Incident response (ajo) → RCA (aprendo) → Capacity planning (prevejo)
- **Mnemônico:** "SRE começa com **olhos abertos** (monitoring). Tudo mais vem depois."

---

## ⚠️ Labs pendentes para revisitar

### [Lab pendente — 2.2 Cloud Storage CSEK] Qwiklabs "Cloud Storage features", Tasks 3 e 4 (2026-05-14)
- **Status:** parcialmente completo — Tasks 1, 2, 5, 6, 7 OK; **Tasks 3 e 4 bloqueadas pelo ambiente Qwiklabs**.
- **O que foi bloqueado:** upload com Customer-Supplied Encryption Key (CSEK) e rotação via `gsutil rewrite -k`.
- **Por que bloqueou:** Organization Policy do projeto de aula enforcing Google-managed encryption only. Erro retornado:
  ```
  PreconditionException: 412 Requested encryption type for object is not
  compliant with the bucket's encryption enforcement configuration.
  ```
- **Diagnóstico confirmado:** `gcloud storage buckets describe` retornou `encryption: null` (bucket limpo) — bloqueio veio de policy mais alta, fora do alcance do aluno.
- **Lição que importa pra feira:** CSEK está sendo aposentado em ambientes managed. Perder a chave = perder o dado pra sempre. **Indústria prefere CMEK (Cloud KMS)** pelo mesmo controle com rotação gerenciada e recovery possível. Quando o enunciado da DQ disser "we manage our own keys outside GCP" → CSEK; "we want to control rotation and revocation" → CMEK.
- **Bugs operacionais que cometi (não esquecer):**
  1. Digitei `x` por engano no nano e salvei → `.boto` corrompeu → `gsutil` inteiro quebrou. Recovery: `rm .boto && gsutil config -n`.
  2. Ctrl+W do nano fecha aba do navegador. **Solução:** usar `sed -i` direto no shell, ou abrir Cloud Shell em janela própria.
  3. `$variavel` ≠ `nome-literal`. `gs://$qwiklabs-...` expande `$qwiklabs` (vazio) → vira `gs:///-...` → erro `Invalid bucket name`.
  4. Cloud Shell perde variáveis entre sessões → sempre re-exportar e confirmar com `echo $VAR`.
- **Como completar antes da feira:** re-executar o lab fora do Qwiklabs (conta pessoal com créditos GCP). Documentação completa do que **seria** feito está em `modulos/02-planning/2.2-cloud-storage.md` na seção `## Labs > Task 3 e Task 4`.
- **Comando-mestre da rotação (decorar mesmo sem ter feito na prática):**
  ```bash
  gsutil rewrite -k gs://<bucket>/<objeto>
  ```
  Lê o objeto com `decryption_key1` (chave antiga), escreve in-place com `encryption_key` (chave nova), sem download nem mudança de URL/generation.

---

### [3.5 — Hybrid connectivity] Quiz Elastic GCI (2026-05-15) Q2: não atende requisitos de peering, como conectar a Workspace e YouTube?
- **Errei porque:** marquei **Partner Interconnect** — vi "cannot meet requirements" e pulei para "vai via parceiro"
- **Correto:** **Carrier Peering**
- **Por quê:** Workspace e YouTube são **serviços públicos do Google** → território de **Peering services**, não Interconnect. Interconnect (Dedicated/Partner) só acessa RFC 1918 da sua VPC. Se não atende requisitos de **Direct Peering** (presença em PoP, volume de tráfego), o fallback é **Carrier Peering** (mesmo conjunto de serviços públicos via carrier parceiro).
- **Por que Partner Interconnect está errado:** Partner Interconnect resolve falta de **colocation facility**, não falta de **peering requirements**. Categoria completamente diferente.
- **Mnemônico:** Workspace/YouTube/APIs públicas = **Peering** (Direct ou Carrier). RFC 1918/VPC privada = **Interconnect** (Dedicated ou Partner).

---

### [3.5 — Hybrid connectivity] Quiz Elastic GCI (2026-05-15) Q3: serviço de Interconnect que exige colocation facility + 10 Gbps por link
- **Errei porque:** marquei **Direct Peering** — confundi porque Direct Peering também é 10 Gbps por link
- **Correto:** **Dedicated Interconnect**
- **Por quê:** as duas pegadinhas que desempatam:
  1. **"Colocation facility"** = Dedicated Interconnect. Direct Peering usa **Edge PoP (Point of Presence)**, não colocation.
  2. **"Cloud Interconnect service"** literal — Direct Peering não é Interconnect, é Peering.
- **Mnemônico:**
  - Colocation facility + 10/100 Gbps + SLA + RFC 1918 → **Dedicated Interconnect**
  - Edge PoP + 10 Gbps + sem SLA + IPs públicos → **Direct Peering**


---

### [3.5 — LB] Quiz autoscaling MIG: quais policies são aplicáveis (multi-select)
- **Errei porque:** marquei só "CPU utilization" achando que a pergunta queria a policy "principal" ou mais comum. Não percebi que era multi-select e que TODAS as 4 opções são policies válidas.
- **Correto:** **CPU utilization + Monitoring metrics + Queue-based workload + Load balancing capacity** — as 4 categorias de autoscaling policy do MIG.
- **Por que as outras estão certas (todas):**
  - **CPU utilization** → policy nativa, target médio de CPU do grupo.
  - **Monitoring metrics** → qualquer métrica do Cloud Monitoring (memory, p95 latency, métricas custom da app).
  - **Queue-based workload** → fila Pub/Sub como gatilho (worker escala com mensagens pendentes); inclui também **schedule** (horário/duração/recorrência).
  - **Load balancing capacity** → utilização do backend service do LB (RPS ou CPU) como gatilho.
- **Mnemônico:** "**C-M-Q-L**" — **C**PU, **M**onitoring, **Q**ueue, **L**B capacity. Se a pergunta diz "**which of the following are** ... applicable" (sem "best" / "primary"), **assuma multi-resposta** e marque tudo que for verdade.


---

### [3.2 — GKE Module 3 / Object Management] Quiz Module 3 Q1 (2026-05-18): como deployar várias cópias de um app pra balanceamento de carga
- **Errei porque:** marquei "Crie manifestos de Pod nomeados separadamente para cada instância". Caí na armadilha "Pod = pet" — pensei em criar N manifests, sem perceber que Pod solto é descartável e não se auto-cura.
- **Correto:** **Crie um manifesto de Deployment que especifique o número de réplicas**.
- **Por quê:** Pod (Sub-bloco 12.3) é ephemeral, não se auto-cura, não foi feito pra rodar pra sempre. Quem garante "sempre N réplicas vivas" é o **Deployment** → ReplicaSet → Pods. Se um pod cai, o ReplicaSet recria. Atualizar imagem = mudar 1 campo do Deployment (rolling update automático).
- **Por que as outras erradas:**
  - **"Manifesto de Service LoadBalancer com replicas"** → Service **não tem campo replicas**. Service só roteia tráfego pra pods existentes (via label selector); não cria pods.
  - **"Implante o manifesto de Pod várias vezes"** → Nome é único por namespace; `kubectl apply` é idempotente, não duplica. E mesmo se renomeasse, ainda seriam Pods soltos (mesma armadilha).
  - **"Manifestos de Pod separados"** → mesma armadilha do que marquei.
- **Mnemônico:** "**Pod = cattle, não pet.**" Sempre que a questão pedir "N réplicas + alta disponibilidade", a resposta é **Deployment**, nunca Pod direto.

---

### [3.2 — GKE Module 3 / Autopilot vs Standard] Quiz Module 3 Q2 (2026-05-18): caso de uso para o modo Standard
- **Errei porque:** marquei "Você precisa de tipos de máquinas baseados em cargas de trabalho". Raciocinei "Standard = mais customizável, então você escolhe machine type" — mas a frase descreve **automação baseada em workload**, que é literalmente o Pilar 1 do Autopilot.
- **Correto:** **Você precisa de acesso SSH aos nós.**
- **Por quê:** Autopilot **bloqueia SSH** (Sub-bloco 11.3 — locked-down nodes, sem privilege escalation). Se a empresa exige acesso direto ao node (debug profundo, agente legado), **só Standard atende**.
- **Por que as outras erradas (todas são Autopilot):**
  - **"Evitar configuração de cluster"** → Pilar do Autopilot: hands-off.
  - **"Máquinas baseadas em workload"** → Pilar 1 do Autopilot: ele auto-define machine type pelos pods declarados.
  - **"Pagar só pelos Pods"** → Pilar 4 do Autopilot: pay-per-pod.
- **Mnemônico de desempate Autopilot ↔ Standard:**
  - Tem palavras "automático / baseado em workload / hands-off / evitar configurar / pagar só pelos pods" → **Autopilot**
  - Tem palavras "SSH / privileged / hostPath / Ubuntu / GPU custom / acesso direto ao node" → **Standard**
  - Quem **escolhe machine type baseado em workload** = **Autopilot** (não Standard — em Standard quem escolhe é você, sem olhar workload automaticamente).

---

### [3.2 — GKE Module 4 / Introspection] Quiz Module 4 Q2 (2026-05-19): qual comando identifica quais containers estão OK e quais estão falhando num Pod
- **Errei porque:** marquei `kubectl exec`. Associei "investigar problema no container" → "entrar no container" → `exec`. Mas a pergunta é sobre **identificar onde está o problema** (passo de diagnóstico), não sobre investigar dentro de um container já identificado.
- **Correto:** **`kubectl describe pod`**.
- **Por quê:** `describe pod` tem a seção `Containers:` que lista **cada container individualmente** com `State` (Running/Waiting/Terminated), `Reason`, `RestartCount` e `Last State`. Numa única chamada você vê quais estão saudáveis e quais estão em CrashLoopBackOff/OOMKilled/etc.
- **Por que as outras erradas:**
  - **`kubectl exec`** → executa um **comando dentro de UM container específico**. Não lista nem inspeciona — é manipulação, não diagnóstico. E pressupõe que você **já sabe** em qual container quer entrar.
  - **`kubectl get pod`** → mostra agregado tipo `READY 1/2`. Sabe que **algum** container está mal, mas **não qual**. Visão por-pod, não por-container.
  - **`kubectl logs`** → mostra logs de **um** container (via `-c`). Pra comparar todos teria que rodar N vezes, e mesmo assim só dá os logs (não o State do container).
- **Mnemônico:** **GDLE — Get → Describe → Logs → Exec** (Sub-bloco 3.9 do Module 4 = ordem da menor invasão pra maior). Pra **identificar** containers com problema, você está em **D (Describe)**, não em E (Exec).
- **Regra de desempate (cai sempre):**
  - "Status de alto nível, visão geral" → **Get**
  - "Qual container falhou? Por que K8s não escalou? Eventos do Pod?" → **Describe**
  - "O que o app dentro do container disse?" → **Logs**
  - "Quero rodar comando dentro do container" → **Exec**

---

### [3.3 — Cloud Run] Quiz Module 3 Q1 (2026-05-20): quais produtos podem construir containers (3)
- **Errei porque:** marquei só Cloud Run + Docker (2/3). Esqueci de marcar **Construção em nuvem** (Cloud Build).
- **Correto:** **Docker + Cloud Build + Cloud Run**.
- **Por quê:**
  - **Docker** → `docker build` local com Dockerfile.
  - **Cloud Build** → `gcloud builds submit --tag` (Dockerfile) ou `--pack` (Buildpacks) — builda na infra do Google.
  - **Cloud Run** → `gcloud run deploy --source .` faz build (via Cloud Build com Dockerfile OU Buildpacks), push e deploy de uma vez.
- **Por que Registro de Artefatos (Artifact Registry) está errado:** AR é onde a imagem **fica armazenada**, não onde é construída. É registry/repository, não builder.
- **Mnemônico:** "**Builder ≠ Registry.**" Docker/Cloud Build/Cloud Run buildam; Artifact Registry guarda. Lembrar do diagrama do Bloco 10.8 (3 caixas: Docker/Cloud Build/Cloud Run).

---

### [3.3 — Cloud Run] Quiz Module 3 Q2 (2026-05-20): integrar Cloud Run com APIs e recursos Google Cloud (3)
- **Errei porque:** marquei "**Use a conta de serviço PADRÃO de tempo de execução** para acessar APIs do Google Cloud" — caí na pegadinha clássica. Achei que "default = recomendado". E esqueci de marcar **"Conecte-se aos serviços do Google Cloud usando bibliotecas de cliente"**.
- **Correto:**
  - ✅ **Secret Manager** para credenciais de DB
  - ✅ **Serverless VPC Access** para recursos internos da VPC (Memorystore, Cloud SQL priv IP)
  - ✅ **Bibliotecas de cliente** (client libraries) — pegam a SA do service automaticamente, geram token transparente
- **Por que "conta de serviço padrão" está ERRADO:** a default SA do Cloud Run = **Compute Engine SA com role Editor no project** = read/write em **tudo**. Viola least privilege. Recomendação real: **criar SA per-service com apenas as permissões mínimas** (ex: só `roles/datastore.user` se só lê Firestore).
- **Mnemônico:** "**Default SA = trap.**" Sempre que aparecer "default service account" como resposta certa numa questão de segurança, desconfie. Bloco 10.15 + 10.10.

---

### [3.3 — Cloud Run] Quiz Module 3 Q4 (2026-05-20): características de apps adequadas pro Cloud Run (3)
- **Errei porque:** marquei "**A aplicação depende de um sistema de arquivos local persistente**" — não percebi que era a opção INVERTIDA (a única que **desqualifica** a app). E esqueci de marcar **"A aplicação está em um container"**.
- **Correto:**
  - ✅ **Está em um container** (ou linguagem suportada por Buildpacks: Go/Java/Node.js/Python/.NET)
  - ✅ **Responde a request dentro do timeout** configurado (máx 1h)
  - ✅ **Escuta HTTP em porta especificada** (`$PORT`, default 8080)
- **Por que "FS local persistente" ELIMINA a app:** Cloud Run só oferece FS **efêmero in-memory** (tmpfs, consome RAM). Dados gravados **NÃO sobrevivem** ao restart da instância. Pra persistir: Filestore (NFS, exige 2nd gen), Cloud Storage FUSE, ou client libs pra DB.
- **Mnemônico:** "**Cloud Run é amnésico.**" Cada nova container instance começa com FS zerado. Se app precisa "lembrar" entre requests via disco local → NÃO cabe. Vai pra Compute Engine ou GKE com Persistent Volume. Bloco 10.1.
- **Cuidado da prova:** questões de "checklist de adequação" misturam **requisitos positivos** (container, HTTP, timeout) com **requisitos negativos** (não-persistente). A opção sobre FS persistente é o "distrator do distrator" — parece característica positiva, mas é a única que mata o fit.

---

### [4.6 — Monitoring] Quiz "Monitoring critical systems" Q1 (2026-05-21): qual interface mostra um chart com ratio 500 / total responses
- **Errei porque:** marquei **Metrics Explorer** — argumentei que a UI tem widget "Ratio" nativo (numerator/denominator). Isso é verdade no produto, mas é a leitura errada pro quiz.
- **Correto:** **MQL** (Monitoring Query Language).
- **Por que a leitura didática manda MQL:**
  - **Metrics Explorer** = UI baseline pra plotar **uma** métrica
  - **MQL/PromQL** = ferramentas pra **lógica entre métricas** (razão, percentil, agregação cross-resource)
  - "Ratio 5xx / total" é o **exemplo canônico** que motiva ensinar query language no módulo. O quiz testa se você absorveu "queries complexas → linguagem", não "a UI faz tudo".
- **Por que as outras estão erradas:**
  - **Uptime check** → não plota nada, é sonda pra disponibilidade
  - **Liveness probe** → K8s, decide se kubelet reinicia container
- **Regra de desempate (cai sempre):**
  - "Plotar **uma** métrica" → **Metrics Explorer**
  - "**Razão**, **percentil**, **agregação cross-resource**" → **MQL** ou **PromQL**
  - "Notificar quando app cai" → **Uptime check**
  - "Probe interna do cluster" → **Liveness/Readiness probe**
- **Mnemônico:** "**Uma métrica = Explorer. Operação entre métricas = linguagem.**"

---

### [4.6 — Monitoring] Quiz "Monitoring critical systems" Q3 (2026-05-21): notificar quando aplicação cai — qual ferramenta GCP
- **Errei porque:** marquei **Health check** — confundi com a ferramenta de Cloud Monitoring. Health check em GCP é **outra coisa**.
- **Correto:** **Uptime check** (Cloud Monitoring).
- **Por que Health check está errado:** **Health check** em GCP é probe específico de **Load Balancer** — o LB usa pra decidir se manda tráfego pro backend (decisão de roteamento). **NÃO notifica admin** quando algo cai.
- **Por que Uptime check é a resposta:** Uptime check é o serviço de Cloud Monitoring que faz sondagem HTTP/HTTPS/TCP de **múltiplas regiões geográficas**, valida DNS+TLS+200+latência, e quando falha **dispara alert policy → notification channel** (email/Slack/PagerDuty). É o "first line of defense" pra availability externa.
- **Tabela de desambiguação (cai sempre):**
  | Termo | Domínio | Pra quê |
  |-------|---------|---------|
  | **Uptime check** | Cloud Monitoring | Alertar on-call se app cai (black-box, externo) |
  | **Health check** | Load Balancer | LB decide se manda tráfego pro backend |
  | **Liveness probe** | K8s/GKE | kubelet decide se reinicia container |
  | **Readiness probe** | K8s/GKE | Service decide se inclui pod no endpoint |
- **Mnemônico:** "**Uptime = quem te acorda. Health = quem o LB consulta.** Liveness/Readiness moram no cluster."


---

### [4.6 — Logging/Monitoring] Quiz Logging Q2 (2026-05-22): comparar utilização de VMs prod/dev/test
- **Errei porque:** marquei **C** (exportar pra Cloud Storage + Cloud Run functions pra gerar relatório com base em tags). Caí no apelo de "tag/label" mas escolhi o caminho que reconstrói algo que o Monitoring já faz nativo.
- **Correto:** **D** — adicionar label `estado` com valores `dev`/`test`/`prod` nas VMs e **agrupar por essa label no gráfico de Cloud Monitoring**.
- **Por que D é certo:** Cloud Monitoring tem **`group by label`** nativo. Você aplica label nos recursos → o Monitoring agrupa as séries temporais por valor da label automaticamente → comparação direta entre ambientes em UM gráfico, **sem código**.
- **Por que as outras estão erradas:**
  - **A (prefixo no name `dev-`/`test-`/`prod-`):** anti-padrão. `name` não tem agrupamento nativo — viraria regex frágil. Renomear VM = quebrar relatório.
  - **B (projetos separados + Dataflow agregando):** overengineering. Dataflow é pra streaming/transformação complexa; pra comparar 3 ambientes é canhão pra mosca. Separar em projetos é decisão arquitetural cara só pra esse use case.
  - **C (Cloud Storage + Cloud Run functions):** reinventa a roda. Monitoring já faz agrupamento por label. Construir pipeline de export + função custom = código a manter, dashboards manuais, sem nada a mais.
- **Padrão canônico GCP** (também aparece em [4.6-monitoring.md](modulos/04-operations/4.6-monitoring.md) no lab Monitoring Multiple Projects — labels `component=frontend` + `stage=dev`/`test` viraram Resource Groups). **Label é a chave universal de agrupamento.**
- **Mnemônico:** "**Vai agrupar? Usa label. Sempre.** Name é identidade, label é categoria."

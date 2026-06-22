# Cloud Engineer — Caderno de Estudo (Google Cloud ACE)

Acervo de estudo da certificação **Google Cloud Associate Cloud Engineer**, organizado pelos **5 domínios oficiais do exame**. O conteúdo foi construído de forma orgânica a partir do **Google Cloud Skills Boost** e do **ACE Workbook** — cada conceito documentado como **o quê + por quê + quando usar + armadilha de prova**, com o equivalente `gcloud` sempre que possível.

> **Status:** estudo concluído. Material mantido como **referência de consulta** sobre GCP (arquitetura, decisões de serviço, comandos). A prova oficial não foi realizada — o objetivo foi entender em profundidade para atuar como engenheiro de cloud.

---

## Mapa do repositório

| Caminho | O que é |
|---------|---------|
| [`modulos/`](modulos/) | Notas por domínio do exame (núcleo do caderno) |
| [`cenarios/`](cenarios/) | Teoria destilada em decisões de arquitetura para casos reais |
| [`flashcards.md`](flashcards.md) | Erros de questões + pegadinhas, para revisão rápida |
| [`_key-concepts-cross-cutting.md`](_key-concepts-cross-cutting.md) | Conceitos e armadilhas transversais (cheatsheet) |
| [`CLAUDE.md`](CLAUDE.md) | Convenções de documentação do caderno |
| [`.claude/skills/estudar-ace/`](.claude/skills/estudar-ace/) | Skill com o fluxo de documentação |

---

## Domínios (núcleo do estudo)

| # | Domínio | Subseções |
|---|---------|-----------|
| [1](modulos/01-setup-environment/README.md) | Setting up environment | 1.1 projects/IAM · 1.2 billing |
| [2](modulos/02-planning/README.md) | Planning & configuring | 2.1 compute · 2.2 storage · 2.3 network |
| [3](modulos/03-deploy/README.md) | Deploying & implementing | 3.1 GCE · 3.2 GKE · 3.3 Cloud Run · 3.4 data · 3.5 networking · 3.6 IaC |
| [4](modulos/04-operations/README.md) | Ensuring operation | 4.1 GCE · 4.2 GKE · 4.3 Cloud Run · 4.4 storage · 4.5 networking · 4.6 monitoring/logging |
| [5](modulos/05-access-security/README.md) | Access & security | 5.1 IAM roles · 5.2 service accounts |

Cada README de domínio lista suas subseções, os tópicos cobertos e os arquivos detalhados (`X.Y-nome.md`).

---

## Cenários práticos

[`cenarios/`](cenarios/) mapeia conceitos GCP em arquiteturas defensáveis para sistemas reais (Portaria, agent WhatsApp), com escolha de serviço justificada e evolução por escala. Ver [`cenarios/README.md`](cenarios/README.md).

---

## Convenções de documentação

Resumo (detalhes em [`CLAUDE.md`](CLAUDE.md)):

- **Idioma:** português brasileiro.
- **Profundidade > concisão:** todo conceito cobre o quê / por quê / quando usar / armadilha de prova, com exemplo `gcloud`.
- **Arquivos de tópico** seguem `modulos/0N-.../X.Y-nome.md` com seções `## Conceitos`, `## Questionários`, `## Labs`, `## Cenário real`, `## Armadilhas de prova`.

---

## Como manter

Este README é um **índice**, não um cronograma — por isso envelhece pouco. Ao mexer no repositório:

1. **Novo arquivo de tópico** → adicione-o ao README do módulo correspondente (lista "Arquivos documentados"), não aqui.
2. **Nova pasta de topo** (irmã de `modulos/`/`cenarios/`) → adicione uma linha em **Mapa do repositório**.
3. **Novo cenário** → entra em `cenarios/`, listado no `cenarios/README.md`.
4. Mantenha este README sem datas, deadlines ou status de progresso — esse tipo de informação apodrece. Datas pertencem aos arquivos de tópico (ex.: "documentado em 2026-05-14").

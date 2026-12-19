# Rinha de Bots — Capitão Nascimento (`Tarzan no CS`)

Projeto desenvolvido para o evento **Rinha de Bots**, promovido pelo **Hype USP**. A proposta da competição era criar um bot em C capaz de enfrentar os bots de outros participantes em um simulador de combate por turnos.

Nosso bot, **Capitão Nascimento** (equipe **Tarzan no CS**), está implementado em [`src/bots/tarzan-no-cs.c`](src/bots/tarzan-no-cs.c) e foi desenvolvido em dupla com [Caique Costa](https://github.com/ccostafrias/). Todo o restante da estrutura (simulador, regras, `Makefile`, `Dockerfile` e bots de exemplo) foi fornecido pelo **Hype USP**.

## Nosso Bot: Capitão Nascimento

- **Arquivo:** `src/bots/tarzan-no-cs.c`
- **Nome:** `Capitao Nascimento`
- **Equipe:** `Tarzan no CS`
- **Estilo de jogo:** reativo e defensivo, priorizando sobrevivência (cura, defesa e contra-ataque) e acumulando energia para punir com `ATAQUE_PESADO`.

### Lógica de decisão (em ordem de prioridade)

1. **Abertura (`turno == 0`):** começa sempre com `RECARGA`.
2. **Com energia cheia para golpe pesado (`energia >= 2`):**
   - Se a vida estiver abaixo de `3`, prioriza `CURA` (se disponível) ou `DEFESA` (caso não tenha defendido no turno anterior).
   - Caso contrário, desfere `ATAQUE_PESADO`.
3. **Quando o oponente está sem energia (`oponente->energia == 0`) e temos `energia >= 1`:**
   - Se o oponente acabou de usar `DEFESA` e não possui mais contra-ataques, pune com ataque (`ATAQUE`).
   - Se a vida estiver abaixo de `3`, usa `CURA` (se disponível) ou volta a `RECARGA`.
4. **Quando o oponente tem energia para atacar (`oponente->energia >= 1`):**
   - Se a vida estiver abaixo de `3`, tenta `DEFESA` (se não tiver defendido no turno anterior) e, se não puder defender, usa `CURA` (se disponível).
   - Tendo contra-ataques restantes, usa `CONTRA_ATAQUE` para refletir possíveis golpes.
5. **Fallback:** caso nenhuma condição anterior se aplique, executa `RECARGA`.

## Regras do simulador

- **Formato:** todos contra todos (round-robin). Cada par disputa **1 combate** com **100 confrontos** de até **25 turnos** cada.
- **Estado inicial por confronto:** `3` de vida, `0` de energia, `3` curas e `3` contra-ataques.
- **Pontuação:** `abates + (vitórias × 10)` contra cada oponente.
- **Registro automático:** bots são carregados em tempo de linkagem via `__attribute__((section("bots"), used))` e `__attribute__((constructor))`.

### Ações

| Ação | Efeito | Restrição |
| --- | --- | --- |
| `RECARGA` | Recupera `1` de energia | — |
| `ATAQUE` | Causa `1` de dano (`0` contra `DEFESA`) | Custa `1` de energia |
| `ATAQUE_PESADO` | Causa `2` de dano (`1` contra `DEFESA`) | Custa `2` de energia |
| `DEFESA` | Anula `ATAQUE` e reduz dano de `ATAQUE_PESADO` | Máximo de `2` seguidas |
| `CURA` | Recupera `1` de vida (até `3`) | Máximo de `3` por confronto |
| `CONTRA_ATAQUE` | Reflete o ataque do oponente | Máximo de `3` por confronto |
| `VACILO` | Não faz nada | Aplicada automaticamente em ação inválida |

> **Observação:** o comentário em `src/tipos.h` cita `3` de dano para `ATAQUE_PESADO`, mas a implementação em `src/acoes/acoes.c` aplica `2` de dano (`1` se o alvo defender).

## Estrutura do projeto

```text
src/
├── main.c                  # Inicializa os bots, roda a simulação e gera relatórios
├── tipos.h                 # Tipos globais, enums e constantes
├── acoes/                  # Validação e execução das ações
├── bots/
│   ├── tarzan-no-cs.c      # Nosso bot (Capitão Nascimento - Tarzan no CS)
│   ├── bots.c / bots.h     # Estrutura Bot e estatísticas individuais
│   └── exemplo_bot*.c      # Bots de exemplo fornecidos pelo Hype USP
├── estatisticas/           # Cálculo de métricas gerais e stats_gerais.txt
└── jogo/                   # Loop de combates, confrontos e turnos
```

## Como compilar e executar

### Local (Linux / GCC)

```bash
make        # compila
make run    # compila e executa
make clean  # remove build/ e o executável
make re     # recompila do zero
```

### Docker

```bash
docker build -t rinha-de-bots .

# Linux / macOS
docker run --rm -v "$(pwd):/app" rinha-de-bots

# Windows
docker run --rm -v "C:\caminho\para\rinha_de_bots:/app" rinha-de-bots
```

## Saídas geradas

- Resumo das estatísticas de cada bot no

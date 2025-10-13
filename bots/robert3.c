#include "bots.h"
#include <stdlib.h>

static Acao tomar_decisao(const Bot *bot, const Bot *oponente, Historico hist_bot, Historico hist_oponente, unsigned short int turno) {
	if (turno == 0) {
        return RECARGA;
    }

    if (bot->energia >= 2){
        if (bot->vida < 3){
            if (bot->curas > 0){
                return CURA;
            }
            if (hist_bot[turno-1] != DEFESA) return DEFESA;
        }
        return ATAQUE_PESADO;
    }

    if (oponente->energia == 0){
        if (bot->energia >= 1){
            if (hist_oponente[turno-1] == DEFESA){
                if (oponente->contra_ataques == 0){
                    return bot->energia >= 2 ? ATAQUE_PESADO : ATAQUE;
                }

            }
            if (bot->vida < 3){
                if (bot->curas > 0){
                    return CURA;
                }
                return RECARGA;
            }
        }
    } 
    if (oponente->energia >= 1){
        if (bot->vida < 3){
            if (hist_bot[turno-1] != DEFESA) return DEFESA;
            if (bot->curas > 0){
                return CURA;
            }
        }
        if (bot->contra_ataques > 0) return CONTRA_ATAQUE;
    }        

    return RECARGA;
}

// Esta é a estrutura do seu bot, não mexa nesta linha
static Bot bot __attribute__((section("bots"), used)); // Apenas declaração

static void __attribute__((constructor)) registrar_bot(void) {
	/**********************************************************
	 * Chame esta função substituindo o segundo e o terceiro
	 * argumentos pelo nome do seu bot e o nome de sua equipe,
	 * respectivamente. Por exemplo:
	 * inicializa_bot(&bot, "Crododilo Bombardilo", "Hype - Eventos", (FuncaoDecisao)&tomar_decisao);
	 * Exceto por isso, não mexa nesta linha.
	 *********************************************************/
    inicializa_bot(&bot, "Robert3", "D'niro3", (FuncaoDecisao)&tomar_decisao);
}
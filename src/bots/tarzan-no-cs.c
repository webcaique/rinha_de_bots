#include "../acoes/acoes.h"
#include "bots.h"
#include <stdlib.h>

#define MAX_LIFE 3
#define MAX_CA 3

char * word(int n) {
    switch (n)
    {
    case 0:
        return "RECARGA";
        break;
    case 1:
        return "ATAQUE";
        break;
    case 2:
        return "ATAQUE_PESADO";
        break;
    case 3:
        return "DEFESA";
        break;
    case 4:
        return "CURA";
        break;
    case 5:
        return "CONTRA_ATAQUE";
        break;
    case 6:
        return "VACILO";
        break;
    default:
        return "";
        break;
    }
}

static int contar_acoes(const Historico hist, unsigned short int turno, Acao acao, int window) {
    int count = 0, start = turno - window;
    if (start < 0) start = 0;

    for (int i = start; i < turno; ++i) {
        if (hist[i] == acao) ++count;
    }

    return count;
}

static Acao tomar_decisao(const Bot *bot, const Bot *oponente, Historico hist_bot, Historico hist_oponente, unsigned short int turno) {
	if (turno == 0) {
        // printf("\n///////////\n");
        return RECARGA;
    }
    // else {
    //     printf("TURNO: %d | ACAO BOT: %s | ACAO OP: %s |\n", turno, word(hist_bot[turno-1]), word(hist_oponente[turno-1]));
    //     printf("         | VIDA BOT: %d | VIDA OP: %d |\n\n", bot->vida, oponente->vida);
    // }

    int spanAtaques = 3;

    double score;
    int oponenteDefesas = contar_acoes(hist_oponente, turno, DEFESA, 3);
    int oponenteAtaques = contar_acoes(hist_oponente, turno, ATAQUE, spanAtaques) + contar_acoes(hist_oponente, turno, ATAQUE_PESADO, spanAtaques);

    int random = rand() % 100;

    // Estágio 1: pouca vida
    if (bot->vida < 3) {
        if (!valida_acao(CURA, bot, hist_bot, turno))
            return CURA;
    }

    //Estágio 2: ofensivo
    if (bot->energia >= 2) {
        int wEnergiaBot = 10;
        int wVidaOponente = 25;
        int wContraAtaquesOponente = -30;

        score = 0;

        score += bot->energia * wEnergiaBot;
        score += (MAX_LIFE - oponente->vida + 1) * wVidaOponente;
        score += oponente->contra_ataques * wContraAtaquesOponente;
        if (oponente->energia == 0) score += 20;
        if (oponenteDefesas == 2) score *= 1.5;

        if (random < score) {
            if (!valida_acao(ATAQUE_PESADO, bot, hist_bot, turno))
                return ATAQUE_PESADO;
            if (!valida_acao(ATAQUE, bot, hist_bot, turno))
                return ATAQUE;
        }
    }

    // Estágio 3: defensivo
    if (oponente->energia >= 1) {
        int wEnergiaOponente = 25;
        int wVidaOponente = -20;
        int wAtaquesInimigo = 15;

        score = 25;

        score += oponente->energia * wEnergiaOponente;
        score += oponenteAtaques * wAtaquesInimigo;
        score += (MAX_LIFE - oponente->vida) * wVidaOponente;
        if (turno == 1) score -= 20;

        if (random < score) {
            if (!valida_acao(CONTRA_ATAQUE, bot, hist_bot, turno)) 
                return CONTRA_ATAQUE;
            if (!valida_acao(DEFESA, bot, hist_bot, turno)) 
                return DEFESA;
        }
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
    inicializa_bot(&bot, "Capitao Nascimento", "Tarzan no CS", (FuncaoDecisao)&tomar_decisao);
}
#ifndef MECANICAS_H
#define MECANICAS_H

#include "raylib.h"
#include "settings.h"

// LOGICA E POSICAO DO PLAYER
void update_player(PlayerSettings *player, GameSettings settings, Sound som,  float time);
// LOGICA E POSICAO DO INIMIGO
void update_inimigo(Enemy *inimigo, GameSettings settings, float time, char mapa[LINHAS][COLUNAS]);
// COLISOES DO PLAYER E INIMIGO NO MAPA
void checa_colisoes(char mapa[LINHAS][COLUNAS], PlayerSettings *player, Enemy inimigos[], int qnt_inim);
// LOGICA DO MACACO E BANANAS
void banana_macaco(Monkey *monkey, float time, PlayerSettings *player, Banana bananas[], char mapa[LINHAS][COLUNAS], Sound somMorte);
// FUNCAO QUE MAPEIA CHAO
int acha_chao(char mapa[LINHAS][COLUNAS], int col, int linha_inicial, int max_descida);

#endif
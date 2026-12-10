#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

#include "raylib.h"
#include "animacoes.h"
#include "constantes.h"

// BASE DE DADOS DE CONFIGURACOES DO JOGO, DO JOGADOR, DO INIMIGO, E DAS ANIMAÇOES

typedef struct GameSettings
{
    int screen_width;
    int screen_height;
    int target_fps;
    float gravity;
} GameSettings;

typedef enum GameState
{
    MENU,
    GAME,
    PAUSE,
    PLACAR,
    VITORIA,
} GameState;

typedef struct PlayerSettings
{
    float speed;
    float jump_force;
    Vector2 velocity;
    Vector2 position;
    Vector2 origem;
    Rectangle hitbox;
    bool is_grounded;
    bool alive;
    Direction direcao;
    PlayerState estado_player;
    int vidas;

} PlayerSettings;

typedef struct Enemy
{
    Vector2 position;
    Vector2 velocity;
    Rectangle hitbox;
    float cooldown;
    float speed;
    bool is_grounded;
    bool na_escada;
    bool alive;
    Direction direcao;

} Enemy;

typedef struct Banana
{
    Vector2 position;
    Rectangle hitbox;
    float lifetime;
    bool active;
} Banana;

typedef struct Monkey
{
    Vector2 position;
    Rectangle hitbox;
    float throw_cooldown;
    float throw_interval;
} Monkey;

typedef struct Ru
{
    Rectangle hitbox;
} Ru;

// FUNCAO QUE CARREGA O MAPA
int carrega_mapa(char nomeArquivo[], char mapa[LINHAS][COLUNAS]);
// FUNCAO QUE CARREGA ENTIDADES NO MAPA
void posicoes_mapa(PlayerSettings *player, Enemy inimigos[], int *inim_qntd, char mapa[LINHAS][COLUNAS], Monkey *monkey, Ru *ru);
// FUNCAO QUE DESENHA MAPA
void desenha_mapa(char mapa[LINHAS][COLUNAS], Texture2D chao, Texture2D escada, Texture2D ru);


#endif
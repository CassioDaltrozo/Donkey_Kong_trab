#ifndef CONSTANTES_H
#define CONSTANTES_H

// Matriz 30x30 do mapa
#define LINHAS 30
#define COLUNAS 30

// Tamanho de cada frame dentro do ficheiro da imagem original (256x256 por frame) (depois sera recortado para 32x32)
#define FRAME_WIDTH 256.0f
#define FRAME_HEIGHT 256.0f

// Tamanho dos blocos desenhados e renderização final das sprites
#define TAM_TILE 32.0f
#define RENDER_SIZE 32.0f

// Força do pulo para subir escada e para desce-la
#define SUBIR_ESCADA -450.0f
#define DESCER_ESCADA (2 * RENDER_SIZE)

// Chance de 0 a 100 do inimigo usar a escada
#define CHANCE_ESCADA 70
// Tempo antes do inimigo usar outra escada
#define COOLDOWN_ESCADA 1.5f
// Qntd maxíma de inimigos
#define MAX_INIM 10

// Hitbox da banana
#define BANANA_LARGURA 10.0f
#define BANANA_ALTURA 6.0f
// Máximo de bananas
#define MAX_BANANAS 5

// Vida maxima jogador
#define MAX_VIDAS 5

#endif
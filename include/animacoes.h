#ifndef ANIMACOES_H
#define ANIMACOES_H
#include "raylib.h"

typedef enum Direction
{
    LEFT = -1,
    RIGHT = 1,
} Direction;

typedef enum AnimationType
{
    REPEATING = 1,
    ONESHOT = 2,
} AnimationType;

typedef enum PlayerState
{
    IDLE,
    RUNNING,
    JUMPING,
    ATTACKING
} PlayerState;

typedef struct Animation
{
    int first_frame;
    int last_frame;
    int current_frame;
    int step;
    float speed;
    float duration_left;
    AnimationType type;
} Animation;

// UPDATE DE ANIMACAO
void animation_update(Animation *self);
// RESETA ANIMACAO PARA TROCA
void reset_animation(Animation *self);
// RETORNA FRAME 256X256 DO SPRITE
Rectangle animation_frame(Animation *self, int num_frames_per_row);

#endif
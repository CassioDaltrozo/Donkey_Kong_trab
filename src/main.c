#include "raylib.h"
#include "settings.h"
#include <stdbool.h>
#include <stdio.h>
#include "mecanicas.h"
#include "placar.h"

int main()
{

    // DEFINE VARIAVEIS INICIAIS E MAPA
    char mapa[LINHAS][COLUNAS], caminho[50];
    int inim_qntd = 0, fase = 1;
    float pontuacao = PONTUACAO_INICIAL, tempo_fase = 0.0f;
    double tempo_total = 0.0;

    // inicializacao do placar
    int qtd_placar = 0, tam_nome = 0;
    char nome[MAX_NOME] = "";
    bool entrou_placar = false;
    TIPO_PLACAR placar[MAX_PLACAR];
    carrega_placar(placar, &qtd_placar);

    // DEFINIÇÃO DE DADOS DO JOGO
    GameSettings settings = {
        .screen_width = (int)(COLUNAS * TAM_TILE),
        .screen_height = (int)(LINHAS * TAM_TILE),
        .target_fps = 60,
        .gravity = 1200.0f,
    };
    GameState estado_jogo = MENU;

    // DEFINICAO E ESTADO INICIAL DO PLAYER
    PlayerSettings player = {
        .speed = 150.0f,
        .jump_force = -270.0f,
        .direcao = RIGHT,
    };

    // DEFINICAO DOS INIMIGOS E DO RU
    Enemy goblins[MAX_INIM];

    Monkey monkey = {
        .throw_interval = 3.0f,
        .throw_cooldown = 3.0f,
        .hitbox = {0}};

    Banana bananas[MAX_BANANAS] = {0};

    Ru ru;

    // Inicialização das Animações
    Animation anim_idle = {.first_frame = 0, .last_frame = 3, .current_frame = 0, .step = 1, .speed = 0.08f, .duration_left = 0.08f, .type = REPEATING};
    Animation anim_run = {.first_frame = 4, .last_frame = 7, .current_frame = 4, .step = 1, .speed = 0.08f, .duration_left = 0.08f, .type = REPEATING};
    Animation anim_jump = {.first_frame = 8, .last_frame = 11, .current_frame = 11, .step = 1, .speed = 0.06f, .duration_left = 0.06f, .type = ONESHOT};
    Animation anim_attack = {.first_frame = 12, .last_frame = 15, .current_frame = 12, .step = 1, .speed = 0.06f, .duration_left = 0.06f, .type = ONESHOT};
    Animation anim_goblin = {.first_frame = 0, .last_frame = 3, .current_frame = 0, .step = 1, .speed = 0.08f, .duration_left = 0.08f, .type = REPEATING};
    Animation anim_macaco = {.first_frame = 0, .last_frame = 3, .current_frame = 0, .step = 1, .speed = 1.0f, .duration_left = 0.08f, .type = REPEATING};

    // INICIALIZAÇÃO DOS ESTADOS DE ANIMAÇÃO
    PlayerState previous_state = IDLE;
    Animation *current_anim = &anim_idle;

    // INICIALIZAÇÃO DA JANELA, AUDIO, FPS E TEXTURAS
    InitWindow(settings.screen_width, settings.screen_height, "Donkey Kong do RU");
    InitAudioDevice();

    SetTargetFPS(settings.target_fps);

    Texture2D pause_text = LoadTexture("assets/menus/cara.png");
    Texture2D menu_text = LoadTexture("assets/menus/tema_de_fundo.png");
    Texture2D player_text = LoadTexture("assets/jogador/jogador.png");
    Texture2D ladder_text = LoadTexture("assets/mapa/escada2.png");
    Texture2D goblin_text = LoadTexture("assets/inimigos/goblin.png");
    Texture2D macaco_text = LoadTexture("assets/inimigos/macaco.png");
    Texture2D grama_text = LoadTexture("assets/mapa/grama2.png");
    Texture2D ru_text = LoadTexture("assets/mapa/ru.png");
    Texture2D ceu_text = LoadTexture("assets/mapa/ceu.png");
    Sound jumpSound = LoadSound("assets/sons/jump.mp3");
    Sound somMorte = LoadSound("assets/sons/sommorte.mp3");
    Music musiquinhaTeste = LoadMusicStream("assets/musica/musicafundo.mp3");
    Music musiquinhaMenu = LoadMusicStream("assets/musica/bachsinfonia.mp3");

    PlayMusicStream(musiquinhaTeste);
    PlayMusicStream(musiquinhaMenu);

    // LOOP PRINCIPAL
    while (!WindowShouldClose())
    {
        // SWITCH 1: JOGO
        switch (estado_jogo)
        {
        case MENU:
            UpdateMusicStream(musiquinhaMenu);
            if (IsKeyPressed(KEY_ENTER))
            {
                estado_jogo = GAME;
                pontuacao = PONTUACAO_INICIAL;
                tempo_fase = 0.0f;
                tempo_total = 0.0;
                inim_qntd = 0;
                player.alive = true;
                player.vidas = MAX_VIDAS;
                player.velocity = (Vector2){0.0f, 0.0f};
                player.estado_player = IDLE;
                player.is_grounded = true;
                fase = 1;

                for (int i = 0; i < MAX_BANANAS; i++)
                {
                    bananas[i].active = false;
                }
                sprintf(caminho, "maps/mapa%d.txt", fase);

                carrega_mapa(caminho, mapa);

                posicoes_mapa(&player, goblins, &inim_qntd, mapa, &monkey, &ru);
            }
            else if (IsKeyPressed(KEY_R))
            {
                estado_jogo = PLACAR;
            }

            break;
        case GAME:
            if (IsKeyPressed(KEY_TAB))
                estado_jogo = PAUSE;

            if (!IsMusicStreamPlaying(musiquinhaTeste))
                PlayMusicStream(musiquinhaTeste);

            UpdateMusicStream(musiquinhaTeste);

            float delta_time = GetFrameTime();
            previous_state = player.estado_player;

            // LOGICA PRINCIPAL DO JOGO
            if (player.alive)
            {
                // Lógica e posição do player
                update_player(&player, settings, jumpSound, delta_time);

                // PONTUCAO
                tempo_fase += delta_time;
                tempo_total += delta_time;
                pontuacao -= (delta_time * 50.0f);

                // LOGICA DO MACACO E BANANAS
                banana_macaco(&monkey, delta_time, &player, bananas, mapa, somMorte);

                // TESTA SE O JOGADOR PERDE VIDA
                for (int i = 0; i < inim_qntd; i++)
                {
                    if (CheckCollisionRecs(player.hitbox, goblins[i].hitbox))
                    {
                        /*  LÓGICA DO ATAQUE COMENTADA DE ACORDO COM O ENUNCIADO DO TRABALHO
                        if (player.estado_player == ATTACKING)
                        {     
                            goblins[i].alive = false;
                            inim_qntd--;
                            PlaySound(somMorte);
                        }
                        else
                        {*/ 
                            player.vidas--;
                            player.position = player.origem;
                            PlaySound(somMorte);
                    }
                }

                if (CheckCollisionRecs(player.hitbox, monkey.hitbox))
                {
                    player.vidas--;
                    player.position = player.origem;

                    PlaySound(somMorte);
                }

                // TESTA SE O JOGADOR PASSOU DE FASE (colidiu com o ru)
                if (CheckCollisionRecs(player.hitbox, ru.hitbox))
                {
                    pontuacao += (float)bonus_tempo(tempo_fase);
                    tempo_fase = 0.0f;
                    player.velocity = (Vector2){0.0f, 0.0f};
                    player.estado_player = IDLE;
                    player.is_grounded = true;

                    for (int i = 0; i < MAX_BANANAS; i++)
                    {
                        bananas[i].active = false;
                    }

                    fase++;
                    sprintf(caminho, "maps/mapa%d.txt", fase);

                    if (carrega_mapa(caminho, mapa) == 0)
                    {
                        entrou_placar = entra_placar(placar, qtd_placar, (double)pontuacao);
                        nome[0] = '\0';
                        tam_nome = 0;
                        estado_jogo = VITORIA;
                    }
                    else
                    {
                        inim_qntd = 0;
                        player.position = player.origem;
                        //bug corrigido(jogador nasce em lugar aleatorio)
                        player.hitbox = (Rectangle){player.position.x, player.position.y, RENDER_SIZE, RENDER_SIZE};
                        posicoes_mapa(&player, goblins, &inim_qntd, mapa, &monkey, &ru);
                    }
                }
            }

            if (pontuacao < 0.0f)
                pontuacao = 0.0f;

            // Lógica e Colisão do Inimigo com o mapa
            for (int i = 0; i < inim_qntd; i++)
            {
                update_inimigo(&goblins[i], settings, delta_time, mapa);
                goblins[i].hitbox = (Rectangle){goblins[i].position.x, goblins[i].position.y, RENDER_SIZE, RENDER_SIZE};
            }
            checa_colisoes(mapa, &player, goblins, inim_qntd);
            player.hitbox = (Rectangle){player.position.x, player.position.y, RENDER_SIZE, RENDER_SIZE};

            // CASO DE FIM DE JOGO
            if (player.vidas <= 0)
            {
                player.alive = false;
                if (IsKeyPressed(KEY_Q))
                    estado_jogo = MENU;
            }

            // TROCA ESTADO DE ANIMAÇÃO DO JOGADOR
            switch (player.estado_player)
            {
            case IDLE:
                current_anim = &anim_idle;
                break;
            case RUNNING:
                current_anim = &anim_run;
                break;
            case JUMPING:
                current_anim = &anim_jump;
                break;
            case ATTACKING:
                current_anim = &anim_attack;
                break;
            }

            // ATUALIZA ANIMACAO DO PLAYER E INIMIGOs
            if (player.alive)
            {
                if (player.estado_player != previous_state)
                {
                    reset_animation(current_anim);
                }
                animation_update(current_anim);
            }
            animation_update(&anim_goblin);
            animation_update(&anim_macaco);

            break;

        case PAUSE:
            // logica do pause
            if (IsKeyPressed(KEY_ENTER))
                estado_jogo = GAME;
            else if (IsKeyPressed(KEY_Q))
                estado_jogo = MENU;

            break;

        case PLACAR:
            UpdateMusicStream(musiquinhaMenu);

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                estado_jogo = MENU;
            }
            break;

        case VITORIA:
            UpdateMusicStream(musiquinhaMenu);

            // LOGICA COMPLETA DA INSERCAO DO NICKNAME NO PLACAR
            int tecla = GetCharPressed();
            if (entrou_placar == true)
            {
                while (tecla > 0)
                {
                    if (((tecla >= 'a' && tecla <= 'z') || (tecla >= 'A' && tecla <= 'Z') || (tecla >= '0' && tecla <= '9') || tecla == '_' || tecla == '-') && tam_nome < MAX_NOME - 1)
                    {
                        nome[tam_nome] = (char)tecla;
                        tam_nome++;
                        nome[tam_nome] = '\0';
                    }
                    tecla = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && tam_nome > 0)
                {
                    tam_nome--;
                    nome[tam_nome] = '\0';
                }
                if (IsKeyPressed(KEY_ENTER) && tam_nome > 0)
                {
                    inserir_no_placar(placar, &qtd_placar, nome, tempo_total, (double)pontuacao);
                    salvar_placar(placar);
                    estado_jogo = PLACAR;
                }
            }
            else if (!entrou_placar)
            {
                if (IsKeyPressed(KEY_ENTER))
                {
                    estado_jogo = MENU;
                }
            }

            break;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // SWITCH 2: DESENHO
        switch (estado_jogo)
        {
        case MENU:
            DrawTexture(menu_text, 0.0f, 0.0f, WHITE);
            DrawText("ENTER para iniciar", 40, menu_text.height / 3, 30, DARKBLUE);
            DrawText("R para ranking", 40, menu_text.height / 2.5, 30, DARKBLUE);
            DrawText("ESC para sair", 40, menu_text.height / 2, 30, DARKBLUE);
            break;

        case GAME:

            DrawTexture(ceu_text, 0.0f, 0.0f, Fade(WHITE, 0.5f));

            Vector2 origem = {0.0f, 0.0f};
            float rotacao = 0.0f;

            desenha_mapa(mapa, grama_text, ladder_text, ru_text);

            // Desenha o Jogador
            if (player.alive)
            {
                Rectangle player_frame = animation_frame(current_anim, 4);
                Rectangle desenho_player = {player.position.x, player.position.y, RENDER_SIZE, RENDER_SIZE};

                // ATULIZA DIRECAO DO PLAYER NA SPRITE (inverte)
                if (player.direcao == LEFT)
                {
                    player_frame.width = -player_frame.width;
                }

                // DESENHA O PLAYER E HITBOX PARA TESTES
                DrawTexturePro(player_text, player_frame, desenho_player, origem, rotacao, WHITE);
                // DrawRectangleLines((int)player.hitbox.x, (int)player.hitbox.y, (int)player.hitbox.width, (int)player.hitbox.height, GREEN);
            }
            else
            {
                ClearBackground(GRAY);
                StopMusicStream(musiquinhaTeste);
                DrawText("GAME OVER! Pressione Q para sair", 300, 450, 20, RED);
            }

            DrawText(TextFormat("VIDAS RESTANTES: %d", player.vidas), 700, 10, 20, RED);

            // Desenha o Inimigo
            for (int i = 0; i < inim_qntd; i++)
            {
                if (goblins[i].alive)
                {
                    Rectangle goblin_frame = animation_frame(&anim_goblin, 4);
                    Rectangle desenho_goblin = {goblins[i].position.x, goblins[i].position.y, RENDER_SIZE, RENDER_SIZE};

                    // ATUALIZA DIRECAO DO INIMIGO NA SPRITE(inverte)
                    if (goblins[i].direcao == LEFT)
                    {
                        goblin_frame.width = -goblin_frame.width;
                    }

                    // DESENHA O INIMIGO E HITBOX PARA TESTES
                    DrawTexturePro(goblin_text, goblin_frame, desenho_goblin, origem, rotacao, WHITE);
                    // DrawRectangleLines((int)goblins[i].hitbox.x, (int)goblins[i].hitbox.y, (int)goblins[i].hitbox.width, (int)goblins[i].hitbox.height, RED);
                }
            }

            // desenha macaco
            Rectangle macaco_frame = animation_frame(&anim_macaco, 4);
            Rectangle desenho_macaco = {monkey.position.x, monkey.position.y, RENDER_SIZE, RENDER_SIZE};
            DrawTexturePro(macaco_text, macaco_frame, desenho_macaco, origem, rotacao, WHITE);

            // desenha bananas
            for (int i = 0; i < MAX_BANANAS; i++)
            {
                if (bananas[i].active)
                {
                    DrawEllipse((int)(bananas[i].position.x + BANANA_LARGURA / 2.0f), (int)(bananas[i].position.y + BANANA_ALTURA / 2.0f), 8, 4, YELLOW);
                    // DrawRectangleLines((int)bananas[i].position.x, (int)bananas[i].position.y, (int)BANANA_LARGURA, (int)BANANA_ALTURA, RED);
                }
            }

            // desenha placar no jogo
            DrawText(TextFormat("FASE: %d", fase), 20, 70, 24, BLACK);
            DrawText(TextFormat("PONTOS: %d", (int)pontuacao), 20, 10, 20, BLACK);
            DrawText(TextFormat("TEMPO: %.1fs", tempo_fase), 20, 40, 20, BLACK);

            break;

        case PAUSE:
            ClearBackground(LIGHTGRAY);
            DrawTexture(pause_text, 500.0f, 500.0f, LIGHTGRAY);
            DrawText("JOGO PAUSADO", 100, 150, 100, DARKBROWN);
            DrawText("Aperte ENTER (continuar) ou Q Para Menu", 110, 300, 35, DARKBROWN);
            DrawText("ESC para sair", 350, 400, 40, DARKBROWN);
            break;

        case PLACAR:
            DrawTexture(menu_text, 0.0f, 0.0f, WHITE);
            DrawRectangle(80, 50, 800, 550, Fade(RAYWHITE, 0.88f));
            DrawText("TOP 10 PLACAR", 120, 70, 32, BLACK);
            DrawText("PRESSIONE BACKSPACE PARA VOLTAR", 120, 560, 32, BLACK);

            int i, y;

            for (i = 0; i < MAX_PLACAR; i++)
            {
                y = 130 + i * 42;
                DrawText(TextFormat("%2d. %-19s %6.0f pts  (%.1fs)", i + 1, placar[i].nome, placar[i].pontuacao, placar[i].tempo), 120, y, 24, BLACK);
            }
            break;

        case VITORIA:
            DrawTexture(menu_text, 0.0f, 0.0f, WHITE);
            DrawRectangle(60, 40, 840, 560, Fade(RAYWHITE, 0.88f));
            DrawText("PARABENS! VOCE VENCEU!", 240, 80, 30, GREEN);
            DrawText(TextFormat("PONTUACAO FINAL: %.0f", (double)pontuacao), 310, 140, 24, BLACK);
            DrawText(TextFormat("TEMPO FINAL: %.1fs", (tempo_total)), 310, 190, 24, BLACK);

            if (entrou_placar)
            {
                DrawText("NOVO RECORDE! Digite seu nome (max 19 caracteres, s/ espaco)", 100, 260, 24, BLACK);
                DrawRectangleLines(230, 305, 500, 50, BLACK);
                DrawText(TextFormat("%s_", nome), 250, 325, 24, BLACK);
                DrawText("ENTER para salvar", 310, 380, 24, BLACK);
            }
            else
            {
                DrawText("Nao entrou no placar. Pressione ENTER para voltar ao menu.", 120, 280, 25, RED);
            }
            break;
        }

        // TERMINA SWITCH 2, DESENHO e LOOP
        EndDrawing();
    }

    // DESCARREGA MUSICA, TEXTURAS, FECHA AUDIO E JANELA
    UnloadMusicStream(musiquinhaTeste);
    UnloadMusicStream(musiquinhaMenu);
    UnloadSound(jumpSound);
    UnloadSound(somMorte);
    UnloadTexture(menu_text);
    UnloadTexture(pause_text);
    UnloadTexture(ladder_text);
    UnloadTexture(ceu_text);
    UnloadTexture(player_text);
    UnloadTexture(goblin_text);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}

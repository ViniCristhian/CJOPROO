#include "raylib.h"

#include "Oni.hpp"
#include "Samurai.hpp"
#include "Takoyaki.hpp"

#include <algorithm>
#include <memory>
#include <vector>

int main()
{
    const int larguraTela = 1920;
    const int alturaTela = 1080;
    InitWindow(larguraTela, alturaTela, "Takoyaki Fast");
    InitAudioDevice();
    SetTargetFPS(60);
    ChangeDirectory(GetApplicationDirectory());

    {
        Samurai samurai;
        Texture2D cenario = LoadTexture("../src/assets/img/cenario.jpg");
        Texture2D texturaTakoyaki = LoadTexture("../src/assets/img/takoyaki.png");
        Texture2D texturaOni = LoadTexture("../src/assets/img/oni.png");
        Music musica = LoadMusicStream(
            "../src/assets/music/tubebackr & Tetuano - OSAKA (freetouse.com).mp3");
        PlayMusicStream(musica);

        int pontuacao = 0;
        bool fimDeJogo = false;
        std::unique_ptr<Takoyaki> takoyaki;
        std::vector<std::unique_ptr<Oni>> onis;

        const auto gerarTakoyaki = [&]() {
            Vector2 posicao = {
                static_cast<float>(GetRandomValue(40, larguraTela - 40)),
                static_cast<float>(GetRandomValue(110, alturaTela - 40))
            };
            const Vector2 samuraiPosicao = samurai.ObterPosicao();
            for (int tentativa = 0; tentativa < 12; ++tentativa) {
                posicao = {
                    static_cast<float>(GetRandomValue(40, larguraTela - 40)),
                    static_cast<float>(GetRandomValue(110, alturaTela - 40))
                };
                const float dx = posicao.x - samuraiPosicao.x;
                const float dy = posicao.y - samuraiPosicao.y;
                if (dx * dx + dy * dy > 140.0f * 140.0f) break;
            }

            takoyaki = std::make_unique<Takoyaki>(posicao, 44.0f);
        };

        const auto gerarOni = [&]() {
            const int lado = GetRandomValue(0, 3);
            Vector2 posicao;
            if (lado == 0) {
                posicao = { -40.0f, static_cast<float>(GetRandomValue(80, alturaTela - 40)) };
            } else if (lado == 1) {
                posicao = { static_cast<float>(larguraTela + 40),
                            static_cast<float>(GetRandomValue(80, alturaTela - 40)) };
            } else if (lado == 2) {
                posicao = { static_cast<float>(GetRandomValue(40, larguraTela - 40)), -40.0f };
            } else {
                posicao = { static_cast<float>(GetRandomValue(40, larguraTela - 40)),
                            static_cast<float>(alturaTela + 40) };
            }

            const float velocidade = 100.0f + std::min(pontuacao / 100 * 5.0f, 100.0f);
            onis.push_back(std::make_unique<Oni>(posicao, velocidade));
        };

        gerarTakoyaki();

        while (!WindowShouldClose())
        {
            const float deltaTime = GetFrameTime();
            UpdateMusicStream(musica);

            if (!fimDeJogo)
            {
                samurai.Atualizar(deltaTime);

                if (takoyaki && takoyaki->ColideCom(samurai))
                {
                    pontuacao += 100;
                    gerarTakoyaki();
                    gerarOni();
                }

                const Vector2 samuraiPosicao = samurai.ObterPosicao();
                for (const std::unique_ptr<Oni>& oni : onis)
                {
                    oni->Atualizar(deltaTime, samuraiPosicao);
                }

                onis.erase(std::remove_if(onis.begin(), onis.end(), [&](const auto& oni) {
                    if (!oni->ColideCom(samurai)) return false;
                    samurai.ReceberDano();
                    return true;
                }), onis.end());

                fimDeJogo = samurai.EstaDerrotado();
            }
            else if (IsKeyPressed(KEY_ENTER))
            {
                pontuacao = 0;
                onis.clear();
                samurai.Reiniciar();
                fimDeJogo = false;
                gerarTakoyaki();
            }

            BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(cenario,
                           { 0.0f, 0.0f, static_cast<float>(cenario.width), static_cast<float>(cenario.height) },
                           { 0.0f, 0.0f, static_cast<float>(larguraTela), static_cast<float>(alturaTela) },
                           { 0.0f, 0.0f },
                           0.0f,
                           WHITE);

            if (!fimDeJogo)
            {
                if (takoyaki) takoyaki->Desenhar(texturaTakoyaki);
                for (const std::unique_ptr<Oni>& oni : onis) oni->Desenhar(texturaOni);
                samurai.Desenhar();
                DrawText(TextFormat("PONTOS: %d", pontuacao), 24, 24, 26, GOLD);
                DrawText(TextFormat("VIDAS: %d", samurai.ObterVidas()), 24, 58, 22, WHITE);
                DrawText("Mova com WASD ou as setas", larguraTela - 310, 28, 18, WHITE);
            }
            else
            {
                DrawRectangle(0, 0, larguraTela, alturaTela, Fade(BLACK, 0.65f));
                const char* titulo = "FIM DE JOGO";
                const char* instrucoes = "Pressione ENTER para jogar novamente";
                DrawText(titulo, larguraTela / 2 - MeasureText(titulo, 48) / 2,
                         alturaTela / 2 - 50, 48, RED);
                const char* resultado = TextFormat("Pontuacao: %d", pontuacao);
                DrawText(resultado, larguraTela / 2 - MeasureText(resultado, 26) / 2,
                         alturaTela / 2 + 10, 26, WHITE);
                DrawText(instrucoes, larguraTela / 2 - MeasureText(instrucoes, 20) / 2,
                         alturaTela / 2 + 55, 20, GOLD);
            }
            EndDrawing();
        }

        UnloadMusicStream(musica);
        UnloadTexture(cenario);
        UnloadTexture(texturaTakoyaki);
        UnloadTexture(texturaOni);
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}

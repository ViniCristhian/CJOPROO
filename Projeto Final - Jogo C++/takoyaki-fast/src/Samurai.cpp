#include "Samurai.hpp"

#include <algorithm>

Samurai::Samurai()
{
    texture = LoadTexture("../src/assets/img/samurai.png");
    largura = 82.0f;
    altura = 96.0f;
    posicao = {
        (GetScreenWidth() - largura) / 2.0f,
        (GetScreenHeight() - altura) / 2.0f
    };

    velocidade = 360.0f;

    vidas = 3;
}

Samurai::~Samurai() {
    if (texture.id != 0)
        UnloadTexture(texture);
}

void Samurai::Atualizar(float deltaTime)
{

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        posicao.x += velocidade * deltaTime;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        posicao.x -= velocidade * deltaTime;

    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        posicao.y += velocidade * deltaTime;

    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        posicao.y -= velocidade * deltaTime;

    verificaLimitisTela();
}

void Samurai::Desenhar() const
{
    DrawTexturePro(texture,
                   {0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height)},
                   {posicao.x, posicao.y, largura, altura},
                   {0.0f, 0.0f},
                   0.0f,
                   WHITE);
}

Rectangle Samurai::ObterLimites() const
{
    return {
        posicao.x + largura * 0.15f,
        posicao.y + altura * 0.12f,
        largura * 0.70f,
        altura * 0.78f
    };
}

void Samurai::verificaLimitisTela() {
    posicao.x = std::clamp(posicao.x, 0.0f, GetScreenWidth() - largura);
    posicao.y = std::clamp(posicao.y, 0.0f, GetScreenHeight() - altura);
}

Vector2 Samurai::ObterPosicao() const
{
   return {
        posicao.x + largura / 2.0f,
        posicao.y + altura / 2.0f
    };
}

int Samurai::ObterVidas() const
{
    return vidas;
}

bool Samurai::EstaDerrotado() const
{
    return vidas <= 0;
}

void Samurai::ReceberDano()
{
    if (!EstaDerrotado())
        --vidas;
}

void Samurai::Reiniciar()
{
    posicao = {
        (GetScreenWidth() - largura) / 2.0f,
        (GetScreenHeight() - altura) / 2.0f
    };
    vidas = 3;
}

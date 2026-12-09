#include "Oni.hpp"

#include "Samurai.hpp"

#include <cmath>

Oni::Oni(Vector2 posicaoInicial, float velocidadeInicial, float tamanhoInicial)
    : posicao(posicaoInicial), tamanho(tamanhoInicial), velocidade(velocidadeInicial) {
}

void Oni::Atualizar(float deltaTime, Vector2 alvo) {
    const float direcaoX = alvo.x - posicao.x;
    const float direcaoY = alvo.y - posicao.y;
    const float distancia = std::sqrt(direcaoX * direcaoX + direcaoY * direcaoY);
    if (distancia <= 0.0f) return;

    posicao.x += direcaoX / distancia * velocidade * deltaTime;
    posicao.y += direcaoY / distancia * velocidade * deltaTime;
}

void Oni::Desenhar(Texture2D textura) const {
    if (textura.id == 0) return;

    DrawTexturePro(textura,
                   { 0.0f, 0.0f, static_cast<float>(textura.width), static_cast<float>(textura.height) },
                   { posicao.x - tamanho / 2.0f, posicao.y - tamanho / 2.0f, tamanho, tamanho },
                   { 0.0f, 0.0f },
                   0.0f,
                   WHITE);
}

Rectangle Oni::ObterLimites() const {
    return {
        posicao.x - tamanho * 0.34f,
        posicao.y - tamanho * 0.40f,
        tamanho * 0.68f,
        tamanho * 0.80f
    };
}

bool Oni::ColideCom(const Samurai& samurai) const {
    return CheckCollisionRecs(samurai.ObterLimites(), ObterLimites());
}

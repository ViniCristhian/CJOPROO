#include "Takoyaki.hpp"

#include "Samurai.hpp"

Takoyaki::Takoyaki(Vector2 posicaoInicial, float tamanhoInicial)
    : posicao(posicaoInicial), tamanho(tamanhoInicial) {
}

void Takoyaki::Desenhar(Texture2D textura) const {
    if (textura.id == 0) return;

    DrawTexturePro(textura,
                   { 0.0f, 0.0f, static_cast<float>(textura.width), static_cast<float>(textura.height) },
                   { posicao.x - tamanho / 2.0f, posicao.y - tamanho / 2.0f, tamanho, tamanho },
                   { 0.0f, 0.0f },
                   0.0f,
                   WHITE);
}

Rectangle Takoyaki::ObterLimites() const {
    return {
        posicao.x - tamanho / 2.0f,
        posicao.y - tamanho / 2.0f,
        tamanho,
        tamanho
    };
}

bool Takoyaki::ColideCom(const Samurai& samurai) const {
    return CheckCollisionRecs(samurai.ObterLimites(), ObterLimites());
}

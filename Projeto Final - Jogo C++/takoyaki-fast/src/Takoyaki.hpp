#pragma once

#include "raylib.h"

class Samurai;

class Takoyaki {
private:
    Vector2 posicao;
    float tamanho;

public:
    explicit Takoyaki(Vector2 posicao, float tamanho = 50.0f);
    void Desenhar(Texture2D textura) const;
    Rectangle ObterLimites() const;
    bool ColideCom(const Samurai& samurai) const;
};

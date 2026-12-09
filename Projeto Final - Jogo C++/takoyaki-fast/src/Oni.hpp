#pragma once

#include "raylib.h"

class Samurai;

class Oni {
private:
    Vector2 posicao;
    float tamanho;
    float velocidade;

public:
    Oni(Vector2 posicao, float velocidade, float tamanho = 66.0f);
    void Atualizar(float deltaTime, Vector2 alvo);
    void Desenhar(Texture2D textura) const;
    Rectangle ObterLimites() const;
    bool ColideCom(const Samurai& samurai) const;
};

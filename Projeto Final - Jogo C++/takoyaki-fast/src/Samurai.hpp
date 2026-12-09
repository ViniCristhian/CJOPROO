#pragma once

#include "raylib.h"

class Samurai {
private:
    Texture2D texture;
    Vector2 posicao;
    float velocidade;
    float largura;
    float altura;
    int vidas;

public:
    Samurai();
    ~Samurai();
    void Atualizar(float deltaTime);
    void Desenhar() const;
    Rectangle ObterLimites() const;
    Vector2 ObterPosicao() const;
    void verificaLimitisTela();
    int ObterVidas() const;
    bool EstaDerrotado() const;
    void ReceberDano();
    void Reiniciar();
};

#include "Scene.h"
#include "../core/Game.h"
#include <iostream>

LoseScene::LoseScene(Game* g) : Scene(g) {
}

LoseScene::~LoseScene() {
}

void LoseScene::init() {
    std::cout << "Inicializando LoseScene..." << std::endl;
}

void LoseScene::update(float deltaTime) {
}

void LoseScene::render() {
    // Dibujar la pantalla de derrota (Game Over)
}

void LoseScene::handleInput(unsigned char key, bool pressed) {
    if (pressed) {
        // Presionar Enter (ASCII 13) para reiniciar
        if (key == 13) {
            game->changeScene(new MenuScene(game));
        }
    }
}

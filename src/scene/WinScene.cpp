#include "Scene.h"
#include "../core/Game.h"
#include <iostream>

WinScene::WinScene(Game* g) : Scene(g) {
}

WinScene::~WinScene() {
}

void WinScene::init() {
    std::cout << "Inicializando WinScene..." << std::endl;
}

void WinScene::update(float deltaTime) {
}

void WinScene::render() {
    // Dibujar la pantalla de victoria
}

void WinScene::handleInput(unsigned char key, bool pressed) {
    if (pressed) {
        // Presionar Enter (ASCII 13) para volver al menú de inicio
        if (key == 13) {
            game->changeScene(new MenuScene(game));
        }
    }
}

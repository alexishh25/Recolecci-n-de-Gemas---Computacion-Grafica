#include "Scene.h"
#include "../core/Game.h"
#include <iostream>

MenuScene::MenuScene(Game* g) : Scene(g) {
}

MenuScene::~MenuScene() {
}

void MenuScene::init() {
    std::cout << "Inicializando MenuScene..." << std::endl;
}

void MenuScene::update(float deltaTime) {
    // Actualizar lógica del menú si es necesario
}

void MenuScene::render() {
    // Dibujar el menú de inicio
}

void MenuScene::handleInput(unsigned char key, bool pressed) {
    if (pressed) {
        // Al presionar Enter (código ASCII 13), pasar a la escena de juego
        if (key == 13) {
            game->changeScene(new PlayScene(game));
        }
    }
}

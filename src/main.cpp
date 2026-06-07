#include "core/Game.h"
#include "scene/Scene.h"

int main(int argc, char** argv) {
    Game game;
    game.init(argc, argv);
	int valor=0;
    
    // Iniciar con la escena de menú
    game.changeScene(new MenuScene(&game));
    
    // Iniciar bucle principal de GLUT
    game.run();
    
    return 0;
}

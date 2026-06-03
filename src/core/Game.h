#ifndef GAME_H
#define GAME_H

class Scene;

class Game {
private:
    int windowWidth;
    int windowHeight;
    Scene* currentScene;
    bool isRunning;

    // Instancia única (Singleton) para que los callbacks estáticos de GLUT puedan interactuar con la clase Game
    static Game* instance;

public:
    Game();
    ~Game();

    static Game* getInstance();

    void init(int argc, char** argv);
    void run();
    void changeScene(Scene* newScene);

    int getWindowWidth() const;
    int getWindowHeight() const;
    void setWindowSize(int w, int h);
    void exitGame();

    // Callbacks estáticos para GLUT
    static void displayCallback();
    static void reshapeCallback(int w, int h);
    static void keyboardCallback(unsigned char key, int x, int y);
    static void keyboardUpCallback(unsigned char key, int x, int y);
    static void specialCallback(int key, int x, int y);
    static void specialUpCallback(int key, int x, int y);
    static void idleCallback();
};

#endif // GAME_H

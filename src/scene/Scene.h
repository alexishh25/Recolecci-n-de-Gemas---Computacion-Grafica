#ifndef SCENE_H
#define SCENE_H

class Game;

class Scene {
protected:
    Game* game;

public:
    Scene(Game* g);
    virtual ~Scene();

    virtual void init() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;

    virtual void handleInput(unsigned char key, bool pressed) {}
    virtual void handleSpecialInput(int key, bool pressed) {}
};

// Escena de Menú de Inicio
class MenuScene : public Scene {
public:
    MenuScene(Game* g);
    ~MenuScene() override;

    void init() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput(unsigned char key, bool pressed) override;
};

// Escena de Juego Principal
class PlayScene : public Scene {
public:
    PlayScene(Game* g);
    ~PlayScene() override;

    void init() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput(unsigned char key, bool pressed) override;
    void handleSpecialInput(int key, bool pressed) override;
};

// Escena de Victoria
class WinScene : public Scene {
public:
    WinScene(Game* g);
    ~WinScene() override;

    void init() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput(unsigned char key, bool pressed) override;
};

// Escena de Derrota
class LoseScene : public Scene {
public:
    LoseScene(Game* g);
    ~LoseScene() override;

    void init() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput(unsigned char key, bool pressed) override;
};

#endif // SCENE_H

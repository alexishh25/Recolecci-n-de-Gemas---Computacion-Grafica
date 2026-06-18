#include "Game.h"
#include "../scene/Scene.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>

Game* Game::instance = nullptr;

Game::Game() : windowWidth(1024), windowHeight(768), currentScene(nullptr), isRunning(false) {
    instance = this;
}

Game::~Game() {
    if (currentScene) {
        delete currentScene;
    }
}

Game* Game::getInstance() {
    return instance;
}

void Game::init(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Gem Collector 3D");

    // Registro de callbacks en GLUT
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutKeyboardUpFunc(keyboardUpCallback);
    glutSpecialFunc(specialCallback);
    glutSpecialUpFunc(specialUpCallback);
    glutIdleFunc(idleCallback);

    // Inicializaciones de OpenGL básicas (ej. habilitar Z-buffer)
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void Game::run() {
    isRunning = true;
    glutMainLoop();
}

void Game::changeScene(Scene* newScene) {
    if (currentScene) {
        delete currentScene;
    }
    currentScene = newScene;
    if (currentScene) {
        currentScene->init();
    }
}

int Game::getWindowWidth() const {
    return windowWidth;
}

int Game::getWindowHeight() const {
    return windowHeight;
}

void Game::setWindowSize(int w, int h) {
    windowWidth = w;
    windowHeight = h;
}

void Game::exitGame() {
    isRunning = false;
    exit(0);
}

// Implementación de callbacks de GLUT que delegan en la escena actual

void Game::displayCallback() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (instance && instance->currentScene) {
        instance->currentScene->render();
    }

    glutSwapBuffers();
}

void Game::reshapeCallback(int w, int h) {
    if (instance) {
        instance->setWindowSize(w, h);
    }
    
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void Game::keyboardCallback(unsigned char key, int x, int y) {
    if (instance && instance->currentScene) {
        instance->currentScene->handleInput(key, true);
    }
}

void Game::keyboardUpCallback(unsigned char key, int x, int y) {
    if (instance && instance->currentScene) {
        instance->currentScene->handleInput(key, false);
    }
}

void Game::specialCallback(int key, int x, int y) {
    if (instance && instance->currentScene) {
        instance->currentScene->handleSpecialInput(key, true);
    }
}

void Game::specialUpCallback(int key, int x, int y) {
    if (instance && instance->currentScene) {
        instance->currentScene->handleSpecialInput(key, false);
    }
}

void Game::idleCallback() {
    if (instance) {
        static int lastTime = 0;
        int currentTime = glutGet(GLUT_ELAPSED_TIME);
        
        // Inicializar lastTime en la primera ejecución
        if (lastTime == 0) {
            lastTime = currentTime;
        }

        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        // Limitar deltaTime para prevenir saltos gigantes (física inestable)
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        if (deltaTime < 0.0f) deltaTime = 0.0f;

        if (instance->currentScene) {
            instance->currentScene->update(deltaTime);
        }
        
        glutPostRedisplay();
    }
}

#include "Scene.h"
#include "../core/Game.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>

WinScene::WinScene(Game* g) : Scene(g) {
}

WinScene::~WinScene() {
}

void WinScene::init() {
    std::cout << "Inicializando WinScene..." << std::endl;
    // Fondo verde victoria oscuro
    glClearColor(0.05f, 0.3f, 0.05f, 1.0f);
}

void WinScene::update(float deltaTime) {
}

void WinScene::render() {
    int w = game->getWindowWidth();
    int h = game->getWindowHeight();

    // Cambiar a proyección ortogonal 2D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    // Texto de Victoria
    std::string text1 = "¡ VICTORIA !";
    float t1X = (w - (text1.length() * 11.5f)) / 2.0f;
    float t1Y = h * 0.6f;

    // Sombra del texto
    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(t1X + 3.0f, t1Y - 3.0f);
    for (char c : text1) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
    // Texto dorado
    glColor3f(1.0f, 0.85f, 0.0f);
    glRasterPos2f(t1X, t1Y);
    for (char c : text1) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }

    // Texto de descripción
    std::string text2 = "Has recolectado todas las gemas con exito.";
    float t2X = (w - (text2.length() * 8.5f)) / 2.0f;
    float t2Y = h * 0.45f;

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(t2X, t2Y);
    for (char c : text2) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // Instrucción para regresar
    std::string text3 = "Presiona [ ENTER ] para volver al Menu Principal";
    float t3X = (w - (text3.length() * 6.5f)) / 2.0f;
    float t3Y = h * 0.25f;

    glColor3f(0.8f, 0.9f, 0.8f);
    glRasterPos2f(t3X, t3Y);
    for (char c : text3) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void WinScene::handleInput(unsigned char key, bool pressed) {
    if (pressed) {
        if (key == 13) { // Tecla ENTER
            game->changeScene(new MenuScene(game));
        }
    }
}

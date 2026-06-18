#include "Scene.h"
#include "../core/Game.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>
#include <cmath>

MenuScene::MenuScene(Game* g) : Scene(g), rotationAngle(0.0f), pulseTime(0.0f) {
}

MenuScene::~MenuScene() {
}

void MenuScene::init() {
    rotationAngle = 0.0f;
    pulseTime = 0.0f;
    
    // Fondo azul muy oscuro espacial
    glClearColor(0.03f, 0.03f, 0.1f, 1.0f);
}

void MenuScene::update(float deltaTime) {
    rotationAngle += 50.0f * deltaTime; // Rotación constante de la gema de fondo
    if (rotationAngle > 360.0f) rotationAngle -= 360.0f;
    
    pulseTime += deltaTime; // Para parpadeo de texto
}

void MenuScene::render() {
    int w = game->getWindowWidth();
    int h = game->getWindowHeight();

    // 1. CONFIGURAR ESCENA 3D DE FONDO (Gema giratoria)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Cámara de fondo fija
    gluLookAt(0.0f, 0.0f, 6.0f,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
              
    // Asegurarse de que no haya luces para que se dibuje con color sólido retro
    glDisable(GL_LIGHTING);

    // Dibujar gema giratoria 3D
    glPushMatrix();
    glRotatef(rotationAngle, 0.3f, 1.0f, 0.4f);
    glScalef(1.3f, 1.9f, 1.3f);
    
    // Color cian brillante
    glColor3f(0.0f, 0.9f, 0.9f);
    glutWireOctahedron();
    glPopMatrix();
    
    // 2. RENDERIZADO DE TEXTO 2D (PROYECCIÓN ORTOGONAL)
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    
    // Título Principal: "GEM COLLECTOR 3D"
    std::string title = "GEM COLLECTOR 3D";
    float titleX = (w - (title.length() * 11)) / 2.0f;
    float titleY = h * 0.72f;
    
    // Sombra del título
    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(titleX + 3.0f, titleY - 3.0f);
    for (char c : title) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
    
    // Título color Cian brillante
    glColor3f(0.0f, 1.0f, 1.0f);
    glRasterPos2f(titleX, titleY);
    for (char c : title) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
    
    // Subtítulo / Indicación de inicio (Pulsante)
    std::string prompt = "Presiona [ ENTER ] para Iniciar Juego";
    float promptX = (w - (prompt.length() * 8.5f)) / 2.0f;
    float promptY = h * 0.32f;
    
    float pulse = (sin(pulseTime * 4.0f) + 1.0f) * 0.5f; // Oscilación 0.0 a 1.0
    // Pulsar de azul claro a blanco brillante
    glColor3f(pulse * 0.8f + 0.2f, pulse * 0.8f + 0.2f, 1.0f);
    
    glRasterPos2f(promptX, promptY);
    for (char c : prompt) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    // Controles en el menú
    std::string controls = "Controles: WASD o Flechas de direccion para mover el coche";
    float ctrlX = (w - (controls.length() * 6.5f)) / 2.0f;
    float ctrlY = h * 0.22f;
    glColor3f(0.8f, 0.8f, 0.8f);
    glRasterPos2f(ctrlX, ctrlY);
    for (char c : controls) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
    
    // Créditos académicos
    std::string credits = "Demo Grafica - Alexis / Erick / Roy / Joseph";
    float credX = (w - (credits.length() * 6.5f)) / 2.0f;
    float credY = h * 0.08f;
    glColor3f(0.5f, 0.5f, 0.5f);
    glRasterPos2f(credX, credY);
    for (char c : credits) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
    
    glEnable(GL_DEPTH_TEST);
    
    // Restaurar matrices
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void MenuScene::handleInput(unsigned char key, bool pressed) {
    if (pressed) {
        if (key == 13) { // Tecla ENTER
            game->changeScene(new PlayScene(game));
        }
    }
}

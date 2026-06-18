#include "Scene.h"
#include "../core/Game.h"
#include "../entities/Player.h"
#include "../entities/Gem.h"
#include "../entities/Tree.h"
#include "../entities/Rock.h"
#include "../graphics/Camera.h"
#include "../graphics/Lighting.h"
#include "../ui/HUD.h"
#include "../collision/Collision.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

PlayScene::PlayScene(Game* g) 
    : Scene(g), player(nullptr), camera(nullptr), hud(nullptr), lighting(nullptr),
      score(0), totalGems(5), timeLeft(45.0f) {
    for (int i = 0; i < 256; i++) {
        keys[i] = false;
        specialKeys[i] = false;
    }
}

PlayScene::~PlayScene() {
    delete player;
    delete camera;
    delete hud;
    delete lighting;
    for (Gem* gem : gems) {
        delete gem;
    }
    for (GameObject* obs : obstacles) {
        delete obs;
    }
}

void PlayScene::init() {
    std::cout << "Inicializando PlayScene..." << std::endl;
    
    // Color de fondo azul cielo despejado
    glClearColor(0.45f, 0.65f, 0.9f, 1.0f);
    
    // Crear componentes
    player = new Player(0.0f, 0.5f, 0.0f);
    camera = new Camera();
    hud = new HUD();
    lighting = new Lighting();
    
    lighting->init();
    
    // Inicializar semillas para posiciones aleatorias
    srand((unsigned int)time(nullptr));
    
    // Esparcir 5 gemas recolectables de forma aleatoria
    for (int i = 0; i < totalGems; i++) {
        float x = (rand() % 50) - 25.0f;
        float z = (rand() % 50) - 25.0f;
        // Evitar que aparezcan justo encima del jugador
        if (std::abs(x) < 4.0f && std::abs(z) < 4.0f) {
            x += 6.0f;
            z += 6.0f;
        }
        gems.push_back(new Gem(x, 0.5f, z));
    }
    
    // Crear 15 árboles decorativos en posiciones aleatorias del mapa
    for (int i = 0; i < 15; i++) {
        float x = (rand() % 60) - 30.0f;
        float z = (rand() % 60) - 30.0f;
        // No colocar cerca del origen del jugador
        if (std::abs(x) < 4.0f && std::abs(z) < 4.0f) continue;
        obstacles.push_back(new Tree(x, 0.0f, z));
    }
    
    // Crear 10 rocas decorativas
    for (int i = 0; i < 10; i++) {
        float x = (rand() % 60) - 30.0f;
        float z = (rand() % 60) - 30.0f;
        if (std::abs(x) < 4.0f && std::abs(z) < 4.0f) continue;
        obstacles.push_back(new Rock(x, 0.25f, z));
    }
    
    score = 0;
    timeLeft = 45.0f;
}

void PlayScene::update(float deltaTime) {
    // 1. MANEJAR ENTRADA CONTINUA DEL TECLADO
    float moveAmount = 0.0f;
    float rotateAmount = 0.0f;

    // Controles normales (WASD)
    if (keys['w']) moveAmount += 1.0f;
    if (keys['s']) moveAmount -= 1.0f;
    if (keys['a']) rotateAmount += 1.0f;
    if (keys['d']) rotateAmount -= 1.0f;

    // Controles especiales (Flechas)
    if (specialKeys[101]) moveAmount += 1.0f; // GLUT_KEY_UP
    if (specialKeys[103]) moveAmount -= 1.0f; // GLUT_KEY_DOWN
    if (specialKeys[100]) rotateAmount += 1.0f; // GLUT_KEY_LEFT
    if (specialKeys[102]) rotateAmount -= 1.0f; // GLUT_KEY_RIGHT

    // Aplicar rotación
    if (rotateAmount != 0.0f) {
        player->rotateYaw(rotateAmount * 130.0f * deltaTime); // 130 grados/seg
    }

    // Aplicar movimiento y verificar colisión con obstáculos
    if (moveAmount != 0.0f) {
        float prevX = player->getX();
        float prevZ = player->getZ();
        
        player->moveForward(moveAmount * deltaTime);
        
        // Comprobar colisión contra cada obstáculo (árboles y rocas)
        for (GameObject* obs : obstacles) {
            // Verificación con radio disminuido para colisión suave en los bordes de la copa/esfera
            float pRadius = player->getRadius() * 0.7f;
            float oRadius = obs->getRadius() * 0.7f;
            if (Collision::checkSphere(player->getX(), player->getY(), player->getZ(), pRadius,
                                       obs->getX(), obs->getY(), obs->getZ(), oRadius)) {
                // Colisión detectada: revertir el movimiento
                player->setPosition(prevX, player->getY(), prevZ);
                break;
            }
        }
    }

    // Limitar al jugador dentro de las fronteras físicas (-35.0 a +35.0)
    float px = player->getX();
    float pz = player->getZ();
    if (px < -35.0f) px = -35.0f;
    if (px > 35.0f) px = 35.0f;
    if (pz < -35.0f) pz = -35.0f;
    if (pz > 35.0f) pz = 35.0f;
    player->setPosition(px, player->getY(), pz);

    // 2. ACTUALIZAR CÁMARA (Sigue al jugador)
    camera->update(player->getX(), player->getY(), player->getZ(), player->getRotY());

    // 3. ACTUALIZAR GEMAS Y DETECTAR RECOLECCIÓN
    for (Gem* gem : gems) {
        if (gem->isActive()) {
            gem->update(deltaTime);
            
            // Colisión jugador y gema
            if (Collision::checkSphere(player->getX(), player->getY(), player->getZ(), player->getRadius() * 0.8f,
                                       gem->getX(), gem->getY(), gem->getZ(), gem->getRadius() * 0.8f)) {
                gem->setActive(false);
                score++;
                std::cout << "Gema recolectada! Puntuacion: " << score << "/" << totalGems << std::endl;
            }
        }
    }

    // 4. ACTUALIZAR TIEMPO Y VERIFICAR DERROTA
    timeLeft -= deltaTime;
    if (timeLeft <= 0.0f) {
        timeLeft = 0.0f;
        game->changeScene(new LoseScene(game));
        return;
    }

    // 5. VERIFICAR VICTORIA
    if (score >= totalGems) {
        game->changeScene(new WinScene(game));
        return;
    }
}

void PlayScene::render() {
    int w = game->getWindowWidth();
    int h = game->getWindowHeight();

    // 1. CONFIGURAR VISTA 3D
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    camera->apply();
    lighting->apply();

    // 2. DIBUJAR ESCENARIO BASE (Terreno)
    glDisable(GL_LIGHTING); // Desactivar luz para colores planos del terreno
    
    // Dibujar suelo verde
    glColor3f(0.25f, 0.5f, 0.25f);
    glBegin(GL_QUADS);
    glVertex3f(-40.0f, 0.0f, -40.0f);
    glVertex3f(-40.0f, 0.0f, 40.0f);
    glVertex3f(40.0f, 0.0f, 40.0f);
    glVertex3f(40.0f, 0.0f, -40.0f);
    glEnd();

    // Dibujar líneas de cuadrícula para referencias de profundidad
    glColor3f(0.2f, 0.4f, 0.2f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (float i = -40.0f; i <= 40.0f; i += 2.0f) {
        glVertex3f(i, 0.01f, -40.0f);
        glVertex3f(i, 0.01f, 40.0f);
        glVertex3f(-40.0f, 0.01f, i);
        glVertex3f(40.0f, 0.01f, i);
    }
    glEnd();

    // Dibujar vallas/límites del mapa en rojo translúcido/fino
    glColor3f(0.8f, 0.2f, 0.2f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-35.0f, 0.02f, -35.0f);
    glVertex3f(-35.0f, 0.02f, 35.0f);
    glVertex3f(35.0f, 0.02f, 35.0f);
    glVertex3f(35.0f, 0.02f, -35.0f);
    glEnd();

    glEnable(GL_LIGHTING); // Habilitar luz para elementos tridimensionales

    // 3. DIBUJAR OBJETOS 3D
    // Obstáculos (Árboles y Rocas)
    for (GameObject* obs : obstacles) {
        obs->render();
    }

    // Gemas activas
    for (Gem* gem : gems) {
        if (gem->isActive()) {
            gem->render();
        }
    }

    // Jugador (Cubo rojo con visor y faros)
    player->render();

    // 4. DIBUJAR HUD EN 2D (Superpuesto)
    hud->resize(w, h);
    hud->draw(score, totalGems, timeLeft);
}

void PlayScene::handleInput(unsigned char key, bool pressed) {
    unsigned char lowerKey = tolower(key);
    if (lowerKey < 256) {
        keys[lowerKey] = pressed;
    }
    
    // Salir al menú al presionar la tecla Escape
    if (pressed && key == 27) {
        game->changeScene(new MenuScene(game));
    }
}

void PlayScene::handleSpecialInput(int key, bool pressed) {
    if (key >= 0 && key < 256) {
        specialKeys[key] = pressed;
    }
}

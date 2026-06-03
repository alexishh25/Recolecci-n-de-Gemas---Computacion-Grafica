#include "Player.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Player::Player(float x, float y, float z) : GameObject(x, y, z), speed(5.0f) {
}

Player::~Player() {
}

void Player::update(float deltaTime) {
    // Aquí se actualizaría la lógica interna del jugador
}

void Player::render() {
    // Esqueleto para dibujar al jugador utilizando primitivas de OpenGL/GLUT
    glPushMatrix();
    glTranslatef(posX, posY, posZ);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    
    // Cuerpo de ejemplo (un cubo rojo)
    glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidCube(1.0);
    
    glPopMatrix();
}

void Player::moveForward(float amount) {
    // Esqueleto para mover en base a la dirección actual (rotY)
    float rad = rotY * 3.14159f / 180.0f;
    posX += sin(rad) * amount * speed;
    posZ += cos(rad) * amount * speed;
    updateBoundingBox();
}

void Player::rotateYaw(float angle) {
    rotY += angle;
}

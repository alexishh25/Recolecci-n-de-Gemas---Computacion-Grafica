#include "Player.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Player::Player(float x, float y, float z) : GameObject(x, y, z), speed(6.0f) {
    scaleX = 1.0f;
    scaleY = 1.0f;
    scaleZ = 1.0f;
    updateBoundingBox();
}

Player::~Player() {
}

void Player::update(float deltaTime) {
    // La actualización se controla desde la escena PlayScene según el teclado
}

void Player::render() {
    glPushMatrix();
    glTranslatef(posX, posY, posZ);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    
    // Cuerpo principal (cubo rojo oscuro/vibrante)
    glColor3f(0.85f, 0.15f, 0.15f);
    glutSolidCube(1.0f);
    
    // Detalle de la cabina o visor del jugador (cubo azul claro al frente en +Z)
    glColor3f(0.2f, 0.6f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.2f, 0.4f);
    glScalef(0.8f, 0.4f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Faro izquierdo (amarillo)
    glColor3f(1.0f, 1.0f, 0.0f);
    glPushMatrix();
    glTranslatef(-0.3f, -0.2f, 0.5f);
    glutSolidSphere(0.1f, 8, 8);
    glPopMatrix();

    // Faro derecho (amarillo)
    glPushMatrix();
    glTranslatef(0.3f, -0.2f, 0.5f);
    glutSolidSphere(0.1f, 8, 8);
    glPopMatrix();
    
    glPopMatrix();
}

void Player::moveForward(float amount) {
    // Moverse en la dirección indicada por rotY
    float rad = rotY * 3.14159265f / 180.0f;
    posX += sin(rad) * amount * speed;
    posZ += cos(rad) * amount * speed;
    updateBoundingBox();
}

void Player::rotateYaw(float angle) {
    rotY += angle;
    // Normalizar ángulo
    if (rotY > 360.0f) rotY -= 360.0f;
    if (rotY < 0.0f) rotY += 360.0f;
}

#include "Gem.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Gem::Gem(float x, float y, float z) 
    : GameObject(x, y, z), hoverSpeed(3.0f), rotateSpeed(90.0f), hoverTime(0.0f) {
}

Gem::~Gem() {
}

void Gem::update(float deltaTime) {
    if (!active) return;

    // Levitar usando función Seno
    hoverTime += deltaTime * hoverSpeed;
    posY = 0.5f + sin(hoverTime) * 0.2f;

    // Rotar continuamente
    rotY += rotateSpeed * deltaTime;
    if (rotY > 360.0f) rotY -= 360.0f;

    updateBoundingBox();
}

void Gem::render() {
    if (!active) return;

    // Dibujar la gema
    glPushMatrix();
    glTranslatef(posX, posY, posZ);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glScalef(0.5f, 0.7f, 0.5f);

    // Gema de color cian / diamante (octaedro)
    glColor3f(0.0f, 1.0f, 1.0f);
    glutSolidOctahedron();

    glPopMatrix();
}

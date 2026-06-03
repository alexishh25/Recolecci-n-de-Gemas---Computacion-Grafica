#include "Rock.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Rock::Rock(float x, float y, float z) : GameObject(x, y, z) {
    scaleX = 1.5f;
    scaleY = 1.0f;
    scaleZ = 1.5f;
    updateBoundingBox();
}

Rock::~Rock() {
}

void Rock::update(float deltaTime) {
}

void Rock::render() {
    glPushMatrix();
    glTranslatef(posX, posY, posZ);
    glScalef(scaleX, scaleY, scaleZ);

    // Dibujar Roca (esfera deformada gris)
    glColor3f(0.5f, 0.5f, 0.5f);
    glutSolidSphere(0.5, 8, 8);

    glPopMatrix();
}

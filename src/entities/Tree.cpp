#include "Tree.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Tree::Tree(float x, float y, float z) : GameObject(x, y, z) {
    scaleX = 1.0f;
    scaleY = 3.0f;
    scaleZ = 1.0f;
    updateBoundingBox();
}

Tree::~Tree() {
}

void Tree::update(float deltaTime) {
}

void Tree::render() {
    glPushMatrix();
    glTranslatef(posX, posY, posZ);

    // Dibujar Tronco
    glColor3f(0.5f, 0.35f, 0.05f); // Marrón
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.2f, 0.2f, 1.0f, 8, 1);
    gluDeleteQuadric(quad);
    glPopMatrix();

    // Dibujar Hojas (Copa del árbol)
    glColor3f(0.0f, 0.6f, 0.0f); // Verde
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(0.8f, 1.5f, 8, 4);
    glPopMatrix();

    glPopMatrix();
}

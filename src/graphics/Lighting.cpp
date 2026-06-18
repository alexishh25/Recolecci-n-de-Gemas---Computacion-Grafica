#include "Lighting.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Lighting::Lighting() {
}

Lighting::~Lighting() {
}

void Lighting::init() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    
    // Permitir que glColor3f siga funcionando con iluminación habilitada
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Configuración de los componentes de luz
    GLfloat ambientLight[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat diffuseLight[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat specularLight[] = { 0.5f, 0.5f, 0.5f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);
}

void Lighting::apply() {
    // Posicionamiento de la luz (tipo sol, arriba y al lado)
    GLfloat lightPosition[] = { 20.0f, 40.0f, 20.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
}

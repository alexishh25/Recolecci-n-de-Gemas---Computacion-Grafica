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
    // Configuración inicial de luces (GL_LIGHT0, ambiente, difusa, especular)
    // glEnable(GL_LIGHTING);
    // glEnable(GL_LIGHT0);
}

void Lighting::apply() {
    // Posicionamiento de la luz en la escena
}

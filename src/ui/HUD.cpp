#include "HUD.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

HUD::HUD() : screenWidth(1024), screenHeight(768) {
}

HUD::~HUD() {
}

void HUD::resize(int w, int h) {
    screenWidth = w;
    screenHeight = h;
}

void HUD::draw(int score, int totalGems, float timeLeft) {
    // Esqueleto para dibujar elementos HUD 2D (texto en pantalla con GLUT)
    // Se cambia temporalmente a proyección ortogonal 2D
}

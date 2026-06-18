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

#include <string>
#include <cstdio>

void HUD::draw(int score, int totalGems, float timeLeft) {
    // Guardar matrices y cambiar a proyección ortogonal 2D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, screenWidth, 0, screenHeight);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    // Deshabilitar iluminación y Z-buffer para pintar en 2D superpuesto
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    
    // 1. Dibujar panel semitransparente superior para legibilidad
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.45f); // Negro con 45% de opacidad
    glBegin(GL_QUADS);
    glVertex2f(0.0f, screenHeight - 60.0f);
    glVertex2f((float)screenWidth, screenHeight - 60.0f);
    glVertex2f((float)screenWidth, (float)screenHeight);
    glVertex2f(0.0f, (float)screenHeight);
    glEnd();
    glDisable(GL_BLEND);
    
    // 2. Dibujar texto de Gemas Recolectadas
    std::string scoreText = "Gemas: " + std::to_string(score) + " / " + std::to_string(totalGems);
    glColor3f(0.0f, 1.0f, 1.0f); // Cian
    glRasterPos2f(20.0f, screenHeight - 38.0f);
    for (char c : scoreText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    // 3. Dibujar texto de Tiempo Restante
    char timeBuffer[50];
    sprintf(timeBuffer, "Tiempo: %.1f s", timeLeft);
    std::string timeText(timeBuffer);
    
    // Si queda poco tiempo (menos de 10s), pintar en rojo parpadeante
    if (timeLeft < 10.0f) {
        // Parpadea a 4Hz
        if ((int)(timeLeft * 4.0f) % 2 == 0) {
            glColor3f(1.0f, 0.2f, 0.2f);
        } else {
            glColor3f(1.0f, 1.0f, 1.0f);
        }
    } else {
        glColor3f(1.0f, 1.0f, 0.0f); // Amarillo
    }
    
    glRasterPos2f((float)screenWidth - 180.0f, screenHeight - 38.0f);
    for (char c : timeText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    // 4. Mostrar controles rápidos en la parte inferior izquierda
    std::string escText = "Presiona [ ESC ] para volver al Menu";
    glColor3f(0.85f, 0.85f, 0.85f);
    glRasterPos2f(20.0f, 20.0f);
    for (char c : escText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
    
    // Restaurar estados de OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

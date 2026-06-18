#include "Camera.h"
#include <cmath>

#ifdef __APPLE__
#include <OpenGL/glu.h>
#else
#include <GL/glu.h>
#endif

Camera::Camera() : posX(0.0f), posY(5.0f), posZ(10.0f), 
                   targetX(0.0f), targetY(0.0f), targetZ(0.0f),
                   upX(0.0f), upY(1.0f), upZ(0.0f) {
}

Camera::~Camera() {
}

void Camera::update(float playerX, float playerY, float playerZ, float playerRotY) {
    // Convertir rotación del jugador a radianes
    float rad = playerRotY * 3.14159265f / 180.0f;

    // Calcular posición de la cámara (detrás del jugador y arriba)
    // El jugador mira hacia +Z cuando rotY = 0, por lo que la cámara estará en -Z.
    float distance = 8.0f;  // Distancia horizontal detrás del jugador
    float height = 3.5f;    // Altura sobre el jugador

    posX = playerX - sin(rad) * distance;
    posY = playerY + height;
    posZ = playerZ - cos(rad) * distance;

    // Apuntar la cámara un poco por encima del centro del jugador
    targetX = playerX;
    targetY = playerY + 0.8f;
    targetZ = playerZ;
}

void Camera::apply() {
    gluLookAt(posX, posY, posZ,
              targetX, targetY, targetZ,
              upX, upY, upZ);
}

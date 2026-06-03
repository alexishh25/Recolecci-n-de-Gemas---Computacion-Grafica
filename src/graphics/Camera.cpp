#include "Camera.h"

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
    // Aquí se calcularía la posición de la cámara (por ejemplo, siguiendo al jugador por detrás)
    // y se establecería el objetivo (target) hacia la posición del jugador.
}

void Camera::apply() {
    gluLookAt(posX, posY, posZ,
              targetX, targetY, targetZ,
              upX, upY, upZ);
}

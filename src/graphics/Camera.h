#ifndef CAMERA_H
#define CAMERA_H

class Camera {
private:
    float posX, posY, posZ;
    float targetX, targetY, targetZ;
    float upX, upY, upZ;

public:
    Camera();
    ~Camera();

    void update(float playerX, float playerY, float playerZ, float playerRotY);
    void apply();
};

#endif // CAMERA_H

#ifndef PLAYER_H
#define PLAYER_H

#include "GameObject.h"

class Player : public GameObject {
private:
    float speed;

public:
    Player(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~Player() override;

    void update(float deltaTime) override;
    void render() override;

    void moveForward(float amount);
    void rotateYaw(float angle);
};

#endif // PLAYER_H

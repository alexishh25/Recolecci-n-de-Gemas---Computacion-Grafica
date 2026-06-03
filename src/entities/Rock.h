#ifndef ROCK_H
#define ROCK_H

#include "GameObject.h"

class Rock : public GameObject {
public:
    Rock(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~Rock() override;

    void update(float deltaTime) override;
    void render() override;
};

#endif // ROCK_H

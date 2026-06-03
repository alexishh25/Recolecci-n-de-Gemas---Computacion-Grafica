#ifndef GEM_H
#define GEM_H

#include "GameObject.h"

class Gem : public GameObject {
private:
    float hoverSpeed;
    float rotateSpeed;
    float hoverTime;

public:
    Gem(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~Gem() override;

    void update(float deltaTime) override;
    void render() override;
};

#endif // GEM_H

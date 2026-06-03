#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "../collision/Collision.h"

class GameObject {
protected:
    float posX, posY, posZ;
    float rotX, rotY, rotZ;
    float scaleX, scaleY, scaleZ;
    float radius;
    bool active;
    BoundingBox bbox;

public:
    GameObject(float x = 0.0f, float y = 0.0f, float z = 0.0f)
        : posX(x), posY(y), posZ(z),
          rotX(0.0f), rotY(0.0f), rotZ(0.0f),
          scaleX(1.0f), scaleY(1.0f), scaleZ(1.0f),
          radius(1.0f), active(true) {
        updateBoundingBox();
    }

    virtual ~GameObject() {}

    virtual void update(float deltaTime) {}
    virtual void render() = 0;

    // Getters y Setters
    float getX() const { return posX; }
    float getY() const { return posY; }
    float getZ() const { return posZ; }
    
    void setPosition(float x, float y, float z) {
        posX = x; posY = y; posZ = z;
        updateBoundingBox();
    }

    float getRotY() const { return rotY; }
    void setRotY(float ry) { rotY = ry; }

    float getRadius() const { return radius; }
    bool isActive() const { return active; }
    void setActive(bool a) { active = a; }

    BoundingBox getBoundingBox() const { return bbox; }

    virtual void updateBoundingBox() {
        bbox.minX = posX - scaleX * 0.5f;
        bbox.maxX = posX + scaleX * 0.5f;
        bbox.minY = posY - scaleY * 0.5f;
        bbox.maxY = posY + scaleY * 0.5f;
        bbox.minZ = posZ - scaleZ * 0.5f;
        bbox.maxZ = posZ + scaleZ * 0.5f;
        radius = (scaleX + scaleY + scaleZ) / 6.0f; // Radio promedio
    }
};

#endif // GAMEOBJECT_H

#ifndef COLLISION_H
#define COLLISION_H

// Bounding Box para colisiones AABB
struct BoundingBox {
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;
};

class Collision {
public:
    // Verifica colisión entre dos cajas de colisión AABB
    static bool checkAABB(const BoundingBox& b1, const BoundingBox& b2);

    // Verifica colisión de tipo esfera entre dos posiciones con sus respectivos radios
    static bool checkSphere(float x1, float y1, float z1, float r1,
                            float x2, float y2, float z2, float r2);
};

#endif // COLLISION_H

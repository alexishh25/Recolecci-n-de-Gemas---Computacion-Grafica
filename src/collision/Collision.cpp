#include "Collision.h"
#include <cmath>

bool Collision::checkAABB(const BoundingBox& b1, const BoundingBox& b2) {
    return (b1.minX <= b2.maxX && b1.maxX >= b2.minX) &&
           (b1.minY <= b2.maxY && b1.maxY >= b2.minY) &&
           (b1.minZ <= b2.maxZ && b1.maxZ >= b2.minZ);
}

bool Collision::checkSphere(float x1, float y1, float z1, float r1,
                            float x2, float y2, float z2, float r2) {
    float dx = x1 - x2;
    float dy = y1 - y2;
    float dz = z1 - z2;
    float distanceSquared = dx * dx + dy * dy + dz * dz;
    float radiusSum = r1 + r2;
    return distanceSquared <= (radiusSum * radiusSum);
}

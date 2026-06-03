#ifndef TREE_H
#define TREE_H

#include "GameObject.h"

class Tree : public GameObject {
public:
    Tree(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~Tree() override;

    void update(float deltaTime) override;
    void render() override;
};

#endif // TREE_H

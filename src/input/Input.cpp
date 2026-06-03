#include "Input.h"

bool Input::keys[256] = { false };
bool Input::specialKeys[256] = { false };

void Input::setKey(unsigned char key, bool pressed) {
    keys[key] = pressed;
}

void Input::setSpecialKey(int key, bool pressed) {
    if (key >= 0 && key < 256) {
        specialKeys[key] = pressed;
    }
}

bool Input::isKeyPressed(unsigned char key) {
    return keys[key];
}

bool Input::isSpecialKeyPressed(int key) {
    if (key >= 0 && key < 256) {
        return specialKeys[key];
    }
    return false;
}

void Input::clear() {
    for (int i = 0; i < 256; ++i) {
        keys[i] = false;
        specialKeys[i] = false;
    }
}

#ifndef INPUT_H
#define INPUT_H

class Input {
private:
    static bool keys[256];
    static bool specialKeys[256];

public:
    static void setKey(unsigned char key, bool pressed);
    static void setSpecialKey(int key, bool pressed);

    static bool isKeyPressed(unsigned char key);
    static bool isSpecialKeyPressed(int key);

    static void clear();
};

#endif // INPUT_H

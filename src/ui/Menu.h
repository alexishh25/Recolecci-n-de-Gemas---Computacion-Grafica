#ifndef MENU_H
#define MENU_H

#include <string>

class Menu {
private:
    int screenWidth;
    int screenHeight;

public:
    Menu();
    ~Menu();

    void resize(int w, int h);
    void drawStartMenu();
    void drawWinMenu(int score);
    void drawLoseMenu(int score);
};

#endif // MENU_H

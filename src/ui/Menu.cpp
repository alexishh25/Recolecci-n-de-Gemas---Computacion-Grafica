#include "Menu.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Menu::Menu() : screenWidth(1024), screenHeight(768) {
}

Menu::~Menu() {
}

void Menu::resize(int w, int h) {
    screenWidth = w;
    screenHeight = h;
}

void Menu::drawStartMenu() {
    // Esqueleto para pantalla de inicio
}

void Menu::drawWinMenu(int score) {
    // Esqueleto para pantalla de victoria
}

void Menu::drawLoseMenu(int score) {
    // Esqueleto para pantalla de derrota
}

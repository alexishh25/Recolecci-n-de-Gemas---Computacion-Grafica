#include "TextureManager.h"
#include <iostream>

TextureManager::TextureManager() {
}

TextureManager::~TextureManager() {
}

GLuint TextureManager::loadBMP(const std::string& filename) {
    // Esqueleto del cargador de archivos BMP
    std::cout << "Cargando textura desde: " << filename << std::endl;
    return 0;
}

GLuint TextureManager::generateProcedural(int type) {
    // Esqueleto para generar texturas procedimentales (p. ej. césped o roca)
    return 0;
}

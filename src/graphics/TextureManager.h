#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <string>

class TextureManager {
public:
    TextureManager();
    ~TextureManager();

    // Carga una textura desde un archivo BMP
    static GLuint loadBMP(const std::string& filename);

    // Genera una textura procedimental en memoria
    static GLuint generateProcedural(int type);
};

#endif // TEXTUREMANAGER_H

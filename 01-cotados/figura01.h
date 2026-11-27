#pragma once
#include <GL/freeglut.h>

void dibujarFigura1() {
    // Cubo/cuadro de prueba temporal (reemplazar por vértices de Fig. 1)
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.6f, 0.9f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(2.0f, 0.0f, 0.0f);
        glVertex3f(2.0f, 2.0f, 0.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
    glEnd();
}

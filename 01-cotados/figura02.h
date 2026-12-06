#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 2 - Pieza escalonada con rampas, canal superior y lengueta
// ---------------------------------------------------------------------
// Sistema de coordenadas:
//   X = ancho       [0 .. 5.0]   (10 unidades x 0.5)
//   Y = altura      [0 .. 3.5]   (7 unidades x 0.5)
//   Z = profundidad [0 .. 4.0]   (8 unidades x 0.5)
//
// Escala visual: 1 unidad del dibujo = 0.5 unidades OpenGL.
// La lengueta posterior sobresale hacia Z positivo.
// =====================================================================

namespace figura02 {

inline void quad(float x1, float y1, float z1,
                 float x2, float y2, float z2,
                 float x3, float y3, float z3,
                 float x4, float y4, float z4) {
    glBegin(GL_QUADS);
        glVertex3f(x1,y1,z1); glVertex3f(x2,y2,z2);
        glVertex3f(x3,y3,z3); glVertex3f(x4,y4,z4);
    glEnd();
}

inline void tri(float x1, float y1, float z1,
                float x2, float y2, float z2,
                float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
        glVertex3f(x1,y1,z1); glVertex3f(x2,y2,z2); glVertex3f(x3,y3,z3);
    glEnd();
}

inline void cajaCaras(float x0, float y0, float z0,
                      float x1, float y1, float z1) {
    // Superficie horizontal superior.
    glColor3f(0.60f, 0.80f, 0.98f);
    quad(x0,y1,z0, x1,y1,z0, x1,y1,z1, x0,y1,z1);

    // Cara inferior.
    glColor3f(0.42f, 0.62f, 0.82f);
    quad(x0,y0,z0, x0,y0,z1, x1,y0,z1, x1,y0,z0);

    // Caras verticales.
    glColor3f(0.99f, 0.91f, 0.68f);
    quad(x0,y0,z0, x1,y0,z0, x1,y1,z0, x0,y1,z0);
    quad(x0,y0,z1, x0,y1,z1, x1,y1,z1, x1,y0,z1);

    glColor3f(0.90f, 0.80f, 0.56f);
    quad(x0,y0,z0, x0,y1,z0, x0,y1,z1, x0,y0,z1);
    quad(x1,y0,z0, x1,y0,z1, x1,y1,z1, x1,y1,z0);
}

inline void cajaAristas(float x0, float y0, float z0,
                        float x1, float y1, float z1) {
    glBegin(GL_LINES);
        glVertex3f(x0,y0,z0); glVertex3f(x1,y0,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y0,z1);
        glVertex3f(x1,y0,z1); glVertex3f(x0,y0,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y0,z0);

        glVertex3f(x0,y1,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y1,z0); glVertex3f(x1,y1,z1);
        glVertex3f(x1,y1,z1); glVertex3f(x0,y1,z1);
        glVertex3f(x0,y1,z1); glVertex3f(x0,y1,z0);

        glVertex3f(x0,y0,z0); glVertex3f(x0,y1,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y0,z1); glVertex3f(x1,y1,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y1,z1);
    glEnd();
}

// Prisma triangular con rampa que sube al avanzar en Z.
inline void rampaZCaras(float x0, float x1,
                        float z0, float z1,
                        float yBase, float yAlto) {
    // Superficie inclinada.
    glColor3f(0.80f, 0.66f, 0.91f);
    quad(x0,yBase,z0, x1,yBase,z0,
         x1,yAlto,z1, x0,yAlto,z1);

    // Base inferior.
    glColor3f(0.48f, 0.62f, 0.80f);
    quad(x0,yBase,z0, x0,yBase,z1,
         x1,yBase,z1, x1,yBase,z0);

    // Cara vertical posterior.
    glColor3f(0.98f, 0.88f, 0.64f);
    quad(x0,yBase,z1, x1,yBase,z1,
         x1,yAlto,z1, x0,yAlto,z1);

    // Costados triangulares.
    glColor3f(0.72f, 0.58f, 0.85f);

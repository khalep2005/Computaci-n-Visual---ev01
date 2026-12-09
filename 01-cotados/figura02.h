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
    tri(x0,yBase,z0, x0,yBase,z1, x0,yAlto,z1);
    tri(x1,yBase,z0, x1,yAlto,z1, x1,yBase,z1);
}

// Dibuja las 9 aristas del prisma triangular con rampa en Z.
inline void rampaZAristas(float x0, float x1,
                          float z0, float z1,
                          float yBase, float yAlto) {
    glBegin(GL_LINES);
        // Triangulo lateral en x0 (3 aristas).
        glVertex3f(x0,yBase,z0); glVertex3f(x0,yBase,z1);
        glVertex3f(x0,yBase,z1); glVertex3f(x0,yAlto,z1);
        glVertex3f(x0,yAlto,z1); glVertex3f(x0,yBase,z0);

        // Triangulo lateral en x1 (3 aristas).
        glVertex3f(x1,yBase,z0); glVertex3f(x1,yBase,z1);
        glVertex3f(x1,yBase,z1); glVertex3f(x1,yAlto,z1);
        glVertex3f(x1,yAlto,z1); glVertex3f(x1,yBase,z0);

        // Aristas transversales entre x0 y x1 (3 aristas).
        glVertex3f(x0,yBase,z0); glVertex3f(x1,yBase,z0);
        glVertex3f(x0,yBase,z1); glVertex3f(x1,yBase,z1);
        glVertex3f(x0,yAlto,z1); glVertex3f(x1,yAlto,z1);
    glEnd();
}

} // namespace figura02

inline void dibujarFigura2() {
    // Dimensiones escaladas (x 0.5): X=[0..5.0], Y=[0..3.5], Z=[0..4.0]
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // 1. Base inferior con arco/ranura inferior (X=[0.75..4.25], Y=[0..1.0])
    figura02::cajaCaras(0.0f,  0.0f, 0.0f, 0.75f, 1.0f, 3.0f);
    figura02::cajaCaras(4.25f, 0.0f, 0.0f, 5.0f,  1.0f, 3.0f);
    figura02::cajaCaras(0.0f,  1.0f, 0.0f, 5.0f,  1.5f, 3.0f);

    // 2. Lengueta posterior sobresaliente hacia Z positivo (Z=[3.0..4.0])
    figura02::cajaCaras(1.75f, 0.0f, 3.0f, 3.25f, 1.5f, 4.0f);

    // 3. Nivel medio con rampa frontal en +Z (Y=[1.5..2.5])
    figura02::rampaZCaras(0.0f, 4.0f, 0.0f, 1.0f, 1.5f, 2.5f);
    figura02::cajaCaras(0.0f, 1.5f, 1.0f, 4.0f, 2.5f, 3.0f);

    // 4. Nivel superior con rampas laterales y canal central (Y=[2.5..3.5])
    figura02::rampaZCaras(0.0f,  0.75f, 1.0f, 2.0f, 2.5f, 3.5f);
    figura02::rampaZCaras(2.75f, 3.5f,  1.0f, 2.0f, 2.5f, 3.5f);
    figura02::cajaCaras(0.0f,  2.5f, 2.0f, 0.75f, 3.5f, 3.0f);
    figura02::cajaCaras(2.75f, 2.5f, 2.0f, 3.5f,  3.5f, 3.0f);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // 5. Aristas negras
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.5f);
    figura02::cajaAristas(0.0f,  0.0f, 0.0f, 0.75f, 1.0f, 3.0f);
    figura02::cajaAristas(4.25f, 0.0f, 0.0f, 5.0f,  1.0f, 3.0f);
    figura02::cajaAristas(0.0f,  1.0f, 0.0f, 5.0f,  1.5f, 3.0f);
    figura02::cajaAristas(1.75f, 0.0f, 3.0f, 3.25f, 1.5f, 4.0f);
    figura02::rampaZAristas(0.0f, 4.0f, 0.0f, 1.0f, 1.5f, 2.5f);
    figura02::cajaAristas(0.0f, 1.5f, 1.0f, 4.0f, 2.5f, 3.0f);
    figura02::rampaZAristas(0.0f,  0.75f, 1.0f, 2.0f, 2.5f, 3.5f);
    figura02::rampaZAristas(2.75f, 3.5f,  1.0f, 2.0f, 2.5f, 3.5f);
    figura02::cajaAristas(0.0f,  2.5f, 2.0f, 0.75f, 3.5f, 3.0f);
    figura02::cajaAristas(2.75f, 2.5f, 2.0f, 3.5f,  3.5f, 3.0f);
    glLineWidth(1.0f);
}

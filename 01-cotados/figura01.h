#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 1 - Bloque en "C" con plano inclinado y ranura interior
// ---------------------------------------------------------------------
// Sistema de coordenadas utilizado por el equipo:
//   X = ancho       [0 .. 3.5]  (35 mm / 10)
//   Y = altura      [0 .. 5.0]  (50 mm / 10)
//   Z = profundidad [0 .. 5.0]  (50 mm / 10)
//
// Escala: 1 unidad OpenGL = 10 mm.
// La rampa sube 25 mm y, tomando 60 grados respecto a la vertical,
// avanza 43.30 mm en Z. Por eso su proyeccion horizontal es 4.33.
// =====================================================================

namespace figura01 {

// Dibuja un cuadrilatero.
inline void quad(float x1, float y1, float z1,
                 float x2, float y2, float z2,
                 float x3, float y3, float z3,
                 float x4, float y4, float z4) {
    glBegin(GL_QUADS);
        glVertex3f(x1, y1, z1);
        glVertex3f(x2, y2, z2);
        glVertex3f(x3, y3, z3);
        glVertex3f(x4, y4, z4);
    glEnd();
}

// Dibuja una cara triangular.
inline void tri(float x1, float y1, float z1,
                float x2, float y2, float z2,
                float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
        glVertex3f(x1, y1, z1);
        glVertex3f(x2, y2, z2);
        glVertex3f(x3, y3, z3);
    glEnd();
}

// Dibuja las seis caras de un prisma rectangular.
inline void cajaCaras(float x0, float y0, float z0,
                      float x1, float y1, float z1) {
    // Cara superior: horizontal (azul claro).
    glColor3f(0.60f, 0.80f, 0.98f);
    quad(x0,y1,z0, x1,y1,z0, x1,y1,z1, x0,y1,z1);

    // Cara inferior.
    glColor3f(0.43f, 0.62f, 0.82f);
    quad(x0,y0,z0, x0,y0,z1, x1,y0,z1, x1,y0,z0);

    // Cara frontal y posterior: verticales (amarillo suave).
    glColor3f(0.99f, 0.92f, 0.70f);
    quad(x0,y0,z0, x1,y0,z0, x1,y1,z0, x0,y1,z0);
    quad(x0,y0,z1, x0,y1,z1, x1,y1,z1, x1,y0,z1);

    // Laterales.
    glColor3f(0.91f, 0.82f, 0.59f);
    quad(x0,y0,z0, x0,y1,z0, x0,y1,z1, x0,y0,z1);
    quad(x1,y0,z0, x1,y0,z1, x1,y1,z1, x1,y1,z0);
}

// Dibuja las doce aristas de un prisma rectangular.
inline void cajaAristas(float x0, float y0, float z0,
                        float x1, float y1, float z1) {
    glBegin(GL_LINES);
        // Contorno inferior.
        glVertex3f(x0,y0,z0); glVertex3f(x1,y0,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y0,z1);
        glVertex3f(x1,y0,z1); glVertex3f(x0,y0,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y0,z0);

        // Contorno superior.
        glVertex3f(x0,y1,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y1,z0); glVertex3f(x1,y1,z1);
        glVertex3f(x1,y1,z1); glVertex3f(x0,y1,z1);
        glVertex3f(x0,y1,z1); glVertex3f(x0,y1,z0);

        // Aristas verticales.
        glVertex3f(x0,y0,z0); glVertex3f(x0,y1,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y0,z1); glVertex3f(x1,y1,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y1,z1);
    glEnd();
}

// Tapa inclinada: prisma triangular con espesor creciente.
// La cara superior va de (z=0,y=2.5) a (z=4.33,y=5.0).
// En el extremo posterior queda un espesor vertical de 1.2.
inline void tapaInclinadaCaras(float x0, float x1,
                               float z0, float z1,
                               float yInicio, float ySuperior,
                               float yInferior) {
    const float A0x=x0, A1x=x1;

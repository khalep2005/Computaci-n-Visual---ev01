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

    // Cara inclinada superior (morado claro).
    glColor3f(0.82f, 0.68f, 0.93f);
    quad(A0x, yInicio, z0, A1x, yInicio, z0, A1x, ySuperior, z1, A0x, ySuperior, z1);

    // Cara inclinada inferior (morado medio).
    glColor3f(0.72f, 0.58f, 0.85f);
    quad(A0x, yInicio, z0, A0x, yInferior, z1, A1x, yInferior, z1, A1x, yInicio, z0);

    // Cara vertical posterior en z1 (amarillo suave).
    glColor3f(0.99f, 0.92f, 0.70f);
    quad(A0x, yInferior, z1, A0x, ySuperior, z1, A1x, ySuperior, z1, A1x, yInferior, z1);

    // Tapas triangulares laterales en x0 y x1 (ocre lateral).
    glColor3f(0.91f, 0.82f, 0.59f);
    tri(A0x, yInicio, z0, A0x, ySuperior, z1, A0x, yInferior, z1);
    tri(A1x, yInicio, z0, A1x, yInferior, z1, A1x, ySuperior, z1);
}

// Dibuja las 9 aristas del prisma triangular inclinado.
inline void tapaInclinadaAristas(float x0, float x1,
                                 float z0, float z1,
                                 float yInicio, float ySuperior,
                                 float yInferior) {
    glBegin(GL_LINES);
        // Triangulo lateral en x0 (3 aristas).
        glVertex3f(x0, yInicio,   z0); glVertex3f(x0, ySuperior, z1);
        glVertex3f(x0, ySuperior, z1); glVertex3f(x0, yInferior, z1);
        glVertex3f(x0, yInferior, z1); glVertex3f(x0, yInicio,   z0);

        // Triangulo lateral en x1 (3 aristas).
        glVertex3f(x1, yInicio,   z0); glVertex3f(x1, ySuperior, z1);
        glVertex3f(x1, ySuperior, z1); glVertex3f(x1, yInferior, z1);
        glVertex3f(x1, yInferior, z1); glVertex3f(x1, yInicio,   z0);

        // Aristas transversales entre x0 y x1 (3 aristas).
        glVertex3f(x0, yInicio,   z0); glVertex3f(x1, yInicio,   z0);
        glVertex3f(x0, ySuperior, z1); glVertex3f(x1, ySuperior, z1);
        glVertex3f(x0, yInferior, z1); glVertex3f(x1, yInferior, z1);
    glEnd();
}

} // namespace figura01

inline void dibujarFigura1() {
    // Cotas en mm / 10: X = [0..3.5], Y = [0..5.0], Z = [0..5.0]
    const float ANCHO       = 3.5f;   // 35 mm
    const float PROF_TOTAL  = 5.0f;   // 50 mm
    const float ESPESOR     = 1.2f;   // 12 mm
    const float ALT_FRENTE  = 2.5f;   // 25 mm
    const float ALT_MAX     = 5.0f;   // 50 mm
    const float Z_RAMPA     = 4.33f;  // 25 * tan(60 deg) = 43.30 mm
    const float ANCHO_RAN   = 2.0f;   // 20 mm
    const float X_RAN_0     = (ANCHO - ANCHO_RAN) * 0.5f; // 0.75
    const float X_RAN_1     = X_RAN_0 + ANCHO_RAN;        // 2.75

    // 1. Caras rellenas
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // Base posterior completa (Y = 0..1.2, Z = 1.2..5.0)
    figura01::cajaCaras(0.0f, 0.0f, ESPESOR, ANCHO, ESPESOR, PROF_TOTAL);
    // Patas frontales flanqueando la ranura interior (X = [0..0.75] y [2.75..3.5])
    figura01::cajaCaras(0.0f, 0.0f, 0.0f, X_RAN_0, ESPESOR, ESPESOR);
    figura01::cajaCaras(X_RAN_1, 0.0f, 0.0f, ANCHO, ESPESOR, ESPESOR);
    // Columna frontal superior sobre la ranura (Y = 1.2..2.5, Z = 0..1.2)
    figura01::cajaCaras(0.0f, ESPESOR, 0.0f, ANCHO, ALT_FRENTE, ESPESOR);
    // Tapa inclinada superior (de z=0, y=2.5 a z=4.33, y=[3.8..5.0])
    figura01::tapaInclinadaCaras(0.0f, ANCHO, 0.0f, Z_RAMPA,
                                  ALT_FRENTE, ALT_MAX, ALT_MAX - ESPESOR);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // 2. Aristas negras
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.5f);
    figura01::cajaAristas(0.0f, 0.0f, ESPESOR, ANCHO, ESPESOR, PROF_TOTAL);
    figura01::cajaAristas(0.0f, 0.0f, 0.0f, X_RAN_0, ESPESOR, ESPESOR);
    figura01::cajaAristas(X_RAN_1, 0.0f, 0.0f, ANCHO, ESPESOR, ESPESOR);
    figura01::cajaAristas(0.0f, ESPESOR, 0.0f, ANCHO, ALT_FRENTE, ESPESOR);
    figura01::tapaInclinadaAristas(0.0f, ANCHO, 0.0f, Z_RAMPA,
                                    ALT_FRENTE, ALT_MAX, ALT_MAX - ESPESOR);
    glLineWidth(1.0f);
}

#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 10 - Bloque en "L" con brazo frontal alargado
// ---------------------------------------------------------------------
// Sistema de coordenadas:
//   X = longitud total [0 .. 7.2] (72 mm / 10)
//   Y = altura          [0 .. 3.5] (35 mm / 10)
//   Z = ancho/profund.  [0 .. 4.0] (40 mm / 10)
//
// Escala: 1 unidad OpenGL = 10 mm.
// Se construye con tres volumenes principales: brazo frontal, bloque alto
// posterior y plataforma inferior del escalon interior.
// =====================================================================

namespace figura10 {

inline void quad(float x1, float y1, float z1,
                 float x2, float y2, float z2,
                 float x3, float y3, float z3,
                 float x4, float y4, float z4) {
    glBegin(GL_QUADS);
        glVertex3f(x1,y1,z1); glVertex3f(x2,y2,z2);
        glVertex3f(x3,y3,z3); glVertex3f(x4,y4,z4);
    glEnd();
}

inline void cajaCaras(float x0, float y0, float z0,
                      float x1, float y1, float z1) {
    // Superficie superior horizontal.
    glColor3f(0.60f, 0.80f, 0.98f);
    quad(x0,y1,z0, x1,y1,z0, x1,y1,z1, x0,y1,z1);

    // Base inferior.
    glColor3f(0.42f, 0.62f, 0.82f);
    quad(x0,y0,z0, x0,y0,z1, x1,y0,z1, x1,y0,z0);

    // Caras frontales y posteriores.
    glColor3f(0.99f, 0.92f, 0.70f);
    quad(x0,y0,z0, x1,y0,z0, x1,y1,z0, x0,y1,z0);
    quad(x0,y0,z1, x0,y1,z1, x1,y1,z1, x1,y0,z1);

    // Laterales.
    glColor3f(0.90f, 0.81f, 0.58f);
    quad(x0,y0,z0, x0,y1,z0, x0,y1,z1, x0,y0,z1);
    quad(x1,y0,z0, x1,y0,z1, x1,y1,z1, x1,y1,z0);
}

inline void cajaAristas(float x0, float y0, float z0,
                        float x1, float y1, float z1) {
    glBegin(GL_LINES);
        // Base.
        glVertex3f(x0,y0,z0); glVertex3f(x1,y0,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y0,z1);
        glVertex3f(x1,y0,z1); glVertex3f(x0,y0,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y0,z0);

        // Parte superior.
        glVertex3f(x0,y1,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y1,z0); glVertex3f(x1,y1,z1);
        glVertex3f(x1,y1,z1); glVertex3f(x0,y1,z1);
        glVertex3f(x0,y1,z1); glVertex3f(x0,y1,z0);

        // Verticales.
        glVertex3f(x0,y0,z0); glVertex3f(x0,y1,z0);
        glVertex3f(x1,y0,z0); glVertex3f(x1,y1,z0);
        glVertex3f(x1,y0,z1); glVertex3f(x1,y1,z1);
        glVertex3f(x0,y0,z1); glVertex3f(x0,y1,z1);
    glEnd();
}

} // namespace figura10

inline void dibujarFigura10() {
    // Medidas convertidas de milimetros a unidades OpenGL.
    const float LARGO_TOTAL = 7.2f; // 72 mm
    const float LARGO_BLOQUE = 4.0f; // 40 mm
    const float ALTURA_MAX = 3.5f;   // 35 mm
    const float ALTURA_BRAZO = 2.5f;// 25 mm
    const float ALTURA_ESCALON = 1.3f;// 13 mm
    const float ANCHO_TOTAL = 4.0f; // 40 mm
    const float ANCHO_SUPERIOR = 1.8f; // 18 mm
    const float ANCHO_BRAZO = 1.6f; // 16 mm

    // El cuerpo trasero ocupa los ultimos 40 mm del largo total.
    const float X_INICIO_BLOQUE = LARGO_TOTAL - LARGO_BLOQUE; // 3.2
    const float Z_INICIO_BRAZO = (ANCHO_TOTAL - ANCHO_BRAZO) / 2.0f; // 1.2

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // =====================================================
    // 1. BRAZO FRONTAL ALARGADO
    // =====================================================
    // 72 - 40 = 32 mm de tramo frontal antes del cuerpo posterior.
    figura10::cajaCaras(0.0f, 0.0f, Z_INICIO_BRAZO,
                        X_INICIO_BLOQUE, ALTURA_BRAZO, Z_INICIO_BRAZO + ANCHO_BRAZO);

    // =====================================================
    // 2. BLOQUE ALTO POSTERIOR
    // =====================================================
    figura10::cajaCaras(X_INICIO_BLOQUE, 0.0f, 0.0f,
                        LARGO_TOTAL, ALTURA_MAX, ANCHO_SUPERIOR);

    // =====================================================
    // 3. PLATAFORMA INFERIOR DEL ESCALON INTERIOR
    // =====================================================
    figura10::cajaCaras(X_INICIO_BLOQUE, 0.0f, ANCHO_SUPERIOR,
                        LARGO_TOTAL, ALTURA_ESCALON, ANCHO_TOTAL);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // =====================================================
    // 4. ARISTAS NEGRAS
    // =====================================================
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.5f);
    figura10::cajaAristas(0.0f, 0.0f, Z_INICIO_BRAZO,
                          X_INICIO_BLOQUE, ALTURA_BRAZO, Z_INICIO_BRAZO + ANCHO_BRAZO);
    figura10::cajaAristas(X_INICIO_BLOQUE, 0.0f, 0.0f,
                          LARGO_TOTAL, ALTURA_MAX, ANCHO_SUPERIOR);
    figura10::cajaAristas(X_INICIO_BLOQUE, 0.0f, ANCHO_SUPERIOR,
                          LARGO_TOTAL, ALTURA_ESCALON, ANCHO_TOTAL);
    glLineWidth(1.0f);
}

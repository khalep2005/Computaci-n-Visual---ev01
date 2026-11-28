#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 4 - Dos paredes con rampa unidas por un puente central ranurado
// ---------------------------------------------------------------------
// Eje X: entre paredes 0..4 | Eje Y: altura 0..4 | Eje Z: largo 0..4
// 1 modulo = 1.5 unidades del dibujo.
// El puente tiene una ranura en V simetrica, de 1 modulo de profundidad.
// =====================================================================

namespace fig4 {

const float ANCHO = 4.0f;

// p: profundidad (X), q: largo de la pared (Z invertido), h: altura (Y)
inline void v(float p, float q, float h) {
    glVertex3f(p, h, ANCHO - q);
}

inline void v3(const float a[3]) { v(a[0], a[1], a[2]); }

const int N_PARED = 5;
const float PARED[N_PARED][2] = {
    {0, 0}, {4, 0}, {4, 4}, {3, 4}, {0, 1}
};

// Vertices del puente (p, q, h). La ranura en V es simetrica en p = 2.
const float PUENTE[12][3] = {
    {1, 1, 1},  //  0 pie de la rampa, izquierda
    {2, 1, 1},  //  1 pie de la rampa, centro
    {3, 1, 1},  //  2 pie de la rampa, derecha
    {1, 3, 3},  //  3 borde de la V sobre la rampa, izquierda
    {2, 2, 2},  //  4 punta de la V sobre la rampa
    {3, 3, 3},  //  5 borde de la V sobre la rampa, derecha
    {1, 4, 3},  //  6 atras arriba, izquierda
    {2, 4, 2},  //  7 atras, fondo de la V
    {3, 4, 3},  //  8 atras arriba, derecha
    {1, 4, 1},  //  9 atras abajo, izquierda
    {2, 4, 1},  // 10 atras abajo, centro
    {3, 4, 1}   // 11 atras abajo, derecha
};

struct Cara { int v[4]; int color; };

// La rampa y la cara trasera van en dos mitades porque GL_POLYGON
// solo admite poligonos convexos. Los extremos pegados a las paredes
// no se dibujan.
const int N_CARAS = 7;
const Cara CARAS[N_CARAS] = {
    {{0, 1, 4, 3},   2},   // rampa, mitad izquierda
    {{1, 2, 5, 4},   2},   // rampa, mitad derecha
    {{3, 4, 7, 6},   5},   // ranura, cara izquierda
    {{4, 5, 8, 7},   3},   // ranura, cara derecha
    {{9, 10, 7, 6},  0},   // atras, mitad izquierda
    {{10, 11, 8, 7}, 0},   // atras, mitad derecha
    {{0, 2, 11, 9},  1}    // base
};

const int N_ARISTAS = 11;
const int ARISTAS[N_ARISTAS][2] = {
    {0, 2}, {0, 3}, {2, 5},   // rampa
    {3, 4}, {4, 5},           // V sobre la rampa
    {4, 7},                   // fondo de la ranura
    {6, 7}, {7, 8},           // V de atras
    {3, 6}, {5, 8},           // bordes superiores junto a las paredes
    {9, 11}                   // base trasera
};

const float PALETA[6][3] = {
    {0.85f, 0.25f, 0.25f},   // rojo
    {0.25f, 0.45f, 0.85f},   // azul
    {0.30f, 0.75f, 0.40f},   // verde
    {0.90f, 0.65f, 0.20f},   // naranja
    {0.60f, 0.35f, 0.75f},   // violeta
    {0.30f, 0.75f, 0.80f}    // celeste
};

inline void pared(float p0, float p1) {
    glColor3f(0.75f, 0.78f, 0.85f);
    for (int c = 0; c < 2; ++c) {
        float p = (c == 0) ? p0 : p1;
        glBegin(GL_POLYGON);
        for (int i = 0; i < N_PARED; ++i)
            v(p, PARED[i][0], PARED[i][1]);
        glEnd();
    }
    glBegin(GL_QUADS);
    for (int i = 0; i < N_PARED; ++i) {
        int j = (i + 1) % N_PARED;
        glColor3fv(PALETA[i % 6]);
        v(p0, PARED[i][0], PARED[i][1]);
        v(p1, PARED[i][0], PARED[i][1]);
        v(p1, PARED[j][0], PARED[j][1]);
        v(p0, PARED[j][0], PARED[j][1]);
    }
    glEnd();
}

inline void puente() {
    glBegin(GL_QUADS);
    for (int c = 0; c < N_CARAS; ++c) {
        glColor3fv(PALETA[CARAS[c].color]);
        for (int k = 0; k < 4; ++k)
            v3(PUENTE[CARAS[c].v[k]]);
    }
    glEnd();
}

inline void aristasPared(float p0, float p1) {
    for (int c = 0; c < 2; ++c) {
        float p = (c == 0) ? p0 : p1;
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < N_PARED; ++i)
            v(p, PARED[i][0], PARED[i][1]);
        glEnd();
    }
    glBegin(GL_LINES);
    for (int i = 0; i < N_PARED; ++i) {
        v(p0, PARED[i][0], PARED[i][1]);
        v(p1, PARED[i][0], PARED[i][1]);
    }
    glEnd();
}

inline void aristasPuente() {
    glBegin(GL_LINES);
    for (int i = 0; i < N_ARISTAS; ++i) {
        v3(PUENTE[ARISTAS[i][0]]);
        v3(PUENTE[ARISTAS[i][1]]);
    }
    glEnd();
}

} // namespace fig4

inline void dibujarFigura4() {
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    fig4::pared(0.0f, 1.0f);
    fig4::pared(3.0f, 4.0f);
    fig4::puente();
    glDisable(GL_POLYGON_OFFSET_FILL);

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    fig4::aristasPared(0.0f, 1.0f);
    fig4::aristasPared(3.0f, 4.0f);
    fig4::aristasPuente();
    glLineWidth(1.0f);
}
#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 6 - Bloque escalonado con rampas y canal central
// ---------------------------------------------------------------------
// Coordenadas del dibujo (d, w, h) en modulos, de 0 a 3:
//   d: de atras hacia adelante (eje X)
//   w: del costado visible hacia el otro (eje Z invertido)
//   h: altura (eje Y)
// Todas las caras son poligonos convexos.
// =====================================================================

namespace fig6 {

const float ESCALA = 1.5f;   // tamano total 4.5 x 4.5 x 4.5

inline void v(const float p[3]) {
    glVertex3f(p[0] * ESCALA, p[2] * ESCALA, (3.0f - p[1]) * ESCALA);
}

const float V[28][3] = {   // (d, w, h)
    {0, 0, 0},   // 0
    {2, 0, 0},   // 1
    {2, 0, 1},   // 2
    {1, 0, 2},   // 3
    {0, 0, 2},   // 4
    {3, 0, 0},   // 5
    {3, 0, 1},   // 6
    {0, 3, 0},   // 7
    {2, 3, 0},   // 8
    {2, 3, 1},   // 9
    {1, 3, 2},   // 10
    {0, 3, 2},   // 11
    {3, 3, 0},   // 12
    {3, 3, 1},   // 13
    {1, 1, 1},   // 14
    {2, 1, 1},   // 15
    {1, 1, 2},   // 16
    {3, 1, 1},   // 17
    {3, 1, 0},   // 18
    {1, 2, 1},   // 19
    {2, 2, 1},   // 20
    {1, 2, 2},   // 21
    {3, 2, 1},   // 22
    {3, 2, 0},   // 23
    {0, 3, 3},   // 24
    {0, 1, 3},   // 25
    {1, 3, 3},   // 26
    {1, 1, 3},   // 27
};

// color: 0 rojo, 1 celeste, 2 verde, 3 violeta
const float PALETA[4][3] = {
    {0.88f, 0.55f, 0.55f},
    {0.55f, 0.78f, 0.80f},
    {0.55f, 0.80f, 0.55f},
    {0.58f, 0.55f, 0.88f}
};

struct Cara { int color; int n; int v[5]; };

const int N_CARAS = 23;
const Cara CARAS[N_CARAS] = {
    {0, 5, {0, 1, 2, 3, 4}},
    {0, 4, {1, 5, 6, 2}},
    {0, 5, {7, 8, 9, 10, 11}},
    {0, 4, {8, 12, 13, 9}},
    {0, 3, {14, 15, 16}},
    {0, 3, {15, 17, 18}},
    {0, 3, {19, 20, 21}},
    {0, 3, {20, 22, 23}},
    {1, 5, {0, 7, 24, 25, 4}},
    {1, 4, {3, 10, 26, 27}},
    {1, 4, {14, 19, 21, 16}},
    {1, 4, {5, 18, 17, 6}},
    {3, 4, {2, 6, 17, 15}},
    {2, 4, {3, 2, 15, 16}},
    {1, 4, {23, 12, 13, 22}},
    {3, 4, {20, 22, 13, 9}},
    {2, 4, {21, 20, 9, 10}},
    {3, 4, {14, 15, 20, 19}},
    {2, 4, {15, 18, 23, 20}},
    {3, 4, {25, 27, 26, 24}},
    {2, 4, {4, 3, 27, 25}},
    {3, 4, {0, 5, 12, 7}},
    {0, 4, {11, 10, 26, 24}},   // costado superior oculto
};

const int N_ARISTAS = 42;
const int ARISTAS[N_ARISTAS][2] = {
    {0, 5}, {5, 6}, {6, 2}, {2, 3}, {7, 12}, {12, 13},
    {13, 9}, {9, 10}, {3, 4}, {4, 0}, {0, 7}, {7, 24},
    {24, 25}, {25, 4}, {25, 27}, {27, 26}, {26, 24}, {3, 27},
    {26, 10}, {3, 16}, {16, 15}, {15, 2}, {6, 17}, {17, 15},
    {18, 17}, {21, 10}, {9, 20}, {20, 21}, {20, 22}, {22, 13},
    {23, 22}, {16, 14}, {14, 15}, {15, 18}, {21, 19}, {19, 20},
    {20, 23}, {5, 18}, {23, 12}, {14, 19}, {15, 20}, {18, 23},
};

} // namespace fig6

inline void dibujarFigura6() {
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    for (int c = 0; c < fig6::N_CARAS; ++c) {
        glColor3fv(fig6::PALETA[fig6::CARAS[c].color]);
        glBegin(GL_POLYGON);
        for (int k = 0; k < fig6::CARAS[c].n; ++k)
            fig6::v(fig6::V[fig6::CARAS[c].v[k]]);
        glEnd();
    }
    glDisable(GL_POLYGON_OFFSET_FILL);

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < fig6::N_ARISTAS; ++i) {
        fig6::v(fig6::V[fig6::ARISTAS[i][0]]);
        fig6::v(fig6::V[fig6::ARISTAS[i][1]]);
    }
    glEnd();
    glLineWidth(1.0f);
}
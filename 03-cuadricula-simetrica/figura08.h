#pragma once
#include <GL/freeglut.h>

// =====================================================================
// FIGURA 8 - Prisma de 5 x 6 x 5 con ranuras (cuadricula simetrica)
// ---------------------------------------------------------------------
// Origen local (0,0,0) en la esquina inferior trasera.
//   Eje X (rojo)  : largo del prisma, 0..5  (direccion de las ranuras)
//   Eje Y (verde) : altura,           0..6
//   Eje Z (azul)  : ancho,            0..5
//
// Todas las ranuras recorren el prisma de lado a lado en X, asi que la
// figura es un PERFIL (corte en el plano Z-Y) extruido 5 unidades en X.
// El perfil tiene 18 vertices:
//   - ranura inferior : 1 de ancho x 1 de alto, centrada
//   - ranura superior : 3 de ancho x 1 de profundo (deja dos rieles de 1)
//   - dos muescas en V laterales: base de 2 (de Y=2 a Y=4), 1 de profundo
//
// Todo lo auxiliar vive en el namespace fig8 para no chocar con las
// figuras de los demas companeros.
// =====================================================================

namespace fig8 {

const float LARGO = 5.0f;      // extrusion a lo largo de X
const int   N_PERFIL = 18;

// Perfil (z, y) recorrido en un solo sentido
const float PERFIL[N_PERFIL][2] = {
    {0, 0}, {2, 0}, {2, 1}, {3, 1}, {3, 0}, {5, 0},   // base con ranura inferior
    {5, 2}, {4, 3}, {5, 4}, {5, 6},                   // lado z=5 con muesca en V
    {4, 6}, {4, 5}, {1, 5}, {1, 6}, {0, 6},           // ranura superior
    {0, 4}, {1, 3}, {0, 2}                            // lado z=0 con muesca en V
};

// El perfil NO es convexo, asi que las tapas se dividen en piezas
// convexas (rectangulos y triangulos) para poder usar GL_POLYGON.
struct Pieza { int n; float v[4][2]; };

const int N_PIEZAS = 11;
const Pieza TAPA[N_PIEZAS] = {
    {4, {{0, 0}, {2, 0}, {2, 1}, {0, 1}}},   // base izquierda
    {4, {{3, 0}, {5, 0}, {5, 1}, {3, 1}}},   // base derecha
    {4, {{0, 1}, {5, 1}, {5, 2}, {0, 2}}},   // franja sobre la ranura inferior
    {4, {{1, 2}, {4, 2}, {4, 4}, {1, 4}}},   // nucleo entre las muescas
    {3, {{0, 2}, {1, 2}, {1, 3}, {0, 0}}},   // muesca izquierda, mitad inferior
    {3, {{1, 3}, {1, 4}, {0, 4}, {0, 0}}},   // muesca izquierda, mitad superior
    {3, {{4, 2}, {5, 2}, {4, 3}, {0, 0}}},   // muesca derecha, mitad inferior
    {3, {{4, 3}, {4, 4}, {5, 4}, {0, 0}}},   // muesca derecha, mitad superior
    {4, {{0, 4}, {5, 4}, {5, 5}, {0, 5}}},   // franja bajo la ranura superior
    {4, {{0, 5}, {1, 5}, {1, 6}, {0, 6}}},   // riel izquierdo
    {4, {{4, 5}, {5, 5}, {5, 6}, {4, 6}}}    // riel derecho
};

const float PALETA[6][3] = {
    {0.85f, 0.25f, 0.25f},   // rojo
    {0.25f, 0.45f, 0.85f},   // azul
    {0.30f, 0.75f, 0.40f},   // verde
    {0.90f, 0.65f, 0.20f},   // naranja
    {0.60f, 0.35f, 0.75f},   // violeta
    {0.30f, 0.75f, 0.80f}    // celeste
};

// Tapas del prisma (planos x = 0 y x = LARGO)
inline void dibujarTapas() {
    for (int x = 0; x < 2; ++x) {
        float px = (x == 0) ? 0.0f : LARGO;
        if (x == 0) glColor3f(0.55f, 0.55f, 0.60f);   // tapa trasera
        else        glColor3f(0.75f, 0.78f, 0.85f);   // tapa frontal (la que se ve)
        for (int p = 0; p < N_PIEZAS; ++p) {
            glBegin(GL_POLYGON);
            for (int k = 0; k < TAPA[p].n; ++k)
                glVertex3f(px, TAPA[p].v[k][1], TAPA[p].v[k][0]);
            glEnd();
        }
    }
}

// Paredes laterales: un cuadrilatero por cada arista del perfil
inline void dibujarParedes() {
    glBegin(GL_QUADS);
    for (int i = 0; i < N_PERFIL; ++i) {
        int j = (i + 1) % N_PERFIL;
        glColor3fv(PALETA[i % 6]);
        glVertex3f(0.0f,   PERFIL[i][1], PERFIL[i][0]);
        glVertex3f(LARGO,  PERFIL[i][1], PERFIL[i][0]);
        glVertex3f(LARGO,  PERFIL[j][1], PERFIL[j][0]);
        glVertex3f(0.0f,   PERFIL[j][1], PERFIL[j][0]);
    }
    glEnd();
}

// Aristas en negro para que se parezca al dibujo del enunciado
inline void dibujarAristas() {
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    for (int x = 0; x < 2; ++x) {
        float px = (x == 0) ? 0.0f : LARGO;
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < N_PERFIL; ++i)
            glVertex3f(px, PERFIL[i][1], PERFIL[i][0]);
        glEnd();
    }
    glBegin(GL_LINES);
    for (int i = 0; i < N_PERFIL; ++i) {
        glVertex3f(0.0f,  PERFIL[i][1], PERFIL[i][0]);
        glVertex3f(LARGO, PERFIL[i][1], PERFIL[i][0]);
    }
    glEnd();
    glLineWidth(1.0f);
}

} // namespace fig8

inline void dibujarFigura8() {
    // Se desplazan las caras rellenas un poco hacia atras en profundidad para que las aristas negras no parpadeen (z-fighting).
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    fig8::dibujarTapas();
    fig8::dibujarParedes();
    glDisable(GL_POLYGON_OFFSET_FILL);

    fig8::dibujarAristas();
}
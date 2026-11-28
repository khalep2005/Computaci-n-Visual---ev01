#pragma once
#include <GL/freeglut.h>

// Figura 3 - Dimensiones: X = [0..3], Y = [0..3], Z = [0..6]
// Vista por defecto: la esquina mas cercana a la camara es (3, 0, 6).
//   - Cara frontal (Z = 6)  -> se ve a la IZQUIERDA en la imagen
//   - Cara lateral (X = 3)  -> se ve a la DERECHA en la imagen
// Colores segun la leyenda: azul = horizontal, amarillo = vertical, morado = inclinado.

static void f3Tri(float x1, float y1, float z1,
                  float x2, float y2, float z2,
                  float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
        glVertex3f(x1, y1, z1); glVertex3f(x2, y2, z2); glVertex3f(x3, y3, z3);
    glEnd();
}

static void f3Quad(float x1, float y1, float z1,
                   float x2, float y2, float z2,
                   float x3, float y3, float z3,
                   float x4, float y4, float z4) {
    glBegin(GL_QUADS);
        glVertex3f(x1, y1, z1); glVertex3f(x2, y2, z2);
        glVertex3f(x3, y3, z3); glVertex3f(x4, y4, z4);
    glEnd();
}

static void f3Arista(float x1, float y1, float z1, float x2, float y2, float z2) {
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
}

void dibujarFigura3() {
    // Empuja los poligonos un poco hacia atras para que las aristas negras se vean limpias
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // =====================================================
    // PLANOS HORIZONTALES (AZUL)
    // =====================================================
    glColor3f(0.60f, 0.80f, 0.98f);
    // Base inferior
    f3Quad(0,0,0,  3,0,0,  3,0,6,  0,0,6);
    // Techo (Y = 3), planta en forma de "L" con esquina recortada
    f3Quad(0,3,0,  1,3,0,  1,3,3,  0,3,3);   // franja trasera izquierda
    f3Quad(0,3,3,  3,3,3,  3,3,4,  0,3,4);   // franja transversal
    f3Tri (0,3,4,  2,3,4,  0,3,6);           // triangulo frontal izquierdo
    // Piso de la ranura (Y = 1)
    f3Quad(1,1,0,  2,1,0,  2,1,3,  1,1,3);
    f3Quad(2,1,1,  3,1,1,  3,1,3,  2,1,3);

    // =====================================================
    // PLANOS VERTICALES (AMARILLO)
    // =====================================================
    glColor3f(0.99f, 0.92f, 0.70f);
    // Cara frontal Z = 6 (pentagono concavo dividido en cuadrilatero + triangulo)
    f3Quad(0,0,6,  3,0,6,  3,1,6,  2,1,6);
    f3Tri (0,0,6,  2,1,6,  0,3,6);
    // Cara izquierda X = 0
    f3Quad(0,0,0,  0,0,6,  0,3,6,  0,3,0);
    // Cara trasera Z = 0 (con la ranura en el centro)
    f3Quad(0,0,0,  3,0,0,  3,1,0,  0,1,0);
    f3Quad(0,1,0,  1,1,0,  1,3,0,  0,3,0);
    f3Quad(2,1,0,  3,1,0,  3,3,0,  2,3,0);
    // Cara derecha X = 3, parte delantera (Z = 3..6)
    f3Quad(3,0,3,  3,0,6,  3,1,6,  3,1,3);
    f3Quad(3,1,3,  3,1,6,  3,3,4,  3,3,3);
    // Cara derecha X = 3, parte trasera (Z = 0..3)
    f3Quad(3,0,0,  3,0,3,  3,1,3,  3,1,0);
    f3Tri (3,1,0,  3,1,1,  3,3,0);           // costado triangular de la rampa trasera
    // Paredes de la ranura
    f3Quad(1,1,0,  1,1,3,  1,3,3,  1,3,0);   // pared X = 1
    f3Quad(1,1,3,  3,1,3,  3,3,3,  1,3,3);   // pared Z = 3
    // Costado interior de la rampa trasera (X = 2)
    f3Tri (2,1,0,  2,1,1,  2,3,0);

    // =====================================================
    // PLANOS INCLINADOS (MORADO)
    // =====================================================
    glColor3f(0.82f, 0.68f, 0.93f);
    // Triangulo esquinado (plano x + y + z = 9)
    f3Tri (0,3,6,  2,3,4,  2,1,6);
    // Franja inclinada frontal (plano y + z = 7)
    f3Quad(2,3,4,  3,3,4,  3,1,6,  2,1,6);
    // Rampa trasera (sube hacia Z = 0)
    f3Quad(2,3,0,  3,3,0,  3,1,1,  2,1,1);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // =====================================================
    // ARISTAS NEGRAS
    // =====================================================
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        // Base
        f3Arista(0,0,0, 3,0,0);  f3Arista(3,0,0, 3,0,6);
        f3Arista(3,0,6, 0,0,6);  f3Arista(0,0,6, 0,0,0);
        // Verticales exteriores
        f3Arista(0,0,0, 0,3,0);  f3Arista(3,0,0, 3,3,0);
        f3Arista(3,0,6, 3,1,6);  f3Arista(0,0,6, 0,3,6);
        // Contorno del techo
        f3Arista(0,3,0, 1,3,0);  f3Arista(1,3,0, 1,3,3);
        f3Arista(1,3,3, 3,3,3);  f3Arista(3,3,3, 3,3,4);
        f3Arista(3,3,4, 2,3,4);  f3Arista(2,3,4, 0,3,6);
        f3Arista(0,3,6, 0,3,0);
        // Planos inclinados frontales
        f3Arista(3,3,4, 3,1,6);  f3Arista(3,1,6, 2,1,6);
        f3Arista(2,1,6, 2,3,4);  f3Arista(2,1,6, 0,3,6);
        // Ranura
        f3Arista(1,3,0, 1,1,0);  f3Arista(1,1,0, 1,1,3);
        f3Arista(1,1,3, 1,3,3);  f3Arista(1,1,3, 3,1,3);
        f3Arista(3,1,3, 3,3,3);  f3Arista(3,1,3, 3,1,1);
        f3Arista(1,1,0, 2,1,0);
        // Rampa trasera
        f3Arista(3,1,1, 3,3,0);  f3Arista(3,3,0, 2,3,0);
        f3Arista(2,3,0, 2,1,1);  f3Arista(2,1,1, 3,1,1);
        f3Arista(2,1,1, 2,1,0);  f3Arista(2,1,0, 2,3,0);
    glEnd();
    glLineWidth(1.0f);
}
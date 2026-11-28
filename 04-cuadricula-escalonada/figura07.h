#pragma once
#include <GL/freeglut.h>

static void f7Quad(float x1, float y1, float z1,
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

static void f7Tri(float x1, float y1, float z1,
                  float x2, float y2, float z2,
                  float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3);
    glEnd();
}

static void f7Linea(float x1, float y1, float z1,
                    float x2, float y2, float z2) {
    glBegin(GL_LINES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glEnd();
}

void dibujarFigura7() {
    // 1. CARAS RELLENAS
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // --- Caras Horizontales (Azul) ---
    glColor3f(0.25f, 0.55f, 0.85f);
    // Base inferior (Y = 0): trapecio trasero + rectángulo frontal
    f7Quad(0,0,0,  5,0,0,  4,0,1,  1,0,1);
    f7Quad(1,0,1,  4,0,1,  4,0,4,  1,0,4);
    // Tope superior de la placa trasera (Y = 6)
    f7Quad(0,6,0,  5,6,0,  4,6,1,  1,6,1);

    // --- Caras Verticales (Amarillo) ---
    glColor3f(0.90f, 0.78f, 0.30f);
    // Espalda de la placa trasera (Z = 0)
    f7Quad(0,0,0,  5,0,0,  5,6,0,  0,6,0);
    // Frente inferior (Z = 4)
    f7Quad(1,0,4,  4,0,4,  4,1,4,  1,1,4);
    // Frente de la placa trasera (Z = 1, a los lados del nervio)
    f7Quad(1,3,1,  2,3,1,  2,6,1,  1,6,1);
    f7Quad(3,3,1,  4,3,1,  4,6,1,  3,6,1);
    // Laterales de la rampa (X = 1 y X = 4)
    f7Quad(1,0,1,  1,0,4,  1,1,4,  1,3,1);
    f7Quad(4,0,1,  4,0,4,  4,1,4,  4,3,1);
    // Laterales triangulares del nervio central (X = 2 y X = 3)
    f7Tri(2,1,4,  2,3,1,  2,6,1);
    f7Tri(3,1,4,  3,3,1,  3,6,1);

    // --- Caras Inclinadas y Chaflanes (Morado) ---
    glColor3f(0.65f, 0.40f, 0.80f);
    // Chaflanes traseros izquierdo y derecho
    f7Quad(0,0,0,  1,0,1,  1,6,1,  0,6,0);
    f7Quad(4,0,1,  5,0,0,  5,6,0,  4,6,1);
    // Rampas izquierda y derecha
    f7Quad(1,1,4,  2,1,4,  2,3,1,  1,3,1);
    f7Quad(3,1,4,  4,1,4,  4,3,1,  3,3,1);
    // Cara inclinada del nervio central
    f7Quad(2,1,4,  3,1,4,  3,6,1,  2,6,1);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // 2. ARISTAS NEGRAS
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(1.5f);

    // Base inferior (Y = 0)
    f7Linea(0,0,0, 5,0,0);  f7Linea(5,0,0, 4,0,1);
    f7Linea(4,0,1, 4,0,4);  f7Linea(4,0,4, 1,0,4);
    f7Linea(1,0,4, 1,0,1);  f7Linea(1,0,1, 0,0,0);

    // Tope superior (Y = 6)
    f7Linea(0,6,0, 5,6,0);  f7Linea(5,6,0, 4,6,1);
    f7Linea(4,6,1, 1,6,1);  f7Linea(1,6,1, 0,6,0);

    // Aristas verticales de la placa trasera y chaflanes
    f7Linea(0,0,0, 0,6,0);  f7Linea(5,0,0, 5,6,0);
    f7Linea(1,0,1, 1,6,1);  f7Linea(4,0,1, 4,6,1);

    // Frente inferior y rampa
    f7Linea(1,0,4, 1,1,4);  f7Linea(4,0,4, 4,1,4);
    f7Linea(1,1,4, 4,1,4);
    f7Linea(1,1,4, 1,3,1);  f7Linea(4,1,4, 4,3,1);
    f7Linea(1,3,1, 2,3,1);  f7Linea(3,3,1, 4,3,1);

    // Nervio central
    f7Linea(2,1,4, 2,6,1);  f7Linea(3,1,4, 3,6,1);
    f7Linea(2,1,4, 2,3,1);  f7Linea(3,1,4, 3,3,1);
    f7Linea(2,3,1, 2,6,1);  f7Linea(3,3,1, 3,6,1);
}
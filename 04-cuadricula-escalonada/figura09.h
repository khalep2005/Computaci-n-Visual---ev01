#pragma once
#include <GL/freeglut.h>

static void f9Quad(float x1, float y1, float z1,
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

static void f9Tri(float x1, float y1, float z1,
                  float x2, float y2, float z2,
                  float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3);
    glEnd();
}

static void f9Linea(float x1, float y1, float z1,
                    float x2, float y2, float z2) {
    glBegin(GL_LINES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glEnd();
}

void dibujarFigura9() {
    // 1. CARAS RELLENAS
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // --- Caras Horizontales (Azul) ---
    glColor3f(0.25f, 0.55f, 0.85f);
    // Base inferior (Y = 0)
    f9Quad(0,0,0,  4,0,0,  4,0,4,  0,0,4);
    // Plataforma media (Y = 1)
    f9Quad(1,1,0,  3,1,0,  3,1,1,  1,1,1);
    f9Quad(0,1,1,  4,1,1,  4,1,2,  0,1,2);
    f9Quad(2,1,2,  3,1,2,  3,1,4,  2,1,4);
    // Torre izquierda (Y = 4)
    f9Quad(0,4,0,  1,4,0,  1,4,1,  0,4,1);
    // Torre derecha (Y = 4)
    f9Quad(3,4,0,  4,4,0,  4,4,1,  3,4,1);



    // --- Caras Verticales (Amarillo) ---
    glColor3f(0.90f, 0.78f, 0.30f);
    // Atras Z = 0
    f9Quad(0,0,0,  4,0,0,  4,1,0,  0,1,0);
    f9Quad(0,1,0,  1,1,0,  1,4,0,  0,4,0);
    f9Quad(3,1,0,  4,1,0,  4,4,0,  3,4,0);
    // Izquierda X = 0
    f9Quad(0,0,0,  0,0,2,  0,1,2,  0,1,0);
    f9Quad(0,1,0,  0,1,1,  0,4,1,  0,4,0);
    // Derecha X = 4
    f9Quad(4,0,0,  4,0,2,  4,1,2,  4,1,0);
    f9Quad(4,1,0,  4,1,1,  4,4,1,  4,4,0);
    // Frente Z = 4
    f9Tri(0,0,4,   2,0,4,  2,1,4);
    f9Quad(2,0,4,  3,0,4,  3,1,4,  2,1,4);
    f9Tri(3,0,4,   4,0,4,  3,1,4);
    // Triangulos internos de los chaflanes Z = 2
    f9Tri(0,0,2,   0,1,2,  2,1,2);
    f9Tri(3,1,2,   4,0,2,  4,1,2);
    // Caras internas torre izquierda (X = 1 y Z = 1)
    f9Quad(1,1,0,  1,1,1,  1,4,1,  1,4,0);
    f9Quad(0,1,1,  1,1,1,  1,4,1,  0,4,1);
    // Caras internas torre derecha (X = 3 y Z = 1)
    f9Quad(3,1,0,  3,1,1,  3,4,1,  3,4,0);
    f9Quad(3,1,1,  4,1,1,  4,4,1,  3,4,1);



    // --- Caras Inclinadas (Morado) ---
    glColor3f(0.65f, 0.40f, 0.80f);
    // Chaflan izquierdo
    f9Quad(0,0,4,  2,1,4,  2,1,2,  0,0,2);
    // Chaflan derecho
    f9Quad(3,1,4,  4,0,4,  4,0,2,  3,1,2);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // 2. ARISTAS NEGRAS
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(1.5f);


    // --- Horizontales ---
    // Y=0
    f9Linea(0,0,0, 4,0,0);  f9Linea(4,0,0, 4,0,4);
    f9Linea(4,0,4, 0,0,4);  f9Linea(0,0,4, 0,0,0);
    // Y=1
    f9Linea(0,1,1, 1,1,1);  f9Linea(1,1,1, 1,1,0);
    f9Linea(1,1,0, 3,1,0);  f9Linea(3,1,0, 3,1,1);
    f9Linea(3,1,1, 4,1,1);  f9Linea(4,1,1, 4,1,2);
    f9Linea(4,1,2, 3,1,2);  f9Linea(3,1,2, 3,1,4);
    f9Linea(3,1,4, 2,1,4);  f9Linea(2,1,4, 2,1,2);
    f9Linea(2,1,2, 0,1,2);  f9Linea(0,1,2, 0,1,1);
    // Y=4
    f9Linea(0,4,0, 1,4,0);  f9Linea(1,4,0, 1,4,1);
    f9Linea(1,4,1, 0,4,1);  f9Linea(0,4,1, 0,4,0);

    f9Linea(3,4,0, 4,4,0);  f9Linea(4,4,0, 4,4,1);
    f9Linea(4,4,1, 3,4,1);  f9Linea(3,4,1, 3,4,0);



    // --- Verticales ---
    // X=0
    f9Linea(0,0,0, 0,4,0);  f9Linea(0,1,1, 0,4,1);
    f9Linea(0,0,2, 0,1,2);
    // X=1
    f9Linea(1,1,0, 1,4,0);  f9Linea(1,1,1, 1,4,1);
    // X=3
    f9Linea(3,1,0, 3,4,0);  f9Linea(3,1,1, 3,4,1);
    // X=4
    f9Linea(4,0,0, 4,4,0);  f9Linea(4,1,1, 4,4,1);
    f9Linea(4,0,2, 4,1,2);



    // --- Diagonales ---
    // Chaflan izquierdo
    f9Linea(0,0,2, 2,1,2);  f9Linea(0,0,4, 2,1,4);
    // Chaflan derecho
    f9Linea(3,1,4, 4,0,4);  f9Linea(3,1,2, 4,0,2);
}
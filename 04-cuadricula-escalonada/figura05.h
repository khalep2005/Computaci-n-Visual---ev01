#pragma once
#include <GL/freeglut.h>

static void f5Quad(float x1, float y1, float z1,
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

static void f5Tri(float x1, float y1, float z1,
                  float x2, float y2, float z2,
                  float x3, float y3, float z3) {
    glBegin(GL_TRIANGLES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3);
    glEnd();
}

static void f5Linea(float x1, float y1, float z1,
                    float x2, float y2, float z2) {
    glBegin(GL_LINES);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glEnd();
}

void dibujarFigura5() {
    // 1. CARAS RELLENAS
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // --- Caras Horizontales (Azul) ---
    glColor3f(0.25f, 0.55f, 0.85f);
    // Base inferior (Y = 0)
    f5Quad(0,0,0,  6,0,0,  6,0,6,  0,0,6);
    // Triangulo frontal derecho (Y = 2)
    f5Tri(6,2,6,  4,2,6,  6,2,4);
    // Triangulo frontal izquierdo (Y = 2)
    f5Tri(0,2,6,  2,2,6,  0,2,4);
    // Plataforma media (Y = 4)
    f5Quad(0,4,2,  6,4,2,  6,4,4,  0,4,4);
    f5Quad(2,4,4,  4,4,4,  4,4,6,  2,4,6);
    f5Tri(4,4,4,   6,4,4,  4,4,6);
    f5Tri(0,4,4,   2,4,4,  2,4,6);
    // Torre izquierda (Y = 6)
    f5Quad(0,6,0,  2,6,0,  2,6,2,  0,6,2);
    // Torre derecha (Y = 6)
    f5Quad(4,6,0,  6,6,0,  6,6,2,  4,6,2);



    // --- Caras Verticales (Amarillo) ---
    glColor3f(0.90f, 0.78f, 0.30f);
    // Frente Z = 6
    f5Quad(0,0,6,  6,0,6,  6,2,6,  0,2,6);
    f5Quad(2,2,6,  4,2,6,  4,4,6,  2,4,6);
    // Derecha X = 6
    f5Quad(6,0,0,  6,0,6,  6,2,6,  6,2,0);
    f5Quad(6,2,0,  6,2,4,  6,4,4,  6,4,0);
    f5Quad(6,4,0,  6,4,2,  6,6,2,  6,6,0);
    // Izquierda X = 0
    f5Quad(0,0,0,  0,0,6,  0,2,6,  0,2,0);
    f5Quad(0,2,0,  0,2,4,  0,4,4,  0,4,0);
    f5Quad(0,4,0,  0,4,2,  0,6,2,  0,6,0);
    // Atras Z = 0
    f5Quad(0,0,0,  6,0,0,  6,4,0,  0,4,0);
    f5Quad(0,4,0,  3,4,0,  2,6,0,  0,6,0);
    f5Quad(3,4,0,  6,4,0,  6,6,0,  4,6,0);
    // Frente de la torre Z = 2
    f5Quad(0,4,2,  3,4,2,  2,6,2,  0,6,2);
    f5Quad(3,4,2,  6,4,2,  6,6,2,  4,6,2);



    // --- Caras Inclinadas (Morado) ---
    glColor3f(0.65f, 0.40f, 0.80f);
    // Chaflan derecho
    f5Quad(4,2,6,  6,2,4,  6,4,4,  4,4,6);
    // Chaflan izquierdo
    f5Quad(0,2,4,  2,2,6,  2,4,6,  0,4,4);
    // Pendientes del valle superior
    f5Quad(2,6,0,  2,6,2,  3,4,2,  3,4,0);
    f5Quad(4,6,0,  3,4,0,  3,4,2,  4,6,2);

    glDisable(GL_POLYGON_OFFSET_FILL);

    // 2. ARISTAS NEGRAS
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(1.5f);


    // --- Horizontales ---
    // Y=0
    f5Linea(0,0,0, 0,0,6);  f5Linea(0,0,6, 6,0,6);
    f5Linea(6,0,6, 6,0,0);  f5Linea(6,0,0, 0,0,0);
    // Y=2
    f5Linea(0,2,4, 0,2,6);  f5Linea(0,2,6, 2,2,6);
    f5Linea(2,2,6, 0,2,4);

    f5Linea(4,2,6, 6,2,6);  f5Linea(6,2,6, 6,2,4);
    f5Linea(6,2,4, 4,2,6);
    // Y=4
    f5Linea(0,4,2, 0,4,4);  f5Linea(0,4,4, 2,4,6);
    f5Linea(2,4,6, 4,4,6);  f5Linea(4,4,6, 6,4,4);
    f5Linea(6,4,4, 6,4,2);  f5Linea(6,4,2, 0,4,2);
    // Y=6
    f5Linea(0,6,0, 0,6,2);  f5Linea(0,6,2, 2,6,2);
    f5Linea(2,6,2, 2,6,0);  f5Linea(2,6,0, 0,6,0); 

    f5Linea(4,6,0, 4,6,2);  f5Linea(4,6,2, 6,6,2);
    f5Linea(6,6,2, 6,6,0);  f5Linea(6,6,0, 4,6,0);



    // --- Verticales ---
    // X=0
    f5Linea(0,0,0, 0,6,0);  f5Linea(0,4,2, 0,6,2);
    f5Linea(0,2,4, 0,4,4);  f5Linea(0,0,6, 0,2,6);
    // X=2
    f5Linea(2,2,6, 2,4,6);
    // X=4
    f5Linea(4,2,6, 4,4,6);
    // X=6
    f5Linea(6,0,6, 6,2,6);  f5Linea(6,2,4, 6,4,4);
    f5Linea(6,4,2, 6,6,2);  f5Linea(6,0,0, 6,6,0);



    // --- Diagonales ---
    f5Linea(2,6,0, 3,4,0);  f5Linea(3,4,0, 4,6,0);
    f5Linea(3,4,0, 3,4,2);
    f5Linea(2,6,2, 3,4,2);  f5Linea(3,4,2, 4,6,2);

}
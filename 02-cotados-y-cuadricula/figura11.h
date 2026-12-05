#pragma once
#include <GL/freeglut.h>

// Figura 11 - Cotas divididas entre 10: X = [0..4.4], Y = [0..5.8], Z = [0..9.0]
//
//  Perfil en "C" (plano X-Y), extruido a lo largo de Z:
//    - Columna trasera: X = 0..2.0
//    - Base:            Y = 0..1.8
//    - Brazo superior:  Y = 4.5..5.8
//    - Abertura:        X = 2.0..4.4, Y = 1.8..4.5
//
//  Los DOS EXTREMOS (Z) son planos inclinados (esquinados):
//    - En la base (Y = 0) la pieza mide 90 de largo (Z = 0..9)
//    - En el techo (Y = 5.8) mide 50 (Z = 2..7)
//    -> cada extremo se retrae 2.0 a lo largo de los 5.8 de altura.
//
//  Muesca en el frente de la base: X = 3.4..4.4, Z = 3.2..6.4 (26 / 32 / 32)
//
// Vista por defecto: la esquina mas cercana es (4.4, 0, 9).

static const float F11_W  = 4.4f;   // profundidad total (X)
static const float F11_H  = 5.8f;   // altura total (Y)
static const float F11_L  = 9.0f;   // largo en la base (Z)
static const float F11_YB = 1.8f;   // tope de la base
static const float F11_YA = 4.5f;   // fondo del brazo
static const float F11_XC = 2.0f;   // grosor de la columna
static const float F11_XN = 3.4f;   // fondo de la muesca
static const float F11_N0 = 3.2f;   // inicio de la muesca (Z)
static const float F11_N1 = 6.4f;   // fin de la muesca (Z)
static const float F11_PEND = 2.0f / 5.8f; // retraccion en Z por unidad de altura

static float f11ZN(float y) { return F11_L - F11_PEND * y; } // extremo cercano
static float f11ZF(float y) { return F11_PEND * y; }         // extremo lejano

static void f11Quad(float x1, float y1, float z1, float x2, float y2, float z2,
                    float x3, float y3, float z3, float x4, float y4, float z4) {
    glBegin(GL_QUADS);
        glVertex3f(x1, y1, z1); glVertex3f(x2, y2, z2);
        glVertex3f(x3, y3, z3); glVertex3f(x4, y4, z4);
    glEnd();
}

static void f11Linea(float x1, float y1, float z1, float x2, float y2, float z2) {
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
}

void dibujarFigura11() {
    const float W = F11_W, H = F11_H, L = F11_L;
    const float YB = F11_YB, YA = F11_YA, XC = F11_XC, XN = F11_XN;
    const float N0 = F11_N0, N1 = F11_N1;

    // Extremos inclinados evaluados a cada nivel
    const float zn1 = f11ZN(YB), zn2 = f11ZN(YA), zn3 = f11ZN(H);
    const float zf1 = f11ZF(YB), zf2 = f11ZF(YA), zf3 = f11ZF(H);

    // ================= RELLENOS =================
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    // --- Planos horizontales ---
    // Techo (Y = 5.8)
    glColor3f(0.55f, 0.82f, 0.98f);
    f11Quad(0,H,zf3,  W,H,zf3,  W,H,zn3,  0,H,zn3);
    // Tope de la base (Y = 1.8), dividido alrededor de la muesca
    glColor3f(0.40f, 0.70f, 0.92f);
    f11Quad(XC,YB,zf1,  XN,YB,zf1,  XN,YB,zn1,  XC,YB,zn1);
    f11Quad(XN,YB,zf1,  W,YB,zf1,   W,YB,N0,    XN,YB,N0);
    f11Quad(XN,YB,N1,   W,YB,N1,    W,YB,zn1,   XN,YB,zn1);
    // Cara inferior del brazo (Y = 4.5)
    glColor3f(0.30f, 0.55f, 0.78f);
    f11Quad(XC,YA,zf2,  W,YA,zf2,  W,YA,zn2,  XC,YA,zn2);
    // Piso (Y = 0), dividido alrededor de la muesca
    glColor3f(0.24f, 0.26f, 0.32f);
    f11Quad(0,0,0,   W,0,0,   W,0,N0,  0,0,N0);
    f11Quad(0,0,N0,  XN,0,N0, XN,0,N1, 0,0,N1);
    f11Quad(0,0,N1,  W,0,N1,  W,0,L,   0,0,L);

    // --- Planos verticales ---
    // Cara trasera X = 0
    glColor3f(0.20f, 0.38f, 0.62f);
    f11Quad(0,0,0,  0,0,L,  0,H,zn3,  0,H,zf3);
    // Cara interior de la columna X = 2.0
    glColor3f(0.95f, 0.82f, 0.35f);
    f11Quad(XC,YB,zf1,  XC,YB,zn1,  XC,YA,zn2,  XC,YA,zf2);
    // Frente de la base y del brazo (X = 4.4)
    glColor3f(0.88f, 0.68f, 0.25f);
    // Frente de la base, tramo cercano (Z = 6.4 .. extremo)
    f11Quad(W,0,N1,  W,0,L,  W,YB,zn1,  W,YB,N1);
    // Frente de la base, tramo lejano (extremo .. Z = 3.2)
    f11Quad(W,0,0,   W,0,N0, W,YB,N0,    W,YB,zf1);
    // Frente del brazo
    f11Quad(W,YA,zf2,  W,YA,zn2,  W,H,zn3,  W,H,zf3);
    // Paredes internas de la muesca (X = 3.4, Z = 3.2 y Z = 6.4)
    glColor3f(0.85f, 0.45f, 0.25f);
    // Fondo de la muesca X = 3.4
    f11Quad(XN,0,N0,  XN,0,N1,  XN,YB,N1,  XN,YB,N0);
    // Paredes laterales de la muesca (Z = 3.2 y Z = 6.4)
    f11Quad(XN,0,N0,  W,0,N0,  W,YB,N0,  XN,YB,N0);
    f11Quad(XN,0,N1,  W,0,N1,  W,YB,N1,  XN,YB,N1);

    // --- Planos inclinados (extremos del perfil en C) ---
    glColor3f(0.68f, 0.52f, 0.88f);
    // Extremo cercano
    f11Quad(0,0,L,    W,0,L,    W,YB,zn1,  0,YB,zn1);   // base
    f11Quad(0,YB,zn1, XC,YB,zn1, XC,YA,zn2, 0,YA,zn2);  // columna
    f11Quad(0,YA,zn2, W,YA,zn2,  W,H,zn3,   0,H,zn3);   // brazo
    // Extremo lejano
    f11Quad(0,0,0,    W,0,0,    W,YB,zf1,  0,YB,zf1);   // base
    f11Quad(0,YB,zf1, XC,YB,zf1, XC,YA,zf2, 0,YA,zf2);  // columna
    f11Quad(0,YA,zf2, W,YA,zf2,  W,H,zf3,   0,H,zf3);   // brazo

    glDisable(GL_POLYGON_OFFSET_FILL);

    // ================= ARISTAS =================
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        // Contorno inferior (Y = 0)
        f11Linea(0,0,0, W,0,0);     f11Linea(W,0,0, W,0,N0);
        f11Linea(W,0,N0, XN,0,N0);  f11Linea(XN,0,N0, XN,0,N1);
        f11Linea(XN,0,N1, W,0,N1);  f11Linea(W,0,N1, W,0,L);
        f11Linea(W,0,L, 0,0,L);     f11Linea(0,0,L, 0,0,0);

        // Aristas del extremo cercano (inclinado)
        f11Linea(0,0,L, 0,H,zn3);
        f11Linea(W,0,L, W,YB,zn1);
        f11Linea(W,YB,zn1, XC,YB,zn1);
        f11Linea(XC,YB,zn1, XC,YA,zn2);
        f11Linea(XC,YA,zn2, W,YA,zn2);
        f11Linea(W,YA,zn2, W,H,zn3);
        f11Linea(W,H,zn3, 0,H,zn3);

        // Aristas del extremo lejano (inclinado)
        f11Linea(0,0,0, 0,H,zf3);
        f11Linea(W,0,0, W,YB,zf1);
        f11Linea(W,YB,zf1, XC,YB,zf1);
        f11Linea(XC,YB,zf1, XC,YA,zf2);
        f11Linea(XC,YA,zf2, W,YA,zf2);
        f11Linea(W,YA,zf2, W,H,zf3);
        f11Linea(W,H,zf3, 0,H,zf3);

        // Techo
        f11Linea(0,H,zf3, 0,H,zn3);
        f11Linea(W,H,zf3, W,H,zn3);

        // Brazo: frente y cara inferior
        f11Linea(W,YA,zf2, W,YA,zn2);
        f11Linea(XC,YA,zf2, XC,YA,zn2);

        // Base: contorno del tope (Y = 1.8) con la muesca
        f11Linea(XC,YB,zf1, XC,YB,zn1);
        f11Linea(W,YB,zf1, W,YB,N0);
        f11Linea(W,YB,N0, XN,YB,N0);
        f11Linea(XN,YB,N0, XN,YB,N1);
        f11Linea(XN,YB,N1, W,YB,N1);
        f11Linea(W,YB,N1, W,YB,zn1);

        // Verticales de la muesca
        f11Linea(W,0,N0, W,YB,N0);
        f11Linea(XN,0,N0, XN,YB,N0);
        f11Linea(XN,0,N1, XN,YB,N1);
        f11Linea(W,0,N1, W,YB,N1);
    glEnd();
    glLineWidth(1.0f);
}
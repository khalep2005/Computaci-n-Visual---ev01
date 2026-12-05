#pragma once
#include <GL/freeglut.h>

// Figura 12 - Cotas divididas entre 10: X=[0..8.7], Y=[0..4.6], Z=[0..4.8]
//
// Rampa: de (X=0, Y=1.5) a (X=4.0, Y=4.6), techo plano hasta X=8.7
// Ranura (tallo de la T): X=[2.8..8.7], Z=[2.0..2.8], profundidad 1.5 (Y=3.1..4.6)
//
// TUNEL EN "T INVERTIDA" (recorre toda la pieza a lo largo de X hasta la pared X=8.7):
//   - Base ancha (28 x 8):  Z=[1.0..3.8], Y=[2.3..3.1]
//   - Tallo (8 x 15):       Z=[2.0..2.8], Y=[3.1..4.6]   -> es la ranura superior
//   La boca del tunel aparece sobre la rampa entre X=1.03 y X=2.06 (el "cuadrado").

static void f12Quad(float x1, float y1, float z1, float x2, float y2, float z2,
                    float x3, float y3, float z3, float x4, float y4, float z4) {
    glVertex3f(x1, y1, z1); glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3); glVertex3f(x4, y4, z4);
}

void dibujarFigura12() {
    // --- Parametros del tunel ---
    const float zT0 = 1.0f, zT1 = 3.8f;      // ancho 28 centrado en Z = 2.4
    const float yT0 = 2.3f;                  // piso del agujero
    const float yT1 = 3.55f;                 // techo del agujero elevado hasta donde marcaste en rojo (X = 3.2)
    const float pend = (4.6f - 1.5f) / 4.0f; // pendiente de la rampa = 0.775
    const float xF = (yT0 - 1.5f) / pend;    // donde la rampa corta el piso (1.032)
    const float xC = (yT1 - 1.5f) / pend;    // donde la rampa corta el borde superior del agujero (3.20)

    // =====================================================
    // 1. BASE, FRENTE, TRASERA E IZQUIERDA
    // =====================================================
    glBegin(GL_QUADS);
        // Base Y = 0
        glColor3f(0.20f, 0.22f, 0.26f);
        f12Quad(0,0,0,  8.7f,0,0,  8.7f,0,4.8f,  0,0,4.8f);

        // Cara frontal (Z = 4.8)
        glColor3f(0.24f, 0.48f, 0.78f);
        f12Quad(0,0,4.8f,  8.7f,0,4.8f,  8.7f,1.5f,4.8f,  0,1.5f,4.8f);
        f12Quad(0,1.5f,4.8f,  8.7f,1.5f,4.8f,  8.7f,4.6f,4.8f,  4.0f,4.6f,4.8f);

        // Cara trasera (Z = 0)
        glColor3f(0.20f, 0.40f, 0.68f);
        f12Quad(0,0,0,  8.7f,0,0,  8.7f,1.5f,0,  0,1.5f,0);
        f12Quad(0,1.5f,0,  8.7f,1.5f,0,  8.7f,4.6f,0,  4.0f,4.6f,0);

        // Izquierda (X = 0)
        glColor3f(0.18f, 0.36f, 0.62f);
        f12Quad(0,0,0,  0,0,4.8f,  0,1.5f,4.8f,  0,1.5f,0);
    glEnd();

    // =====================================================
    // 2. CARA DERECHA / PARED TRASERA (X = 8.7) CON LA "T INVERTIDA" AMPLIA ABIERTA
    // =====================================================
    glBegin(GL_QUADS);
        glColor3f(0.28f, 0.52f, 0.82f);
        // Franja inferior (Y = 0..2.3), completa
        f12Quad(8.7f,0,0,     8.7f,0,4.8f,     8.7f,yT0,4.8f,   8.7f,yT0,0);
        // Franjas laterales de la base ancha del tunel (Y = 2.3..3.98)
        f12Quad(8.7f,yT0,0,   8.7f,yT0,zT0,    8.7f,yT1,zT0,    8.7f,yT1,0);
        f12Quad(8.7f,yT0,zT1, 8.7f,yT0,4.8f,   8.7f,yT1,4.8f,   8.7f,yT1,zT1);
        // Columnas superiores a cada lado del tallo (Y = 3.98..4.6)
        f12Quad(8.7f,yT1,0,   8.7f,yT1,2.0f,   8.7f,4.6f,2.0f,  8.7f,4.6f,0);
        f12Quad(8.7f,yT1,2.8f,8.7f,yT1,4.8f,   8.7f,4.6f,4.8f,  8.7f,4.6f,2.8f);
    glEnd();

    // =====================================================
    // 3. RAMPA INCLINADA Y TECHOS (agujero grande hasta X = 3.20)
    // =====================================================
    glBegin(GL_QUADS);
        glColor3f(0.45f, 0.72f, 0.95f);
        // Antes de la boca (X = 0..xF), todo el ancho
        f12Quad(0,1.5f,0,      0,1.5f,4.8f,     xF,yT0,4.8f,    xF,yT0,0);
        // Junto a la boca grande (X = xF..3.20), a los lados del agujero
        f12Quad(xF,yT0,0,      xF,yT0,zT0,      xC,yT1,zT0,     xC,yT1,0);
        f12Quad(xF,yT0,zT1,    xF,yT0,4.8f,     xC,yT1,4.8f,    xC,yT1,zT1);
        // Tramos superiores de la rampa (X = 3.20..4.0), a cada lado de la ranura central
        f12Quad(xC,yT1,0,      xC,yT1,2.0f,     4.0f,4.6f,2.0f,  4.0f,4.6f,0);
        f12Quad(xC,yT1,2.8f,   xC,yT1,4.8f,     4.0f,4.6f,4.8f,  4.0f,4.6f,2.8f);

        // Techos planos superiores (Y = 4.6)
        glColor3f(0.60f, 0.82f, 0.98f);
        f12Quad(4.0f,4.6f,0,     4.0f,4.6f,2.0f,   8.7f,4.6f,2.0f,  8.7f,4.6f,0);
        f12Quad(4.0f,4.6f,2.8f,  4.0f,4.6f,4.8f,   8.7f,4.6f,4.8f,  8.7f,4.6f,2.8f);
    glEnd();

    // =====================================================
    // 4. RANURA SUPERIOR (tallo de la T): paredes laterales desde X = 3.20
    // =====================================================
    glBegin(GL_QUADS);
        glColor3f(0.85f, 0.42f, 0.22f);
        // Paredes laterales inclinadas (X = 3.20..4.0)
        f12Quad(xC,yT1,2.0f,   4.0f,yT1,2.0f,   4.0f,4.6f,2.0f,  xC,yT1,2.0f);
        f12Quad(xC,yT1,2.8f,   4.0f,yT1,2.8f,   4.0f,4.6f,2.8f,  xC,yT1,2.8f);
        // Paredes laterales rectas (X = 4.0..8.7)
        f12Quad(4.0f,yT1,2.0f,  8.7f,yT1,2.0f,   8.7f,4.6f,2.0f,  4.0f,4.6f,2.0f);
        f12Quad(4.0f,yT1,2.8f,  8.7f,yT1,2.8f,   8.7f,4.6f,2.8f,  4.0f,4.6f,2.8f);
    glEnd();

    // =====================================================
    // 5. TUNEL (base ancha de la T): piso, paredes y techo (hasta la pared trasera X = 8.7)
    // =====================================================
    glBegin(GL_QUADS);
        // Piso (Y = 2.3)
        glColor3f(0.92f, 0.65f, 0.25f);
        f12Quad(xF,yT0,zT0,  8.7f,yT0,zT0,  8.7f,yT0,zT1,  xF,yT0,zT1);

        // Paredes laterales del tunel (Z = 1.0 y Z = 3.8)
        glColor3f(0.85f, 0.42f, 0.22f);
        f12Quad(xF,yT0,zT0,  8.7f,yT0,zT0,  8.7f,yT1,zT0,  xC,yT1,zT0);
        f12Quad(xF,yT0,zT1,  8.7f,yT0,zT1,  8.7f,yT1,zT1,  xC,yT1,zT1);

        // Techo interior del tunel (Y = 3.98): desde X = 3.20 hasta la pared trasera X = 8.7
        glColor3f(0.65f, 0.24f, 0.16f);
        f12Quad(xC,yT1,zT0,  8.7f,yT1,zT0,  8.7f,yT1,2.0f,  xC,yT1,2.0f);
        f12Quad(xC,yT1,2.8f, 8.7f,yT1,2.8f,  8.7f,yT1,zT1,   xC,yT1,zT1);
    glEnd();
}
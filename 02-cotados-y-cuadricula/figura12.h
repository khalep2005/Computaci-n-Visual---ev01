#pragma once
#include <GL/freeglut.h>

void dibujarFigura12() {
    // Cotas divididas entre 10: X=[0..8.7], Y=[0..4.6], Z=[0..4.8]
    // Ranura central: X=[2.8..8.7], Y=[3.1..4.6], Z=[2.0..2.8]
    // 1. BASE (Y = 0), FRENTE (Z = 4.8) Y TRASERA (Z = 0)
    glBegin(GL_QUADS);
        // Base Y = 0
        glColor3f(0.25f, 0.25f, 0.3f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(8.7f, 0.0f, 0.0f); glVertex3f(8.7f, 0.0f, 4.8f); glVertex3f(0.0f, 0.0f, 4.8f);

        // Cara Frontal (Z = 4.8) - dividida en rectángulo inferior + trapecio superior
        glColor3f(0.85f, 0.35f, 0.35f);
        glVertex3f(0.0f, 0.0f, 4.8f); glVertex3f(8.7f, 0.0f, 4.8f); glVertex3f(8.7f, 1.5f, 4.8f); glVertex3f(0.0f, 1.5f, 4.8f);
        glVertex3f(0.0f, 1.5f, 4.8f); glVertex3f(8.7f, 1.5f, 4.8f); glVertex3f(8.7f, 4.6f, 4.8f); glVertex3f(4.0f, 4.6f, 4.8f);

        // Cara Trasera (Z = 0)
        glColor3f(0.75f, 0.28f, 0.28f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(8.7f, 0.0f, 0.0f); glVertex3f(8.7f, 1.5f, 0.0f); glVertex3f(0.0f, 1.5f, 0.0f);
        glVertex3f(0.0f, 1.5f, 0.0f); glVertex3f(8.7f, 1.5f, 0.0f); glVertex3f(8.7f, 4.6f, 0.0f); glVertex3f(4.0f, 4.6f, 0.0f);
    glEnd();

    // 2. CARA IZQUIERDA (X = 0) Y CARA DERECHA CON RANURA (X = 8.7)
    glBegin(GL_QUADS);
        // Izquierda (X = 0, altura 1.5)
        glColor3f(0.7f, 0.25f, 0.25f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 4.8f); glVertex3f(0.0f, 1.5f, 4.8f); glVertex3f(0.0f, 1.5f, 0.0f);

        // Derecha (X = 8.7)
        glColor3f(0.65f, 0.22f, 0.22f);
        // Bloque inferior completo hasta Y = 3.1
        glVertex3f(8.7f, 0.0f, 0.0f); glVertex3f(8.7f, 0.0f, 4.8f); glVertex3f(8.7f, 3.1f, 4.8f); glVertex3f(8.7f, 3.1f, 0.0f);
        // Columna trasera superior (Z = 0..2.0, Y = 3.1..4.6)
        glVertex3f(8.7f, 3.1f, 0.0f); glVertex3f(8.7f, 3.1f, 2.0f); glVertex3f(8.7f, 4.6f, 2.0f); glVertex3f(8.7f, 4.6f, 0.0f);
        // Columna delantera superior (Z = 2.8..4.8, Y = 3.1..4.6)
        glVertex3f(8.7f, 3.1f, 2.8f); glVertex3f(8.7f, 3.1f, 4.8f); glVertex3f(8.7f, 4.6f, 4.8f); glVertex3f(8.7f, 4.6f, 2.8f);
    glEnd();

    // 3. RAMPA INCLINADA Y TECHOS SUPERIORES (Y = 4.6)
    // Altura de la rampa en X = 2.8: y = 1.5 + (2.8 / 4.0) * (4.6 - 1.5) = 3.67
    glBegin(GL_QUADS);
        glColor3f(0.95f, 0.55f, 0.35f);
        // Tramo inferior continuo de la rampa (X = 0..2.8)
        glVertex3f(0.0f, 1.5f, 0.0f); glVertex3f(0.0f, 1.5f, 4.8f); glVertex3f(2.8f, 3.67f, 4.8f); glVertex3f(2.8f, 3.67f, 0.0f);

        // Tramo superior izquierdo de la rampa (X = 2.8..4.0, Z = 0..2.0)
        glVertex3f(2.8f, 3.67f, 0.0f); glVertex3f(2.8f, 3.67f, 2.0f); glVertex3f(4.0f, 4.6f, 2.0f); glVertex3f(4.0f, 4.6f, 0.0f);
        // Tramo superior derecho de la rampa (X = 2.8..4.0, Z = 2.8..4.8)
        glVertex3f(2.8f, 3.67f, 2.8f); glVertex3f(2.8f, 3.67f, 4.8f); glVertex3f(4.0f, 4.6f, 4.8f); glVertex3f(4.0f, 4.6f, 2.8f);

        // Techos planos superiores (X = 4.0..8.7, Y = 4.6)
        glColor3f(0.98f, 0.7f, 0.45f);
        glVertex3f(4.0f, 4.6f, 0.0f); glVertex3f(4.0f, 4.6f, 2.0f); glVertex3f(8.7f, 4.6f, 2.0f); glVertex3f(8.7f, 4.6f, 0.0f);
        glVertex3f(4.0f, 4.6f, 2.8f); glVertex3f(4.0f, 4.6f, 4.8f); glVertex3f(8.7f, 4.6f, 4.8f); glVertex3f(8.7f, 4.6f, 2.8f);
    glEnd();

    // 4. INTERIOR DE LA RANURA CENTRAL (X = 2.8..8.7, Z = 2.0..2.8)
    glBegin(GL_QUADS);
        // Piso de la ranura (Y = 3.1)
        glColor3f(0.8f, 0.45f, 0.25f);
        glVertex3f(2.8f, 3.1f, 2.0f); glVertex3f(2.8f, 3.1f, 2.8f); glVertex3f(8.7f, 3.1f, 2.8f); glVertex3f(8.7f, 3.1f, 2.0f);

        // Pared vertical de inicio de ranura (X = 2.8, Y = 3.1..3.67)
        glColor3f(0.6f, 0.2f, 0.2f);
        glVertex3f(2.8f, 3.1f, 2.0f); glVertex3f(2.8f, 3.1f, 2.8f); glVertex3f(2.8f, 3.67f, 2.8f); glVertex3f(2.8f, 3.67f, 2.0f);

        // Paredes laterales internas de la ranura (tramo inclinado X = 2.8..4.0)
        glVertex3f(2.8f, 3.1f, 2.0f); glVertex3f(4.0f, 3.1f, 2.0f); glVertex3f(4.0f, 4.6f, 2.0f); glVertex3f(2.8f, 3.67f, 2.0f);
        glVertex3f(2.8f, 3.1f, 2.8f); glVertex3f(4.0f, 3.1f, 2.8f); glVertex3f(4.0f, 4.6f, 2.8f); glVertex3f(2.8f, 3.67f, 2.8f);

        // Paredes laterales internas de la ranura (tramo recto X = 4.0..8.7)
        glVertex3f(4.0f, 3.1f, 2.0f); glVertex3f(8.7f, 3.1f, 2.0f); glVertex3f(8.7f, 4.6f, 2.0f); glVertex3f(4.0f, 4.6f, 2.0f);
        glVertex3f(4.0f, 3.1f, 2.8f); glVertex3f(8.7f, 3.1f, 2.8f); glVertex3f(8.7f, 4.6f, 2.8f); glVertex3f(4.0f, 4.6f, 2.8f);
    glEnd();
}

#pragma once
#include <GL/freeglut.h>

void dibujarFigura11() {
    // Cotas divididas entre 10: X=[0..9.0], Y=[0..5.8], Z=[0..4.4]
    // 1. BASE CON RECORTES (Y = 0 y Y = 1.8)
    glBegin(GL_QUADS);
        // Piso Y = 0
        glColor3f(0.25f, 0.25f, 0.3f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(9.0f, 0.0f, 0.0f); glVertex3f(9.0f, 0.0f, 3.4f); glVertex3f(0.0f, 0.0f, 3.4f);
        glVertex3f(0.0f, 0.0f, 3.4f); glVertex3f(2.6f, 0.0f, 3.4f); glVertex3f(2.6f, 0.0f, 4.4f); glVertex3f(0.0f, 0.0f, 4.4f);
        glVertex3f(5.8f, 0.0f, 3.4f); glVertex3f(9.0f, 0.0f, 3.4f); glVertex3f(9.0f, 0.0f, 4.4f); glVertex3f(5.8f, 0.0f, 4.4f);

        // Cara superior de la base Y = 1.8
        glColor3f(0.3f, 0.7f, 0.5f);
        glVertex3f(2.0f, 1.8f, 0.0f); glVertex3f(9.0f, 1.8f, 0.0f); glVertex3f(9.0f, 1.8f, 3.4f); glVertex3f(2.0f, 1.8f, 3.4f);
        glVertex3f(2.0f, 1.8f, 3.4f); glVertex3f(2.6f, 1.8f, 3.4f); glVertex3f(2.6f, 1.8f, 4.4f); glVertex3f(2.0f, 1.8f, 4.4f);
        glVertex3f(5.8f, 1.8f, 3.4f); glVertex3f(9.0f, 1.8f, 3.4f); glVertex3f(9.0f, 1.8f, 4.4f); glVertex3f(5.8f, 1.8f, 4.4f);
    glEnd();

    // 2. PAREDES VERTICALES DE LA BASE (Y de 0 a 1.8)
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.55f, 0.4f);
        // Frente izquierdo (Z = 4.4)
        glVertex3f(0.0f, 0.0f, 4.4f); glVertex3f(2.6f, 0.0f, 4.4f); glVertex3f(2.6f, 1.8f, 4.4f); glVertex3f(0.0f, 1.8f, 4.4f);
        // Frente derecho (Z = 4.4)
        glVertex3f(5.8f, 0.0f, 4.4f); glVertex3f(9.0f, 0.0f, 4.4f); glVertex3f(9.0f, 1.8f, 4.4f); glVertex3f(5.8f, 1.8f, 4.4f);
        // Fondo del hueco central (Z = 3.4)
        glColor3f(0.15f, 0.45f, 0.35f);
        glVertex3f(2.6f, 0.0f, 3.4f); glVertex3f(5.8f, 0.0f, 3.4f); glVertex3f(5.8f, 1.8f, 3.4f); glVertex3f(2.6f, 1.8f, 3.4f);
        // Laterales internos del hueco central
        glVertex3f(2.6f, 0.0f, 3.4f); glVertex3f(2.6f, 0.0f, 4.4f); glVertex3f(2.6f, 1.8f, 4.4f); glVertex3f(2.6f, 1.8f, 3.4f);
        glVertex3f(5.8f, 0.0f, 3.4f); glVertex3f(5.8f, 0.0f, 4.4f); glVertex3f(5.8f, 1.8f, 4.4f); glVertex3f(5.8f, 1.8f, 3.4f);
        // Lateral derecha de la base (X = 9.0)
        glVertex3f(9.0f, 0.0f, 0.0f); glVertex3f(9.0f, 0.0f, 4.4f); glVertex3f(9.0f, 1.8f, 4.4f); glVertex3f(9.0f, 1.8f, 0.0f);
    glEnd();

    // 3. COLUMNA IZQUIERDA (X = 0..2.0, Y = 0..5.8, Z = 0..4.4) y VOLADIZO SUPERIOR (X = 2.0..5.0, Y = 4.5..5.8)
    glBegin(GL_QUADS);
        // Cara izquierda completa (X = 0)
        glColor3f(0.2f, 0.5f, 0.4f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(0.0f, 0.0f, 4.4f); glVertex3f(0.0f, 5.8f, 4.4f); glVertex3f(0.0f, 5.8f, 0.0f);

        // Cara trasera completa (Z = 0)
        glColor3f(0.18f, 0.48f, 0.38f);
        glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(9.0f, 0.0f, 0.0f); glVertex3f(9.0f, 1.8f, 0.0f); glVertex3f(0.0f, 1.8f, 0.0f);
        glVertex3f(0.0f, 1.8f, 0.0f); glVertex3f(2.0f, 1.8f, 0.0f); glVertex3f(2.0f, 5.8f, 0.0f); glVertex3f(0.0f, 5.8f, 0.0f);
        glVertex3f(2.0f, 4.5f, 0.0f); glVertex3f(5.0f, 4.5f, 0.0f); glVertex3f(5.0f, 5.8f, 0.0f); glVertex3f(2.0f, 5.8f, 0.0f);

        // Cara frontal superior en forma de C (Z = 4.4)
        glColor3f(0.25f, 0.65f, 0.48f);
        glVertex3f(0.0f, 1.8f, 4.4f); glVertex3f(2.0f, 1.8f, 4.4f); glVertex3f(2.0f, 5.8f, 4.4f); glVertex3f(0.0f, 5.8f, 4.4f);
        glVertex3f(2.0f, 4.5f, 4.4f); glVertex3f(5.0f, 4.5f, 4.4f); glVertex3f(5.0f, 5.8f, 4.4f); glVertex3f(2.0f, 5.8f, 4.4f);

        // Techo superior (Y = 5.8)
        glColor3f(0.4f, 0.85f, 0.65f);
        glVertex3f(0.0f, 5.8f, 0.0f); glVertex3f(5.0f, 5.8f, 0.0f); glVertex3f(5.0f, 5.8f, 4.4f); glVertex3f(0.0f, 5.8f, 4.4f);

        // Caras internas de la C (X = 2.0, Y = 4.5, y punta X = 5.0)
        glColor3f(0.15f, 0.4f, 0.3f);
        glVertex3f(2.0f, 1.8f, 0.0f); glVertex3f(2.0f, 1.8f, 4.4f); glVertex3f(2.0f, 4.5f, 4.4f); glVertex3f(2.0f, 4.5f, 0.0f);
        glVertex3f(2.0f, 4.5f, 0.0f); glVertex3f(5.0f, 4.5f, 0.0f); glVertex3f(5.0f, 4.5f, 4.4f); glVertex3f(2.0f, 4.5f, 4.4f);
        glVertex3f(5.0f, 4.5f, 0.0f); glVertex3f(5.0f, 4.5f, 4.4f); glVertex3f(5.0f, 5.8f, 4.4f); glVertex3f(5.0f, 5.8f, 0.0f);
    glEnd();
}

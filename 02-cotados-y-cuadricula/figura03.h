#pragma once
#include <GL/freeglut.h>

void dibujarFigura3() {
    // Dimensiones de cuadrícula: X=[0..6], Y=[0..3], Z=[0..4]
    // 1. BASE INFERIOR (Y = 0)
    glBegin(GL_QUADS);
        glColor3f(0.3f, 0.3f, 0.35f);
        glVertex3f(0, 0, 0); glVertex3f(6, 0, 0); glVertex3f(6, 0, 4); glVertex3f(0, 0, 4);
    glEnd();

    // 2. CARA TRASERA (Z = 0) Y CARA IZQUIERDA (X = 0)
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.5f, 0.8f); // Z = 0
        glVertex3f(0, 0, 0); glVertex3f(6, 0, 0); glVertex3f(6, 3, 0); glVertex3f(0, 3, 0);

        glColor3f(0.15f, 0.4f, 0.7f); // X = 0
        glVertex3f(0, 0, 0); glVertex3f(0, 0, 4); glVertex3f(0, 3, 4); glVertex3f(0, 3, 0);
    glEnd();

    // 3. PARED FRONTAL (Z = 4) Y LATERAL DERECHA (X = 6)
    glBegin(GL_QUADS);
        glColor3f(0.25f, 0.6f, 0.85f); // Z = 4 izquierda
        glVertex3f(0, 0, 4); glVertex3f(2, 0, 4); glVertex3f(2, 3, 4); glVertex3f(0, 3, 4);
        // Z = 4 tramo bajo central
        glVertex3f(2, 0, 4); glVertex3f(4, 0, 4); glVertex3f(4, 1, 4); glVertex3f(2, 1, 4);
        // Z = 4 derecha
        glVertex3f(4, 0, 4); glVertex3f(6, 0, 4); glVertex3f(6, 3, 4); glVertex3f(4, 3, 4);

        glColor3f(0.18f, 0.45f, 0.75f); // X = 6 derecha
        glVertex3f(6, 0, 0); glVertex3f(6, 0, 4); glVertex3f(6, 3, 4); glVertex3f(6, 3, 0);
    glEnd();

    // 4. TECHOS PLANOS SUPERIORES (Y = 3)
    glBegin(GL_QUADS);
        glColor3f(0.4f, 0.75f, 0.95f);
        // Techo trasero izquierdo
        glVertex3f(0, 3, 0); glVertex3f(2, 3, 0); glVertex3f(2, 3, 4); glVertex3f(0, 3, 4);
        // Techo derecho delantero y trasero
        glVertex3f(4, 3, 0); glVertex3f(6, 3, 0); glVertex3f(6, 3, 1); glVertex3f(4, 3, 1);
        glVertex3f(4, 3, 3); glVertex3f(6, 3, 3); glVertex3f(6, 3, 4); glVertex3f(4, 3, 4);
    glEnd();

    // 5. PISO DE LA RANURA CENTRAL (Y = 1)
    glBegin(GL_QUADS);
        glColor3f(0.35f, 0.65f, 0.85f);
        glVertex3f(2, 1, 2); glVertex3f(4, 1, 2); glVertex3f(4, 1, 4); glVertex3f(2, 1, 4);
        glVertex3f(4, 1, 1); glVertex3f(5, 1, 1); glVertex3f(5, 1, 3); glVertex3f(4, 1, 3);
    glEnd();

    // 6. RAMPAS INCLINADAS SUPERIORES (NARANJA)
    glBegin(GL_TRIANGLES);
        glColor3f(0.95f, 0.6f, 0.2f); // Rampa triangular izquierda hacia (4,1,2)
        glVertex3f(2, 3, 0); glVertex3f(2, 3, 2); glVertex3f(4, 1, 2);
        glColor3f(0.9f, 0.5f, 0.15f); // Rampa triangular trasera
        glVertex3f(2, 3, 0); glVertex3f(6, 3, 0); glVertex3f(4, 1, 2);
        glColor3f(0.85f, 0.45f, 0.1f); // Rampa triangular derecha
        glVertex3f(6, 3, 0); glVertex3f(6, 3, 1); glVertex3f(4, 1, 2);
        glVertex3f(6, 3, 1); glVertex3f(5, 1, 1); glVertex3f(4, 1, 2);
    glEnd();

    glBegin(GL_QUADS);
        // Rampa inclinada del extremo derecho (X=5..6, Y=1..3, Z=1..3)
        glColor3f(0.95f, 0.65f, 0.25f);
        glVertex3f(5, 1, 1); glVertex3f(6, 3, 1); glVertex3f(6, 3, 3); glVertex3f(5, 1, 3);
    glEnd();

    // 7. PAREDES INTERNAS DEL CANAL CENTRAL (SIN ALETAS SOBRANTES)
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.45f, 0.65f);
        // Pared izquierda del canal frontal (X = 2, Z = 2..4)
        glVertex3f(2, 1, 2); glVertex3f(2, 3, 2); glVertex3f(2, 3, 4); glVertex3f(2, 1, 4);
        // Pared derecha del canal frontal (X = 4, Z = 3..4)
        glVertex3f(4, 1, 3); glVertex3f(4, 3, 3); glVertex3f(4, 3, 4); glVertex3f(4, 1, 4);
        // Paredes laterales del canal derecho (Z = 3 y Z = 1)
        glVertex3f(4, 1, 3); glVertex3f(5, 1, 3); glVertex3f(6, 3, 3); glVertex3f(4, 3, 3);
        glVertex3f(4, 1, 1); glVertex3f(5, 1, 1); glVertex3f(6, 3, 1); glVertex3f(4, 3, 1);
    glEnd();

    // Único triángulo necesario para tapar el hueco frontal debajo de la rampa (en Z = 2)
    glBegin(GL_TRIANGLES);
        glColor3f(0.18f, 0.42f, 0.62f);
        glVertex3f(2, 1, 2);
        glVertex3f(4, 1, 2);
        glVertex3f(2, 3, 2);
    glEnd();
}

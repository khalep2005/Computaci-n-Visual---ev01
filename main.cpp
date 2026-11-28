#include <windows.h>
#include <GL/freeglut.h>

// Inclusión modular de las 12 figuras por categoría geométrica
#include "01-cotados/figura01.h"
#include "01-cotados/figura02.h"
#include "01-cotados/figura10.h"

#include "02-cotados-y-cuadricula/figura03.h"
#include "02-cotados-y-cuadricula/figura11.h"
#include "02-cotados-y-cuadricula/figura12.h"

#include "03-cuadricula-simetrica/figura04.h"
#include "03-cuadricula-simetrica/figura06.h"
#include "03-cuadricula-simetrica/figura08.h"

#include "04-cuadricula-escalonada/figura05.h"
#include "04-cuadricula-escalonada/figura07.h"
#include "04-cuadricula-escalonada/figura09.h"

// Variables de control de cámara y selector
float anguloX = 25.0f;
float anguloY = -35.0f;
float zoomZ = -14.0f;
float panX = -1.5f;
float panY = -2.0f;

int botonActivo = -1;
int ultimoMouseX = 0;
int ultimoMouseY = 0;
int figuraActual = 1;

void dibujarEjesLocales(float longitud = 6.0f) {
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        // Eje X - Rojo
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(longitud, 0.0f, 0.0f);

        // Eje Y - Verde
        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, longitud, 0.0f);

        // Eje Z - Azul
        glColor3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, longitud);
    glEnd();
    glLineWidth(1.0f);
}

// ==========================================
// CONFIGURACIÓN OPENGL Y CALLBACKS
// ==========================================
void initGL() {
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDisable(GL_CULL_FACE);
    glDisable(GL_LIGHTING);
    glShadeModel(GL_FLAT);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Posicionar cámara y aplicar rotación interactiva
    glTranslatef(panX, panY, zoomZ);
    glRotatef(anguloX, 1.0f, 0.0f, 0.0f);
    glRotatef(anguloY, 0.0f, 1.0f, 0.0f);

    // Dibujar origen y ejes locales
    dibujarEjesLocales(6.5f);

    // Renderizar figura seleccionada
    switch (figuraActual) {
        case 1:  dibujarFigura1(); break;
        case 2:  dibujarFigura2(); break;
        case 3:  dibujarFigura3(); break;
        case 4:  dibujarFigura4(); break;
        case 5:  dibujarFigura5(); break;
        case 6:  dibujarFigura6(); break;
        case 7:  dibujarFigura7(); break;
        case 8:  dibujarFigura8(); break;
        case 9:  dibujarFigura9(); break;
        case 10: dibujarFigura10(); break;
        case 11: dibujarFigura11(); break;
        case 12: dibujarFigura12(); break;
    }

    glutSwapBuffers();
}

void reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    GLfloat aspect = (GLfloat)width / (GLfloat)height;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 0.1f, 100.0f);
}

void teclasEspeciales(int key, int x, int y) {
    if (key == GLUT_KEY_UP)    anguloX -= 5.0f;
    if (key == GLUT_KEY_DOWN)  anguloX += 5.0f;
    if (key == GLUT_KEY_LEFT)  anguloY -= 5.0f;
    if (key == GLUT_KEY_RIGHT) anguloY += 5.0f;
    glutPostRedisplay();
}

void tecladoNormal(unsigned char key, int x, int y) {
    if (key >= '1' && key <= '9') figuraActual = key - '0';
    else if (key == '0') figuraActual = 10;
    else if (key == '-') figuraActual = 11;
    else if (key == '=') figuraActual = 12;
    else if (key == 'w' || key == 'W') zoomZ += 1.0f; // Acercar
    else if (key == 's' || key == 'S') zoomZ -= 1.0f; // Alejar
    else if (key == 'r' || key == 'R') {
        anguloX = 25.0f;
        anguloY = -35.0f;
        zoomZ = -14.0f;
        panX = -1.5f;
        panY = -2.0f;
    }
    glutPostRedisplay();
}

void controlMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON || button == GLUT_RIGHT_BUTTON) {
        if (state == GLUT_DOWN) {
            botonActivo = button;
            ultimoMouseX = x;
            ultimoMouseY = y;
        } else {
            botonActivo = -1;
        }
    }
    // Respaldo de rueda para sistemas X11
    if (state == GLUT_DOWN) {
        if (button == 3) { zoomZ += 1.0f; glutPostRedisplay(); }
        if (button == 4) { zoomZ -= 1.0f; glutPostRedisplay(); }
    }
}

void moverMouse(int x, int y) {
    if (botonActivo == -1) return;

    int dx = x - ultimoMouseX;
    int dy = y - ultimoMouseY;

    if (botonActivo == GLUT_LEFT_BUTTON) {
        // Clic izquierdo: desplazar (pan) la escena
        panX += dx * 0.02f;
        panY -= dy * 0.02f;
    } else if (botonActivo == GLUT_RIGHT_BUTTON) {
        // Clic derecho: rotar sobre los ejes X e Y
        anguloY += dx * 0.5f;
        anguloX += dy * 0.5f;
    }

    ultimoMouseX = x;
    ultimoMouseY = y;
    glutPostRedisplay();
}

void ruedaMouse(int wheel, int direction, int x, int y) {
    if (direction > 0) zoomZ += 1.0f; // Rueda hacia adelante: acercar
    else               zoomZ -= 1.0f; // Rueda hacia atrás: alejar
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("EC01 OpenGL | Izq: Mover | Der: Rotar | Rueda: Zoom | R: Reset");
    
    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(teclasEspeciales);
    glutKeyboardFunc(tecladoNormal);
    glutMouseFunc(controlMouse);
    glutMotionFunc(moverMouse);
    glutMouseWheelFunc(ruedaMouse);
    glutMainLoop();
    return 0;
}
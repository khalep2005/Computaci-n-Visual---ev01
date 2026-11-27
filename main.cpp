#include <windows.h>
#include <GL/glut.h>

// Variables de control de cámara y selector
float anguloX = 25.0f;
float anguloY = -35.0f;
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
// ESPACIO PARA LAS FUNCIONES DE CADA INTEGRANTE
// ==========================================
void dibujarFigura1() {
    // Integrante 1: Ejemplo cubo de prueba (reemplazar por vértices de Fig. 1)
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.6f, 0.9f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(2.0f, 0.0f, 0.0f);
        glVertex3f(2.0f, 2.0f, 0.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
    glEnd();
}

void dibujarFigura2() { /* Integrante 1 */ }
void dibujarFigura3() { /* Integrante 2 */ }
void dibujarFigura4() { /* Integrante 3 */ }
void dibujarFigura5() { /* Integrante 4 */ }
void dibujarFigura6() { /* Integrante 3 */ }
void dibujarFigura7() { /* Integrante 4 */ }
void dibujarFigura8() { /* Integrante 3 */ }
void dibujarFigura9() { /* Integrante 4 */ }
void dibujarFigura10() { /* Integrante 1 */ }
void dibujarFigura11() { /* Integrante 2 */ }
void dibujarFigura12() { /* Integrante 2 */ }

// ==========================================
// CONFIGURACIÓN OPENGL Y CALLBACKS
// ==========================================
void initGL() {
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Posicionar cámara y aplicar rotación interactiva
    glTranslatef(-1.5f, -2.0f, -14.0f);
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
    else if (key == 'r' || key == 'R') { anguloX = 25.0f; anguloY = -35.0f; } // Reset vista
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("EC01 - Modelado 3D OpenGL (Teclas 1-9, 0, -, = | Flechas rotar)");
    
    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(teclasEspeciales);
    glutKeyboardFunc(tecladoNormal);
    glutMainLoop();
    return 0;
}
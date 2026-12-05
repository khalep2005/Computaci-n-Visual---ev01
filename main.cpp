#include <windows.h>
#include <cstdlib>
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

// Vistas de cámara mediante gluLookAt
enum TipoVista {
    VISTA_FRONTAL = 101,
    VISTA_LATERAL_DERECHA = 102,
    VISTA_SUPERIOR = 103,
    VISTA_ISOMETRICA = 104
};

// Variables de estado de cámara y selector de figura
int vistaActual = VISTA_ISOMETRICA;
float zoomCamara = 1.0f;
int figuraActual = 1;

// Transformaciones geométricas aplicadas exclusivamente al modelo 3D
float objPosX = 0.0f;
float objPosY = 0.0f;
float objPosZ = 0.0f;
float objRotX = 0.0f;
float objRotY = 0.0f;
float objEscala = 1.0f;

// Variables de control de arrastre con mouse izquierdo
bool rotandoObjeto = false;
int ultimoMouseX = 0;
int ultimoMouseY = 0;

void reiniciarEstado() {
    objPosX = 0.0f;
    objPosY = 0.0f;
    objPosZ = 0.0f;
    objRotX = 0.0f;
    objRotY = 0.0f;
    objEscala = 1.0f;
    vistaActual = VISTA_ISOMETRICA;
    zoomCamara = 1.0f;
}

void configurarCamara() {
    const float centerX = 2.5f;
    const float centerY = 2.0f;
    const float centerZ = 2.5f;

    float baseEyeX = 11.0f, baseEyeY = 9.5f, baseEyeZ = 11.0f;
    float upX = 0.0f, upY = 1.0f, upZ = 0.0f;

    switch (vistaActual) {
        case VISTA_FRONTAL:
            baseEyeX = 2.5f; baseEyeY = 2.0f; baseEyeZ = 14.0f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
        case VISTA_LATERAL_DERECHA:
            baseEyeX = 14.0f; baseEyeY = 2.0f; baseEyeZ = 2.5f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
        case VISTA_SUPERIOR:
            baseEyeX = 2.5f; baseEyeY = 14.0f; baseEyeZ = 2.5f;
            upX = 0.0f; upY = 0.0f; upZ = -1.0f;
            break;
        case VISTA_ISOMETRICA:
        default:
            baseEyeX = 11.0f; baseEyeY = 9.5f; baseEyeZ = 11.0f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
    }

    // Ajustar distancia de eye respecto a center según zoomCamara
    float eyeX = centerX + (baseEyeX - centerX) * zoomCamara;
    float eyeY = centerY + (baseEyeY - centerY) * zoomCamara;
    float eyeZ = centerZ + (baseEyeZ - centerZ) * zoomCamara;

    gluLookAt(eyeX, eyeY, eyeZ, centerX, centerY, centerZ, upX, upY, upZ);
}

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

    // Posicionar cámara mediante gluLookAt
    configurarCamara();

    // Dibujar origen y ejes locales fijos en (0, 0, 0)
    dibujarEjesLocales(6.5f);

    // Aplicar transformaciones geométricas exclusivamente al sólido 3D
    glPushMatrix();
        glTranslatef(objPosX, objPosY, objPosZ);
        glRotatef(objRotX, 1.0f, 0.0f, 0.0f);
        glRotatef(objRotY, 0.0f, 1.0f, 0.0f);
        glScalef(objEscala, objEscala, objEscala);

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
    glPopMatrix();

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

void ajustarZoom(float factorDelta) {
    zoomCamara += factorDelta;
    if (zoomCamara < 0.3f) zoomCamara = 0.3f;
    if (zoomCamara > 3.0f) zoomCamara = 3.0f;
}

void ajustarEscala(float delta) {
    objEscala += delta;
    if (objEscala < 0.2f) objEscala = 0.2f;
    if (objEscala > 3.0f) objEscala = 3.0f;
}

void teclasEspeciales(int key, int x, int y) {
    // Rotar el objeto 3D con las flechas direccionales
    if (key == GLUT_KEY_UP)    objRotX -= 5.0f;
    if (key == GLUT_KEY_DOWN)  objRotX += 5.0f;
    if (key == GLUT_KEY_LEFT)  objRotY -= 5.0f;
    if (key == GLUT_KEY_RIGHT) objRotY += 5.0f;
    glutPostRedisplay();
}

void tecladoNormal(unsigned char key, int x, int y) {
    // Selección rápida de figuras
    if (key >= '1' && key <= '9') figuraActual = key - '0';
    else if (key == '0') figuraActual = 10;
    else if (key == '[') figuraActual = 11;
    else if (key == ']') figuraActual = 12;
    // Traslación del objeto en X e Y (W/A/S/D)
    else if (key == 'w' || key == 'W') objPosY += 0.25f;
    else if (key == 's' || key == 'S') objPosY -= 0.25f;
    else if (key == 'a' || key == 'A') objPosX -= 0.25f;
    else if (key == 'd' || key == 'D') objPosX += 0.25f;
    // Escalamiento del objeto (+/-/Q/E)
    else if (key == '+' || key == 'e' || key == 'E') ajustarEscala(0.1f);
    else if (key == '-' || key == 'q' || key == 'Q') ajustarEscala(-0.1f);
    // Zoom de cámara (Z/X)
    else if (key == 'z' || key == 'Z') ajustarZoom(-0.1f);
    else if (key == 'x' || key == 'X') ajustarZoom(0.1f);
    // Reiniciar transformaciones del objeto y volver a vista isométrica
    else if (key == 'r' || key == 'R') reiniciarEstado();

    glutPostRedisplay();
}

void controlMouse(int button, int state, int x, int y) {
    // Botón izquierdo: rotar el objeto 3D (derecho reservado para menú jerárquico)
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            rotandoObjeto = true;
            ultimoMouseX = x;
            ultimoMouseY = y;
        } else {
            rotandoObjeto = false;
        }
    }
    // Respaldo de rueda para sistemas X11
    if (state == GLUT_DOWN) {
        if (button == 3) { ajustarZoom(-0.1f); glutPostRedisplay(); }
        if (button == 4) { ajustarZoom(0.1f);  glutPostRedisplay(); }
    }
}

void moverMouse(int x, int y) {
    if (!rotandoObjeto) return;

    int dx = x - ultimoMouseX;
    int dy = y - ultimoMouseY;

    // Arrastrar con botón izquierdo: rotar el objeto en tiempo real
    objRotY += dx * 0.5f;
    objRotX += dy * 0.5f;

    ultimoMouseX = x;
    ultimoMouseY = y;
    glutPostRedisplay();
}

void ruedaMouse(int wheel, int direction, int x, int y) {
    // Rueda adelante: acercar cámara (reducir distancia al centro)
    if (direction > 0) ajustarZoom(-0.1f);
    else               ajustarZoom(0.1f);
    glutPostRedisplay();
}

// ==========================================
// MENÚS JERÁRQUICOS FREEGLUT
// ==========================================
void menuVistas(int opcion) {
    vistaActual = opcion;
    zoomCamara = 1.0f;
    glutPostRedisplay();
}

void menuFiguras(int opcion) {
    figuraActual = opcion;
    glutPostRedisplay();
}

void menuPrincipal(int opcion) {
    if (opcion == 201) {
        reiniciarEstado();
        glutPostRedisplay();
    } else if (opcion == 202) {
        exit(0);
    }
}

void crearMenus() {
    int subVistas = glutCreateMenu(menuVistas);
    glutAddMenuEntry("Vista frontal", VISTA_FRONTAL);
    glutAddMenuEntry("Vista Lateral Derecho", VISTA_LATERAL_DERECHA);
    glutAddMenuEntry("Vista superior", VISTA_SUPERIOR);
    glutAddMenuEntry("Vista isométrica", VISTA_ISOMETRICA);

    int subCat1 = glutCreateMenu(menuFiguras);
    glutAddMenuEntry("Figura 01", 1);
    glutAddMenuEntry("Figura 02", 2);
    glutAddMenuEntry("Figura 10", 10);

    int subCat2 = glutCreateMenu(menuFiguras);
    glutAddMenuEntry("Figura 03", 3);
    glutAddMenuEntry("Figura 11", 11);
    glutAddMenuEntry("Figura 12", 12);

    int subCat3 = glutCreateMenu(menuFiguras);
    glutAddMenuEntry("Figura 04", 4);
    glutAddMenuEntry("Figura 06", 6);
    glutAddMenuEntry("Figura 08", 8);

    int subCat4 = glutCreateMenu(menuFiguras);
    glutAddMenuEntry("Figura 05", 5);
    glutAddMenuEntry("Figura 07", 7);
    glutAddMenuEntry("Figura 09", 9);

    int subFiguras = glutCreateMenu(menuFiguras);
    glutAddSubMenu("1. Cotados", subCat1);
    glutAddSubMenu("2. Cotados y Cuadricula", subCat2);
    glutAddSubMenu("3. Cuadricula Simetrica", subCat3);
    glutAddSubMenu("4. Cuadricula Escalonada", subCat4);

    glutCreateMenu(menuPrincipal);
    glutAddSubMenu("Vistas (Camara)", subVistas);
    glutAddSubMenu("Figuras 3D", subFiguras);
    glutAddMenuEntry("Reiniciar transformaciones", 201);
    glutAddMenuEntry("Salir", 202);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("EC02 OpenGL | Izq: Rotar Obj | Der: Menu | WASD/Flechas/+/-: Transf | Rueda: Zoom | R: Reset");

    initGL();
    crearMenus();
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

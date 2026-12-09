#include <windows.h>
#include <GL/freeglut.h>
#include <cstdlib>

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

// ==========================================
// ENUMERACIONES DE CÁMARA Y MENÚS
// ==========================================
enum TipoVista {
    VISTA_FRONTAL = 101,
    VISTA_LATERAL_DERECHO = 102,
    VISTA_SUPERIOR = 103,
    VISTA_ISOMETRICA = 104
};

enum AccionMenu {
    MENU_REINICIAR = 201,
    MENU_SALIR = 202
};

// ==========================================
// VARIABLES DE CÁMARA, OBJETO Y INTERACCIÓN
// ==========================================
// Centro de atención fijo de la cámara
const float CENTER_X = 2.5f;
const float CENTER_Y = 2.0f;
const float CENTER_Z = 2.5f;

TipoVista vistaActual = VISTA_ISOMETRICA;
float factorZoom = 1.0f; // Escala la distancia eye <-> center (1.0 = posición base)

// Transformaciones geométricas aplicadas exclusivamente al sólido 3D
float objTransX = 0.0f;
float objTransY = 0.0f;
float objTransZ = 0.0f;
float objRotX = 0.0f;
float objRotY = 0.0f;
float objEscala = 1.0f;

// Estado de mouse y figura seleccionada
bool rotandoConMouse = false;
int ultimoMouseX = 0;
int ultimoMouseY = 0;
int figuraActual = 1;

void reiniciarTransformaciones() {
    objTransX = 0.0f;
    objTransY = 0.0f;
    objTransZ = 0.0f;
    objRotX = 0.0f;
    objRotY = 0.0f;
    objEscala = 1.0f;
    factorZoom = 1.0f;
}

void ajustarZoom(float delta) {
    factorZoom += delta;
    if (factorZoom < 0.25f) factorZoom = 0.25f;
    if (factorZoom > 3.0f)  factorZoom = 3.0f;
}

void dibujarEjesLocales(float longitud = 6.5f) {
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
// CONFIGURACIÓN DE CÁMARA (gluLookAt)
// ==========================================
void configurarCamara() {
    float eyeBaseX = 11.0f, eyeBaseY = 9.5f, eyeBaseZ = 11.0f;
    float upX = 0.0f, upY = 1.0f, upZ = 0.0f;

    switch (vistaActual) {
        case VISTA_FRONTAL:
            eyeBaseX = 2.5f; eyeBaseY = 2.0f; eyeBaseZ = 14.0f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
        case VISTA_LATERAL_DERECHO:
            eyeBaseX = 14.0f; eyeBaseY = 2.0f; eyeBaseZ = 2.5f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
        case VISTA_SUPERIOR:
            eyeBaseX = 2.5f; eyeBaseY = 14.0f; eyeBaseZ = 2.5f;
            upX = 0.0f; upY = 0.0f; upZ = -1.0f;
            break;
        case VISTA_ISOMETRICA:
        default:
            eyeBaseX = 11.0f; eyeBaseY = 9.5f; eyeBaseZ = 11.0f;
            upX = 0.0f; upY = 1.0f; upZ = 0.0f;
            break;
    }

    // Ajustar distancia de eye respecto a center según factorZoom
    float eyeX = CENTER_X + (eyeBaseX - CENTER_X) * factorZoom;
    float eyeY = CENTER_Y + (eyeBaseY - CENTER_Y) * factorZoom;
    float eyeZ = CENTER_Z + (eyeBaseZ - CENTER_Z) * factorZoom;

    gluLookAt(eyeX, eyeY, eyeZ,
              CENTER_X, CENTER_Y, CENTER_Z,
              upX, upY, upZ);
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

    // Posicionar cámara mediante gluLookAt según la vista activa
    configurarCamara();

    // Dibujar origen y ejes locales fijos en (0, 0, 0)
    dibujarEjesLocales(6.5f);

    // Aplicar transformaciones geométricas exclusivamente sobre el modelo 3D
    glPushMatrix();
        glTranslatef(objTransX, objTransY, objTransZ);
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

void teclasEspeciales(int key, int, int) {
    // Flechas: rotar el modelo 3D en X e Y
    if (key == GLUT_KEY_UP)    objRotX -= 5.0f;
    if (key == GLUT_KEY_DOWN)  objRotX += 5.0f;
    if (key == GLUT_KEY_LEFT)  objRotY -= 5.0f;
    if (key == GLUT_KEY_RIGHT) objRotY += 5.0f;
    glutPostRedisplay();
}

void tecladoNormal(unsigned char key, int, int) {
    // Selección rápida por teclado (1-9, 0)
    if (key >= '1' && key <= '9') figuraActual = key - '0';
    else if (key == '0') figuraActual = 10;
    // Traslación del objeto 3D en X e Y (W/A/S/D)
    else if (key == 'w' || key == 'W') objTransY += 0.2f;
    else if (key == 's' || key == 'S') objTransY -= 0.2f;
    else if (key == 'a' || key == 'A') objTransX -= 0.2f;
    else if (key == 'd' || key == 'D') objTransX += 0.2f;
    // Escalamiento del objeto 3D (+ / - y Q / E)
    else if (key == '+' || key == 'e' || key == 'E') {
        objEscala += 0.1f;
        if (objEscala > 3.0f) objEscala = 3.0f;
    } else if (key == '-' || key == 'q' || key == 'Q') {
        objEscala -= 0.1f;
        if (objEscala < 0.2f) objEscala = 0.2f;
    }
    // Zoom de cámara por teclado (Z acerca, X aleja)
    else if (key == 'z' || key == 'Z') ajustarZoom(-0.08f);
    else if (key == 'x' || key == 'X') ajustarZoom(0.08f);
    // Reiniciar transformaciones y volver a vista isométrica
    else if (key == 'r' || key == 'R') {
        reiniciarTransformaciones();
        vistaActual = VISTA_ISOMETRICA;
    }
    glutPostRedisplay();
}

void controlMouse(int button, int state, int x, int y) {
    // Clic izquierdo: arrastrar para rotar el objeto 3D (clic derecho reservado para el menú)
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            rotandoConMouse = true;
            ultimoMouseX = x;
            ultimoMouseY = y;
        } else {
            rotandoConMouse = false;
        }
    }
    // Respaldo de rueda para sistemas X11
    if (state == GLUT_DOWN) {
        if (button == 3) { ajustarZoom(-0.08f); glutPostRedisplay(); }
        if (button == 4) { ajustarZoom(0.08f);  glutPostRedisplay(); }
    }
}

void moverMouse(int x, int y) {
    if (!rotandoConMouse) return;

    int dx = x - ultimoMouseX;
    int dy = y - ultimoMouseY;

    objRotY += dx * 0.5f;
    objRotX += dy * 0.5f;

    ultimoMouseX = x;
    ultimoMouseY = y;
    glutPostRedisplay();
}

void ruedaMouse(int, int direction, int, int) {
    if (direction > 0) ajustarZoom(-0.08f); // Rueda hacia adelante: acercar cámara a center
    else               ajustarZoom(0.08f);  // Rueda hacia atrás: alejar cámara de center
    glutPostRedisplay();
}

// ==========================================
// MENÚS JERÁRQUICOS EN FREEGLUT
// ==========================================
void manejarMenu(int opcion) {
    if (opcion >= 1 && opcion <= 12) {
        figuraActual = opcion;
    } else if (opcion == VISTA_FRONTAL ||
               opcion == VISTA_LATERAL_DERECHO ||
               opcion == VISTA_SUPERIOR ||
               opcion == VISTA_ISOMETRICA) {
        vistaActual = static_cast<TipoVista>(opcion);
    } else if (opcion == MENU_REINICIAR) {
        reiniciarTransformaciones();
    } else if (opcion == MENU_SALIR) {
        std::exit(0);
    }
    glutPostRedisplay();
}

void crearMenuJerarquico() {
    // Submenú: Vistas (Camara)
    int menuVistas = glutCreateMenu(manejarMenu);
    glutAddMenuEntry("Vista frontal", VISTA_FRONTAL);
    glutAddMenuEntry("Vista Lateral Derecho", VISTA_LATERAL_DERECHO);
    glutAddMenuEntry("Vista superior", VISTA_SUPERIOR);
    glutAddMenuEntry("Vista isométrica", VISTA_ISOMETRICA);

    // Submenús por categoría dentro de "Figuras 3D"
    int menuCat1 = glutCreateMenu(manejarMenu);
    glutAddMenuEntry("Figura 01", 1);
    glutAddMenuEntry("Figura 02", 2);
    glutAddMenuEntry("Figura 10", 10);

    int menuCat2 = glutCreateMenu(manejarMenu);
    glutAddMenuEntry("Figura 03", 3);
    glutAddMenuEntry("Figura 11", 11);
    glutAddMenuEntry("Figura 12", 12);

    int menuCat3 = glutCreateMenu(manejarMenu);
    glutAddMenuEntry("Figura 04", 4);
    glutAddMenuEntry("Figura 06", 6);
    glutAddMenuEntry("Figura 08", 8);

    int menuCat4 = glutCreateMenu(manejarMenu);
    glutAddMenuEntry("Figura 05", 5);
    glutAddMenuEntry("Figura 07", 7);
    glutAddMenuEntry("Figura 09", 9);

    int menuFiguras = glutCreateMenu(manejarMenu);
    glutAddSubMenu("1. Cotados", menuCat1);
    glutAddSubMenu("2. Cotados y Cuadricula", menuCat2);
    glutAddSubMenu("3. Cuadricula Simetrica", menuCat3);
    glutAddSubMenu("4. Cuadricula Escalonada", menuCat4);

    // Menú raíz
    glutCreateMenu(manejarMenu);
    glutAddSubMenu("Vistas (Camara)", menuVistas);
    glutAddSubMenu("Figuras 3D", menuFiguras);
    glutAddMenuEntry("Reiniciar transformaciones", MENU_REINICIAR);
    glutAddMenuEntry("Salir", MENU_SALIR);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("EC02 OpenGL | Izq: Rotar Obj | Der: Menu | WASD/Flechas/Q-E: Transformar | Rueda: Zoom | R: Reset");

    initGL();
    crearMenuJerarquico();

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

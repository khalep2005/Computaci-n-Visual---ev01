# Informe Técnico — Evaluación Continua 01: Modelado 3D con OpenGL Clásico

---

## 1. Carátula y Datos Generales

- **Asignatura:** Laboratorio de Computación Visual
- **Evaluación:** Evaluación Continua 01 (EC01) — Modelado 3D utilizando OpenGL Clásico (FreeGLUT)
- **Repositorio del Proyecto:** `computacion-visual-lab01-opengl`
- **Entorno de Desarrollo:** C++ (MinGW / `g++`), OpenGL (Pipeline Fijo), FreeGLUT, GLU

### Distribución Modular de las 12 Figuras por Categorías

El repositorio organiza las 12 figuras del laboratorio en cuatro carpetas temáticas según su método de construcción geométrica:

| Categoría Geométrica | Carpeta | Figuras Asignadas | Tecla en Visor | Responsable | Estado en Código |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **1. Cotados** | `01-cotados/` | Figura 01, Figura 02, Figura 10 | `1`, `2`, `0` | Integrante 1 | **Pendiente de carga por compañero** |
| **2. Cotados y Cuadrícula** | `02-cotados-y-cuadricula/` | **Figura 03, Figura 11, Figura 12** | `3`, `-`, `=` | Integrante 2 *(Bloque Principal)* | **Implementados y documentados** |
| **3. Cuadrícula Simétrica** | `03-cuadricula-simetrica/` | Figura 04, Figura 06, Figura 08 | `4`, `6`, `8` | Integrante 3 | **Implementados y documentados** |
| **4. Cuadrícula Escalonada** | `04-cuadricula-escalonada/` | Figura 05, Figura 07, Figura 09 | `5`, `7`, `9` | Integrante 4 | **Implementados y documentados** |

> *(Nota: Completar los nombres completos de los integrantes del grupo en la tabla antes de exportar a PDF.)*

---

## 2. Arquitectura del Software y Organización Modular (Criterio C8 y C9)

### 2.1 Estructura del Repositorio

Para evitar colisiones de código al trabajar de forma colaborativa y mantener una separación clara de responsabilidades, el proyecto se estructuró con un único punto de entrada (`main.cpp`) y doce archivos de cabecera independientes (`.h`), agrupados en cuatro directorios según su categoría geométrica:

```text
computacion-visual-lab01-opengl/
├── main.cpp                           # Ventana, cámara, ejes locales, eventos y selector
├── README.md                          # Documentación de compilación y controles
├── .gitignore                         # Exclusión de binarios (*.exe, *.o, *.out) y .vscode/
├── docs/                              # Guías del laboratorio en PDF
├── 01-cotados/
│   ├── figura01.h
│   ├── figura02.h
│   └── figura10.h
├── 02-cotados-y-cuadricula/
│   ├── figura03.h
│   ├── figura11.h
│   └── figura12.h
├── 03-cuadricula-simetrica/
│   ├── figura04.h
│   ├── figura06.h
│   └── figura08.h
└── 04-cuadricula-escalonada/
    ├── figura05.h
    ├── figura07.h
    └── figura09.h
```

Cada archivo `figuraXX.h` emplea la directiva de preprocesador `#pragma once` para prevenir inclusiones múltiples, importa `<GL/freeglut.h>` y encapsula exclusivamente su función `dibujarFiguraX()`, aislando sus helpers o arreglos en `namespace` o funciones `static` para evitar conflictos de enlace. De esta manera, `main.cpp` incluye los 12 encabezados y selecciona qué sólido dibujar mediante un `switch (figuraActual)` dentro de `display()`.

### 2.2 Flujo de Renderizado en `main.cpp`

El ciclo de vida y renderizado implementado en `main.cpp` sigue las etapas del pipeline fijo de OpenGL:

1. **Inicialización de FreeGLUT y Ventana (`main`):**
   - `glutInit(&argc, argv)` inicializa el contexto GLUT.
   - `glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH)` habilita doble buffer (para evitar parpadeos al rotar), modo de color RGB y buffer de profundidad.
   - Se crea una ventana de `800 x 600` píxeles en la posición `(100, 100)` y se registran los callbacks: `glutDisplayFunc(display)`, `glutReshapeFunc(reshape)`, `glutSpecialFunc(teclasEspeciales)`, `glutKeyboardFunc(tecladoNormal)`, `glutMouseFunc(controlMouse)`, `glutMotionFunc(moverMouse)` y `glutMouseWheelFunc(ruedaMouse)`.

2. **Configuración de Estado OpenGL (`initGL`):**
   - Color de fondo gris oscuro: `glClearColor(0.12f, 0.12f, 0.15f, 1.0f)`.
   - Activación del **Z-Buffer**: `glClearDepth(1.0f)`, `glEnable(GL_DEPTH_TEST)` y `glDepthFunc(GL_LEQUAL)` para descartar fragmentos ocultos según su distancia a la cámara.
   - Se desactiva el descarte de caras (`glDisable(GL_CULL_FACE)`) y la iluminación automática (`glDisable(GL_LIGHTING)`), estableciendo sombreado plano (`glShadeModel(GL_FLAT)`) y corrección de perspectiva (`glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST)`).

3. **Proyección en Perspectiva (`reshape`):**
   - Calcula la relación de aspecto `aspect = width / height` (protegiendo división por cero si `height == 0`), ajusta el `glViewport(0, 0, width, height)` y carga en `GL_PROJECTION` la matriz de cámara mediante `gluPerspective(45.0f, aspect, 0.1f, 100.0f)`.

4. **Transformaciones de Cámara y Dibujo (`display`):**
   - Limpia los buffers de color y profundidad: `glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)`.
   - Reinicia la matriz `GL_MODELVIEW` con `glLoadIdentity()` y aplica las transformaciones de vista en orden:
     - `glTranslatef(panX, panY, zoomZ)` (valores iniciales: `panX = -1.5f`, `panY = -2.0f`, `zoomZ = -14.0f`).
     - `glRotatef(anguloX, 1.0f, 0.0f, 0.0f)` (`anguloX = 25.0f` inicial).
     - `glRotatef(anguloY, 0.0f, 1.0f, 0.0f)` (`anguloY = -35.0f` inicial).
   - Dibuja los ejes cartesianos locales (`dibujarEjesLocales(6.5f)`), ejecuta el `switch (figuraActual)` para dibujar la figura seleccionada y realiza el intercambio de buffers con `glutSwapBuffers()`.

5. **Primitivas de OpenGL Clásico Utilizadas:**
   - Todas las geometrías se definen mediante bloques explícitos `glBegin(...)` / `glEnd()` en coordenadas 3D (`glVertex3f`) y color por cara/primitiva (`glColor3f` / `glColor3fv`):
     - `GL_QUADS` y `GL_POLYGON` (estrictamente convexos): caras rectangulares, trapezoidales y pentagonales de bases, paredes, techos y rampas.
     - `GL_TRIANGLES`: chaflanes esquinados, costados de rampas y descomposición de polígonos cóncavos en triángulos convexos.
     - `GL_LINES` y `GL_LINE_LOOP`: ejes de referencia en `dibujarEjesLocales()` y remarcado de aristas negras combinadas con `GL_POLYGON_OFFSET_FILL`.

### 2.3 Comando de Compilación (MinGW / `g++`)

```bash
g++ main.cpp -o ec01.exe -lfreeglut -lopengl32 -lglu32
```

---

## 3. Diseño del Sistema de Coordenadas Local y Justificación del Origen (Criterio C4 — Condición 1)

### 3.1 Justificación del Origen `(0, 0, 0)` y Orientación de Semiejes

Todos los sólidos del proyecto se modelan anclados en la **esquina inferior trasera izquierda** como origen local `(0, 0, 0)`, proyectando sus dimensiones estrictamente hacia los **semiejes positivos** (`+X`, `+Y`, `+Z`):

- **Eje `+X` (Ancho / Profundidad lateral — Color Rojo `RGB(1, 0, 0)`):** Crece desde `0` hacia la derecha del sistema local.
- **Eje `+Y` (Altura — Color Verde `RGB(0, 1, 0)`):** Crece verticalmente desde el plano base `Y = 0` hacia la cota máxima superior.
- **Eje `+Z` (Profundidad / Frente — Color Azul `RGB(0, 0, 1)`):** Crece desde la cara posterior `Z = 0` hacia el observador en `+Z`.

Esta convención aporta tres ventajas técnicas directas:
1. **Lectura directa sin coordenadas negativas:** Cada vértice corresponde directamente a una lectura acumulada de cotas o unidades de cuadrícula desde el origen (`x >= 0`, `y >= 0`, `z >= 0`), reduciendo errores aritméticos durante la transcripción desde los planos isométricos.
2. **Coherencia con la cámara isométrica por defecto:** Con `anguloX = 25.0f` y `anguloY = -35.0f` en `main.cpp`, el visor apunta por defecto hacia la esquina frontal `(X_max, 0, Z_max)`, mostrando simultáneamente las tres caras principales (frontal, lateral derecha y superior) junto con los tres ejes positivos dibujados por `dibujarEjesLocales(6.5f)`.
3. **Estandarización inter-módulos:** Todas las figuras comparten el mismo piso (`Y = 0`), lo que permite alternar entre las 12 piezas con las teclas `1`–`9`, `0`, `-`, `=` manteniendo el encuadre dentro del volumen visible de `zoomZ = -14.0f`.

### 3.2 Factores de Escala Aplicados

- **Figuras en cuadrícula (Bloques 2, 3 y 4):** La mayoría se modela en **unidades enteras directas de la malla** (`1 módulo = 1.0f`, como en las Figuras 3, 4, 5, 7, 8 y 9), mientras que la **Figura 6** aplica un factor de escala uniforme `ESCALA = 1.5f` (`4.5 x 4.5 x 4.5`) para igualar su tamaño visual en pantalla al resto de las piezas.
- **Figuras con cotas numéricas (Figuras 11 y 12):** Dado que las cotas originales de los planos están expresadas en decenas de unidades (`44`, `58`, `90`, `87`, `46`, `48`), se aplica un **factor de escala uniforme `÷ 10.0f`** (`0.1x`). Esto transforma las medidas originales a un rango entre `4.4f` y `9.0f` unidades OpenGL, compatible con la longitud de los ejes locales (`6.5f`) y el frustum de `gluPerspective(45.0f, aspect, 0.1f, 100.0f)`.

---

## 4. Análisis, Planificación y Descomposición Geométrica por Figura (Criterios C2, C3, C5, C6, C7 y C11 — Condición 2)

---

### 4.1 Bloque 2 — Figuras Cotadas y con Cuadrícula (`02-cotados-y-cuadricula/`)

#### 4.1.1 Figura 3 (`02-cotados-y-cuadricula/figura03.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** `X = [0..3]`, `Y = [0..3]`, `Z = [0..6]` en **unidades enteras de cuadrícula (`1:1`)**. Con la vista por defecto, la esquina `(3, 0, 6)` queda al frente (`Z = 6` a la izquierda y `X = 3` a la derecha).
- **Secuencia de ensamblaje:**
  1. **Planos horizontales:** Se dibuja la base inferior completa (`Y = 0`), el techo superior en `"L"` con esquina frontal recortada (`Y = 3`) y el piso de la ranura (`Y = 1`).
  2. **Paredes envolventes e internas:** Se levanta la cara frontal (`Z = 6`, descomponiendo el pentágono cóncavo en cuadrilátero + triángulo), la pared izquierda (`X = 0`), la pared trasera (`Z = 0`, en tres bloques alrededor de la ranura), la pared derecha (`X = 3`), las paredes interiores de la ranura (`X = 1`, `Z = 3`) y los costados triangulares de la rampa trasera (`X = 2` y `X = 3`).
  3. **Planos inclinados:** Se cierran el chaflán triangular esquinado (`x + y + z = 9`), la franja inclinada frontal (`y + z = 7`) y la rampa trasera (`Z = 0..1`).
  4. **Aristas:** Con `GL_POLYGON_OFFSET_FILL` (`1.0f, 1.0f`) se trazan todas las aristas de contorno en negro (`glLineWidth(3.0f)`).

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Planos horizontales (Azul `glColor3f(0.60f, 0.80f, 0.98f)`):** Base, techo en `"L"` y piso de la ranura.
- **Planos verticales (Amarillo `glColor3f(0.99f, 0.92f, 0.70f)`):** Caras exteriores (`Z=6`, `X=0`, `Z=0`, `X=3`), paredes de la ranura y costados de rampa trasera.
- **Planos inclinados (Morado `glColor3f(0.82f, 0.68f, 0.93f)`):** Triángulo esquinado, franja inclinada frontal y rampa trasera.
- **Aristas (Negro `glColor3f(0.0f, 0.0f, 0.0f)`):** Contornos y quiebres de plano con `GL_LINES`.

##### c) Tabla de Coordenadas de Vértices — Figura 3 (C7)

| ID | Coordenada `(X, Y, Z)` | Ubicación Geométrica en el Sólido |
| :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | Origen (esquina inferior trasera izquierda) |
| `V2` | `(3, 0, 0)` | Esquina inferior trasera derecha |
| `V3` | `(3, 0, 6)` | Esquina inferior delantera derecha |
| `V4` | `(0, 0, 6)` | Esquina inferior delantera izquierda |
| `V5` | `(3, 0, 3)` | Punto medio inferior borde derecho (`Z = 3`) |
| `V6` | `(0, 1, 0)` | Nivel `Y = 1` trasero izquierdo |
| `V7` | `(1, 1, 0)` | Entrada ranura trasera izquierda (`Y = 1`) |
| `V8` | `(2, 1, 0)` | Entrada ranura trasera derecha (`Y = 1`) |
| `V9` | `(3, 1, 0)` | Nivel `Y = 1` trasero derecho |
| `V10` | `(1, 1, 3)` | Esquina interior piso de ranura (`X = 1, Z = 3`) |
| `V11` | `(2, 1, 3)` | Punto medio interior piso de ranura (`X = 2, Z = 3`) |
| `V12` | `(3, 1, 3)` | Borde derecho piso de ranura (`X = 3, Z = 3`) |
| `V13` | `(2, 1, 1)` | Pie interior rampa trasera (`X = 2, Z = 1`) |
| `V14` | `(3, 1, 1)` | Pie exterior rampa trasera (`X = 3, Z = 1`) |
| `V15` | `(2, 1, 6)` | Quiebre frontal inferior de rampas (`Z = 6`) |
| `V16` | `(3, 1, 6)` | Base frontal derecha de rampa (`Z = 6`) |
| `V17` | `(0, 3, 0)` | Techo esquina trasera izquierda |
| `V18` | `(1, 3, 0)` | Techo borde ranura trasero (`X = 1, Z = 0`) |
| `V19` | `(2, 3, 0)` | Tope superior izquierdo rampa trasera (`X = 2, Z = 0`) |
| `V20` | `(3, 3, 0)` | Tope superior derecho rampa trasera (`X = 3, Z = 0`) |
| `V21` | `(0, 3, 3)` | Techo borde izquierdo en `Z = 3` |
| `V22` | `(1, 3, 3)` | Techo esquina interior ranura (`X = 1, Z = 3`) |
| `V23` | `(3, 3, 3)` | Techo borde derecho en `Z = 3` |
| `V24` | `(0, 3, 4)` | Techo borde izquierdo en `Z = 4` |
| `V25` | `(2, 3, 4)` | Techo vértice chaflán esquinado (`X = 2, Z = 4`) |
| `V26` | `(3, 3, 4)` | Techo inicio franja inclinada frontal (`X = 3, Z = 4`) |
| `V27` | `(0, 3, 6)` | Techo vértice delantero izquierdo (`X = 0, Z = 6`) |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Las caras se dibujan mediante los helpers `f3Quad` (`GL_QUADS`) y `f3Tri` (`GL_TRIANGLES`), y las aristas con `f3Arista` (`GL_LINES`):
- **Horizontales:** Base `f3Quad(V1, V2, V3, V4)`; techo en `f3Quad(V17, V18, V22, V21)`, `f3Quad(V21, V23, V26, V24)` y `f3Tri(V24, V25, V27)`; piso de ranura en `f3Quad(V7, V8, V11, V10)` y `f3Quad(V13, V14, V12, V11)`.
- **Verticales:** Frente `f3Quad(V4, V3, V16, V15)` + `f3Tri(V4, V15, V27)`; izquierda `f3Quad(V1, V4, V27, V17)`; trasera `f3Quad(V1, V2, V9, V6)`, `f3Quad(V6, V7, V18, V17)` y `f3Quad(V8, V9, V20, V19)`; derecha `f3Quad(V5, V3, V16, V12)`, `f3Quad(V12, V16, V26, V23)`, `f3Quad(V2, V5, V12, V9)` y `f3Tri(V9, V14, V20)`; paredes internas de ranura `f3Quad(V7, V10, V22, V18)`, `f3Quad(V10, V12, V23, V22)` y sello en `X=2` con `f3Tri(V8, V13, V19)`.
- **Inclinadas:** Chaflán `f3Tri(V27, V25, V15)`, rampa frontal `f3Quad(V25, V26, V16, V15)` y rampa trasera `f3Quad(V19, V20, V14, V13)`.

##### e) Evidencia Gráfica — Figura 3
![Evidencia Figura 3](capturas/figura03.png)
> *Ángulo recomendado:* Vista isométrica por defecto (`R`, esquina `(3, 0, 6)` al frente) mostrando el chaflán y franja frontal morados, más una rotación trasera para evidenciar la ranura sellada.

---

#### 4.1.2 Figura 11 (`02-cotados-y-cuadricula/figura11.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala (`÷ 10.0f`):** Cotas reales divididas entre `10`: `F11_W = 4.4f` (`X=[0..4.4]`), `F11_H = 5.8f` (`Y=[0..5.8]`), `F11_L = 9.0f` (`Z=[0..9.0]`), `F11_YB = 1.8f`, `F11_YA = 4.5f`, `F11_XC = 2.0f`, `F11_XN = 3.4f`, `F11_N0 = 3.2f`, `F11_N1 = 6.4f`.
- **Cálculo paramétrico de extremos inclinados:** La base mide `9.0` (`Z=0..9`) y el techo `5.0` (`Z=2..7`), retrayéndose `2.0` unidades en cada extremo a lo largo de `5.8` de altura (`F11_PEND = 2.0f / 5.8f ≈ 0.344828`):
  - `f11ZN(y) = 9.0f - F11_PEND * y` y `f11ZF(y) = F11_PEND * y`.
  - En `YB = 1.8`: `zf1 = 0.6207`, `zn1 = 8.3793`.
  - En `YA = 4.5`: `zf2 = 1.5517`, `zn2 = 7.4483`.
  - En `H = 5.8`: `zf3 = 2.0000`, `zn3 = 7.0000`.
- **Secuencia de ensamblaje:**
  1. **Planos horizontales:** Techo (`Y=5.8`), tope de base (`Y=1.8`, dividido en 3 quads alrededor de la muesca), cara inferior del brazo (`Y=4.5`) y piso (`Y=0`, en 3 quads).
  2. **Planos verticales:** Cara trasera (`X=0`), interior de columna (`X=2.0`), frente de base (2 tramos), frente del brazo y las 3 caras internas de la muesca (`X=3.4`, `Z=3.2`, `Z=6.4`).
  3. **Extremos inclinados en `"C"`:** 3 cuadriláteros en el extremo cercano (`zn`) y 3 en el extremo lejano (`zf`) para base, columna y brazo.
  4. **Aristas:** Trazadas en negro (`glLineWidth(3.0f)`) con `GL_LINES` sobre `GL_POLYGON_OFFSET_FILL`.

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Techo y tope de base:** Verde claro `glColor3f(0.40f, 0.85f, 0.65f)`.
- **Cara inferior del brazo:** Verde medio `glColor3f(0.30f, 0.70f, 0.50f)`.
- **Piso inferior (`Y=0`):** Gris oscuro `glColor3f(0.25f, 0.25f, 0.30f)`.
- **Paredes verticales exteriores:** Verde bosque `glColor3f(0.20f, 0.55f, 0.40f)`.
- **Paredes laterales de la muesca:** Verde oscuro `glColor3f(0.15f, 0.45f, 0.35f)`.
- **Extremos inclinados en `"C"`:** Verde turquesa `glColor3f(0.25f, 0.65f, 0.48f)`.
- **Aristas negras:** `glColor3f(0.0f, 0.0f, 0.0f)` con `GL_LINES`.

##### c) Tabla de Coordenadas de Vértices — Figura 11 (C7)

| ID | Expresión Paramétrica | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | `(0.0, 0.0, 0.0000)` | Origen inferior trasero lejano |
| `V2` | `(W, 0, 0)` | `(4.4, 0.0, 0.0000)` | Base frontal lejana |
| `V3` | `(W, 0, N0)` | `(4.4, 0.0, 3.2000)` | Inicio muesca frontal (piso) |
| `V4` | `(XN, 0, N0)` | `(3.4, 0.0, 3.2000)` | Fondo lejano muesca (piso) |
| `V5` | `(XN, 0, N1)` | `(3.4, 0.0, 6.4000)` | Fondo cercano muesca (piso) |
| `V6` | `(W, 0, N1)` | `(4.4, 0.0, 6.4000)` | Fin muesca frontal (piso) |
| `V7` | `(W, 0, L)` | `(4.4, 0.0, 9.0000)` | Base frontal cercana |
| `V8` | `(0, 0, L)` | `(0.0, 0.0, 9.0000)` | Base trasera cercana |
| `V9` | `(0, 0, N0)` | `(0.0, 0.0, 3.2000)` | Corte auxiliar piso `Z = 3.2` |
| `V10` | `(0, 0, N1)` | `(0.0, 0.0, 6.4000)` | Corte auxiliar piso `Z = 6.4` |
| `V11` | `(0, YB, zf1)` | `(0.0, 1.8, 0.6207)` | Tope base trasero lejano |
| `V12` | `(XC, YB, zf1)` | `(2.0, 1.8, 0.6207)` | Base columna interior lejana |
| `V13` | `(XN, YB, zf1)` | `(3.4, 1.8, 0.6207)` | Alineación muesca extremo lejano |
| `V14` | `(W, YB, zf1)` | `(4.4, 1.8, 0.6207)` | Tope base frontal lejano |
| `V15` | `(W, YB, N0)` | `(4.4, 1.8, 3.2000)` | Inicio muesca (tope base) |
| `V16` | `(XN, YB, N0)` | `(3.4, 1.8, 3.2000)` | Fondo lejano muesca (tope base) |
| `V17` | `(XN, YB, N1)` | `(3.4, 1.8, 6.4000)` | Fondo cercano muesca (tope base) |
| `V18` | `(W, YB, N1)` | `(4.4, 1.8, 6.4000)` | Fin muesca (tope base) |
| `V19` | `(0, YB, zn1)` | `(0.0, 1.8, 8.3793)` | Tope base trasero cercano |
| `V20` | `(XC, YB, zn1)` | `(2.0, 1.8, 8.3793)` | Base columna interior cercana |
| `V21` | `(XN, YB, zn1)` | `(3.4, 1.8, 8.3793)` | Alineación muesca extremo cercano |
| `V22` | `(W, YB, zn1)` | `(4.4, 1.8, 8.3793)` | Tope base frontal cercano |
| `V23` | `(0, YA, zf2)` | `(0.0, 4.5, 1.5517)` | Nivel brazo trasero lejano |
| `V24` | `(XC, YA, zf2)` | `(2.0, 4.5, 1.5517)` | Esquina interior brazo lejana |
| `V25` | `(W, YA, zf2)` | `(4.4, 4.5, 1.5517)` | Punta inferior brazo lejana |
| `V26` | `(0, YA, zn2)` | `(0.0, 4.5, 7.4483)` | Nivel brazo trasero cercano |
| `V27` | `(XC, YA, zn2)` | `(2.0, 4.5, 7.4483)` | Esquina interior brazo cercana |
| `V28` | `(W, YA, zn2)` | `(4.4, 4.5, 7.4483)` | Punta inferior brazo cercana |
| `V29` | `(0, H, zf3)` | `(0.0, 5.8, 2.0000)` | Techo trasero lejano |
| `V30` | `(W, H, zf3)` | `(4.4, 5.8, 2.0000)` | Techo frontal lejano |
| `V31` | `(W, H, zn3)` | `(4.4, 5.8, 7.0000)` | Techo frontal cercano |
| `V32` | `(0, H, zn3)` | `(0.0, 5.8, 7.0000)` | Techo trasero cercano |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Todas las caras se construyen con `f11Quad` (`glBegin(GL_QUADS)`) y el contorno con `f11Linea` (`glBegin(GL_LINES)`):
- **Horizontales:** Techo `f11Quad(V29, V30, V31, V32)`; tope base `f11Quad(V12, V13, V21, V20)`, `f11Quad(V13, V14, V15, V16)` y `f11Quad(V17, V18, V22, V21)`; brazo inferior `f11Quad(V24, V25, V28, V27)`; piso `f11Quad(V1, V2, V3, V9)`, `f11Quad(V9, V4, V5, V10)` y `f11Quad(V10, V6, V7, V8)`.
- **Verticales:** Trasera `f11Quad(V1, V8, V32, V29)`; columna `f11Quad(V12, V20, V27, V24)`; frente base `f11Quad(V6, V7, V22, V18)` y `f11Quad(V2, V3, V15, V14)`; frente brazo `f11Quad(V25, V28, V31, V30)`; muesca `f11Quad(V4, V5, V17, V16)`, `f11Quad(V4, V3, V15, V16)` y `f11Quad(V5, V6, V18, V17)`.
- **Inclinados:** Extremo cercano `f11Quad(V8, V7, V22, V19)`, `f11Quad(V19, V20, V27, V26)`, `f11Quad(V26, V28, V31, V32)`; extremo lejano `f11Quad(V1, V2, V14, V11)`, `f11Quad(V11, V12, V24, V23)`, `f11Quad(V23, V25, V30, V29)`.

##### e) Evidencia Gráfica — Figura 11
![Evidencia Figura 11](capturas/figura11.png)
> *Ángulo recomendado:* Vista isométrica frontal-derecha por defecto (`(4.4, 0, 9)` al frente) destacando la muesca frontal de la base y la convergencia de ambos extremos inclinados.

---

#### 4.1.3 Figura 12 (`02-cotados-y-cuadricula/figura12.h`)

##### a) Planificación, secuencia de construcción (C5) y cálculo matemático (C7)
- **Dimensiones y escala (`÷ 10.0f`):** `X = [0..8.7]`, `Y = [0..4.6]`, `Z = [0..4.8]`.
- **Cálculo de intersecciones por pendiente:** La rampa sube de `(X = 0, Y = 1.5)` a `(X = 4.0, Y = 4.6)`, continuando plano hasta `X = 8.7`:
  $$\text{pend} = \frac{4.6 - 1.5}{4.0} = \frac{3.1}{4.0} = 0.775$$
  Para el túnel en `"T"` invertida (`zT0 = 1.0f`, `zT1 = 3.8f`, `yT0 = 2.3f`, `yT1 = 3.55f`) y la ranura superior (`Z = [2.0..2.8]` hasta `Y = 4.6`):
  $$x_F = \frac{y_{T0} - 1.5}{\text{pend}} = \frac{2.3 - 1.5}{0.775} \approx 1.0323 \qquad x_C = \frac{y_{T1} - 1.5}{\text{pend}} = \frac{3.55 - 1.5}{0.775} \approx 2.6452$$
- **Secuencia de ensamblaje:**
  1. Base (`Y=0`), cara frontal (`Z=4.8`) y trasera (`Z=0`) en rectángulo inferior + trapecio superior, y cara izquierda (`X=0`).
  2. Cara derecha/posterior (`X=8.7`) perforada en `"T"` invertida mediante 5 rectángulos alrededor del hueco.
  3. Rampa inclinada segmentada alrededor de la boca (`0..xF`, `xF..xC` y `xC..4.0`) más techos planos (`X=4.0..8.7`, `Y=4.6`).
  4. Paredes de la ranura superior (`Z=2.0`, `Z=2.8` desde `xC` hasta `8.7`).
  5. Túnel interior: piso (`Y=2.3`), paredes laterales (`Z=1.0, 3.8`) y techo interior (`Y=3.55`).

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Base (`Y=0`):** Gris oscuro `(0.25, 0.25, 0.30)`.
- **Caras externas verticales:** Frontal `(0.85, 0.35, 0.35)`, trasera `(0.75, 0.28, 0.28)`, izquierda `(0.70, 0.25, 0.25)` y derecha `(0.65, 0.22, 0.22)`.
- **Rampa inclinada:** Naranja coral `(0.95, 0.55, 0.35)`.
- **Techos superiores (`Y=4.6`):** Naranja claro `(0.98, 0.70, 0.45)`.
- **Interior del túnel:** Piso `(0.80, 0.45, 0.25)`, paredes laterales `(0.60, 0.20, 0.20)` y techo interior `(0.50, 0.17, 0.17)`.

##### c) Tabla de Coordenadas de Vértices — Figura 12 (C7)

| ID | Expresión en Código | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | `(0.0000, 0.00, 0.0)` | Origen inferior trasero izquierdo |
| `V2` | `(8.7, 0, 0)` | `(8.7000, 0.00, 0.0)` | Esquina inferior trasera derecha |
| `V3` | `(8.7, 0, 4.8)` | `(8.7000, 0.00, 4.8)` | Esquina inferior delantera derecha |
| `V4` | `(0, 0, 4.8)` | `(0.0000, 0.00, 4.8)` | Esquina inferior delantera izquierda |
| `V5` | `(0, 1.5, 0)` | `(0.0000, 1.50, 0.0)` | Arranque trasero de rampa |
| `V6` | `(0, 1.5, 4.8)` | `(0.0000, 1.50, 4.8)` | Arranque delantero de rampa |
| `V7` | `(8.7, 1.5, 0)` | `(8.7000, 1.50, 0.0)` | División trasera `Y = 1.5` |
| `V8` | `(8.7, 1.5, 4.8)` | `(8.7000, 1.50, 4.8)` | División delantera `Y = 1.5` |
| `V9` | `(xF, yT0, 0)` | `(1.0323, 2.30, 0.0)` | Corte rampa con piso túnel (`Z = 0`) |
| `V10` | `(xF, yT0, zT0)` | `(1.0323, 2.30, 1.0)` | Boca inferior túnel (`Z = 1.0`) |
| `V11` | `(xF, yT0, zT1)` | `(1.0323, 2.30, 3.8)` | Boca inferior túnel (`Z = 3.8`) |
| `V12` | `(xF, yT0, 4.8)` | `(1.0323, 2.30, 4.8)` | Corte rampa con piso túnel (`Z = 4.8`) |
| `V13` | `(8.7, yT0, 0)` | `(8.7000, 2.30, 0.0)` | Pared `X=8.7` nivel piso túnel (`Z=0`) |
| `V14` | `(8.7, yT0, zT0)` | `(8.7000, 2.30, 1.0)` | Salida piso túnel (`Z = 1.0`) |
| `V15` | `(8.7, yT0, zT1)` | `(8.7000, 2.30, 3.8)` | Salida piso túnel (`Z = 3.8`) |
| `V16` | `(8.7, yT0, 4.8)` | `(8.7000, 2.30, 4.8)` | Pared `X=8.7` nivel piso túnel (`Z=4.8`) |
| `V17` | `(xC, yT1, 0)` | `(2.6452, 3.55, 0.0)` | Corte rampa con techo túnel (`Z = 0`) |
| `V18` | `(xC, yT1, zT0)` | `(2.6452, 3.55, 1.0)` | Borde superior boca túnel (`Z = 1.0`) |
| `V19` | `(xC, yT1, 2.0)` | `(2.6452, 3.55, 2.0)` | Inicio ranura/tallo (`Z = 2.0`) |
| `V20` | `(xC, yT1, 2.8)` | `(2.6452, 3.55, 2.8)` | Inicio ranura/tallo (`Z = 2.8`) |
| `V21` | `(xC, yT1, zT1)` | `(2.6452, 3.55, 3.8)` | Borde superior boca túnel (`Z = 3.8`) |
| `V22` | `(xC, yT1, 4.8)` | `(2.6452, 3.55, 4.8)` | Corte rampa con techo túnel (`Z = 4.8`) |
| `V23` | `(4.0, yT1, 2.0)` | `(4.0000, 3.55, 2.0)` | Quiebre ranura `X=4.0` (`Z = 2.0`) |
| `V24` | `(4.0, yT1, 2.8)` | `(4.0000, 3.55, 2.8)` | Quiebre ranura `X=4.0` (`Z = 2.8`) |
| `V25` | `(8.7, yT1, 0)` | `(8.7000, 3.55, 0.0)` | Pared `X=8.7` nivel `yT1` (`Z = 0`) |
| `V26` | `(8.7, yT1, zT0)` | `(8.7000, 3.55, 1.0)` | Salida techo túnel (`Z = 1.0`) |
| `V27` | `(8.7, yT1, 2.0)` | `(8.7000, 3.55, 2.0)` | Salida base tallo (`Z = 2.0`) |
| `V28` | `(8.7, yT1, 2.8)` | `(8.7000, 3.55, 2.8)` | Salida base tallo (`Z = 2.8`) |
| `V29` | `(8.7, yT1, zT1)` | `(8.7000, 3.55, 3.8)` | Salida techo túnel (`Z = 3.8`) |
| `V30` | `(8.7, yT1, 4.8)` | `(8.7000, 3.55, 4.8)` | Pared `X=8.7` nivel `yT1` (`Z = 4.8`) |
| `V31` | `(4.0, 4.6, 0)` | `(4.0000, 4.60, 0.0)` | Fin rampa techo (`Z = 0`) |
| `V32` | `(4.0, 4.6, 2.0)` | `(4.0000, 4.60, 2.0)` | Fin rampa borde ranura (`Z = 2.0`) |
| `V33` | `(4.0, 4.6, 2.8)` | `(4.0000, 4.60, 2.8)` | Fin rampa borde ranura (`Z = 2.8`) |
| `V34` | `(4.0, 4.6, 4.8)` | `(4.0000, 4.60, 4.8)` | Fin rampa techo (`Z = 4.8`) |
| `V35` | `(8.7, 4.6, 0)` | `(8.7000, 4.60, 0.0)` | Techo superior derecho (`Z = 0`) |
| `V36` | `(8.7, 4.6, 2.0)` | `(8.7000, 4.60, 2.0)` | Techo borde ranura (`X=8.7, Z=2.0`) |
| `V37` | `(8.7, 4.6, 2.8)` | `(8.7000, 4.60, 2.8)` | Techo borde ranura (`X=8.7, Z=2.8`) |
| `V38` | `(8.7, 4.6, 4.8)` | `(8.7000, 4.60, 4.8)` | Techo superior derecho (`Z = 4.8`) |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Todas las caras se construyen con `f12Quad(...)` dentro de bloques `glBegin(GL_QUADS)`:
- **Envolvente:** Base `f12Quad(V1, V2, V3, V4)`; frente `f12Quad(V4, V3, V8, V6)` + `f12Quad(V6, V8, V38, V34)`; trasera `f12Quad(V1, V2, V7, V5)` + `f12Quad(V5, V7, V35, V31)`; izquierda `f12Quad(V1, V4, V6, V5)`.
- **Pared posterior `X=8.7`:** `f12Quad(V2, V3, V16, V13)`, `f12Quad(V13, V14, V26, V25)`, `f12Quad(V15, V16, V30, V29)`, `f12Quad(V25, V27, V36, V35)` y `f12Quad(V28, V30, V38, V37)`.
- **Rampa y techos:** `f12Quad(V5, V6, V12, V9)`, `f12Quad(V9, V10, V18, V17)`, `f12Quad(V11, V12, V22, V21)`, `f12Quad(V17, V19, V32, V31)`, `f12Quad(V20, V22, V34, V33)`, `f12Quad(V31, V32, V36, V35)` y `f12Quad(V33, V34, V38, V37)`.
- **Ranura superior (tallo):** Tramo inclinado `f12Quad(V19, V23, V32, V19)` y `f12Quad(V20, V24, V33, V20)` (cuadriláteros degenerados en triángulo para cerrar la cuña bajo la pendiente), más tramo recto `f12Quad(V23, V27, V36, V32)` y `f12Quad(V24, V28, V37, V33)`.
- **Túnel (base ancha):** Piso `f12Quad(V10, V14, V15, V11)`, paredes `f12Quad(V10, V14, V26, V18)` y `f12Quad(V11, V15, V29, V21)`, y techo interior `f12Quad(V18, V26, V27, V19)` y `f12Quad(V20, V28, V29, V21)`.

##### e) Evidencia Gráfica — Figura 12
![Evidencia Figura 12](capturas/figura12.png)
> *Ángulo recomendado:* Vista frontal-izquierda enfocando la boca del túnel sobre la rampa y vista trasera rotada hacia `X = 8.7` mostrando el perfil pasante en `"T"` invertida.

---

### 4.2 Bloque 1 — Figuras Cotadas (`01-cotados/`)

> **[PENDIENTE DE COMPLETAR POR INTEGRANTE DEL BLOQUE 1 — FIGURAS 01, 02 Y 10]**

#### 4.2.1 Figura 01 (`01-cotados/figura01.h`)
*(Nota: Actualmente `figura01.h` contiene únicamente un cuadro `GL_QUADS` temporal de `2 x 2` en `Z = 0`.)*

- **a) Planificación y secuencia de construcción (C5):** `[Completar dimensiones totales, factor de escala (÷ 10.0f o unidades directas) y orden de ensamblaje.]`
- **b) Descomposición geométrica y código de colores (C3, C6, C2):** `[Completar división en planos horizontales, verticales e inclinados y paleta RGB.]`
- **c) Tabla de Coordenadas de Vértices — Figura 01 (C7):**

| ID | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- |
| `V1` | `[Completar]` | `[Completar]` |
| `V2` | `[Completar]` | `[Completar]` |
| `V3` | `[Completar]` | `[Completar]` |

- **d) Construcción de Caras e Instrucciones OpenGL (C11):** `[Completar agrupación de vértices en GL_QUADS, GL_TRIANGLES y GL_LINES.]`
- **e) Evidencia Gráfica — Figura 01:**
  ![Evidencia Figura 01](capturas/figura01.png)
  > *Ángulo recomendado:* Vista isométrica por defecto (`R`) mostrando la pieza completa junto a los ejes locales.

---

#### 4.2.2 Figura 02 (`01-cotados/figura02.h`)

- **a) Planificación y secuencia de construcción (C5):** `[Completar dimensiones totales, factor de escala y orden de ensamblaje.]`
- **b) Descomposición geométrica y código de colores (C3, C6, C2):** `[Completar división en planos horizontales, verticales e inclinados y paleta RGB.]`
- **c) Tabla de Coordenadas de Vértices — Figura 02 (C7):**

| ID | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- |
| `V1` | `[Completar]` | `[Completar]` |
| `V2` | `[Completar]` | `[Completar]` |
| `V3` | `[Completar]` | `[Completar]` |

- **d) Construcción de Caras e Instrucciones OpenGL (C11):** `[Completar agrupación de vértices en GL_QUADS, GL_TRIANGLES y GL_LINES.]`
- **e) Evidencia Gráfica — Figura 02:**
  ![Evidencia Figura 02](capturas/figura02.png)
  > *Ángulo recomendado:* Vista isométrica por defecto (`R`) evidenciando las caras frontales, superiores y cortes internos.

---

#### 4.2.3 Figura 10 (`01-cotados/figura10.h`)

- **a) Planificación y secuencia de construcción (C5):** `[Completar dimensiones totales, factor de escala y orden de ensamblaje.]`
- **b) Descomposición geométrica y código de colores (C3, C6, C2):** `[Completar división en planos horizontales, verticales e inclinados y paleta RGB.]`
- **c) Tabla de Coordenadas de Vértices — Figura 10 (C7):**

| ID | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- |
| `V1` | `[Completar]` | `[Completar]` |
| `V2` | `[Completar]` | `[Completar]` |
| `V3` | `[Completar]` | `[Completar]` |

- **d) Construcción de Caras e Instrucciones OpenGL (C11):** `[Completar agrupación de vértices en GL_QUADS, GL_TRIANGLES y GL_LINES.]`
- **e) Evidencia Gráfica — Figura 10:**
  ![Evidencia Figura 10](capturas/figura10.png)
  > *Ángulo recomendado:* Vista isométrica frontal-derecha mostrando las cotas principales y cortes del sólido.

---

### 4.3 Bloque 3 — Figuras de Cuadrícula Simétrica (`03-cuadricula-simetrica/`)

#### 4.3.1 Figura 04 (`03-cuadricula-simetrica/figura04.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** `X = [0..4]`, `Y = [0..4]`, `Z = [0..4]` en unidades de cuadrícula simétrica (`ANCHO = 4.0f`). La función auxiliar `fig4::v(p, q, h)` mapea `glVertex3f(p, h, ANCHO - q)`.
- **Secuencia de ensamblaje:**
  1. **Paredes laterales simétricas:** Se construyen dos muros paralelos idénticos en `X = [0..1]` y `X = [3..4]` mediante el perfil pentagonal `PARED[5]`.
  2. **Puente central ranurado:** Entre `X = 1` y `X = 3` se ensambla el puente (`PUENTE[12]`) que asciende en rampa con una ranura simétrica en `"V"` centrada en `X = 2`.
  3. **Aristas de contorno:** Sobre `GL_POLYGON_OFFSET_FILL` (`1.0f, 1.0f`), se dibujan las aristas negras (`glLineWidth(2.0f)`) de ambas paredes y del puente.

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Tapas de paredes (`X = 0, 1, 3, 4`):** Gris azulado claro `glColor3f(0.75f, 0.78f, 0.85f)`.
- **Cantos de paredes y caras del puente (`PALETA[6]`):**
  - Rojo `(0.85, 0.25, 0.25)`: caras traseras del puente (`CARAS[4..5]`) y cantos `i=0`.
  - Azul `(0.25, 0.45, 0.85)`: base del puente (`CARAS[6]`) y cantos `i=1`.
  - Verde `(0.30, 0.75, 0.40)`: rampa frontal en dos mitades (`CARAS[0..1]`) y cantos `i=2`.
  - Naranja `(0.90, 0.65, 0.20)`: cara derecha de la ranura en V (`CARAS[3]`) y cantos `i=3`.
  - Violeta `(0.60, 0.35, 0.75)`: cantos inclinados de las paredes (`i=4`).
  - Celeste `(0.30, 0.75, 0.80)`: cara izquierda de la ranura en V (`CARAS[2]`).

##### c) Tabla de Coordenadas de Vértices — Figura 04 (C7)

**Vértices de las paredes (`PARED[5]` mapeado con `(p, h, 4 - q)` para `p ∈ {0, 1, 3, 4}`):**

| ID | Coordenada `(p, q, h)` | Coordenada OpenGL `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- | :--- |
| `W0(p)` | `(p, 0, 0)` | `(p, 0.0, 4.0)` | Esquina inferior frontal de pared |
| `W1(p)` | `(p, 4, 0)` | `(p, 0.0, 0.0)` | Esquina inferior trasera de pared |
| `W2(p)` | `(p, 4, 4)` | `(p, 4.0, 0.0)` | Esquina superior trasera de pared |
| `W3(p)` | `(p, 3, 4)` | `(p, 4.0, 1.0)` | Inicio superior de chaflán de pared |
| `W4(p)` | `(p, 0, 1)` | `(p, 1.0, 4.0)` | Quiebre frontal inferior de pared |

**Vértices del puente central (`PUENTE[12]` mapeado a `(X, Y, Z = 4 - q)`):**

| ID | `(p, q, h)` | Coordenada OpenGL `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- | :--- |
| `P0` | `(1, 1, 1)` | `(1.0, 1.0, 3.0)` | Pie de la rampa, izquierda |
| `P1` | `(2, 1, 1)` | `(2.0, 1.0, 3.0)` | Pie de la rampa, centro |
| `P2` | `(3, 1, 1)` | `(3.0, 1.0, 3.0)` | Pie de la rampa, derecha |
| `P3` | `(1, 3, 3)` | `(1.0, 3.0, 1.0)` | Borde de la V sobre rampa, izquierda |
| `P4` | `(2, 2, 2)` | `(2.0, 2.0, 2.0)` | Punta de la V sobre la rampa |
| `P5` | `(3, 3, 3)` | `(3.0, 3.0, 1.0)` | Borde de la V sobre rampa, derecha |
| `P6` | `(1, 4, 3)` | `(1.0, 3.0, 0.0)` | Atrás arriba, izquierda |
| `P7` | `(2, 4, 2)` | `(2.0, 2.0, 0.0)` | Atrás, fondo de la V |
| `P8` | `(3, 4, 3)` | `(3.0, 3.0, 0.0)` | Atrás arriba, derecha |
| `P9` | `(1, 4, 1)` | `(1.0, 1.0, 0.0)` | Atrás abajo, izquierda |
| `P10` | `(2, 4, 1)` | `(2.0, 1.0, 0.0)` | Atrás abajo, centro |
| `P11` | `(3, 4, 1)` | `(3.0, 1.0, 0.0)` | Atrás abajo, derecha |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
- **Paredes (`fig4::pared`):** Tapas pentagonales convexas en `p0` y `p1` con `GL_POLYGON` (`W0..W4`) y 5 cantos perimetrales con `GL_QUADS` conectando `p0` y `p1`.
- **Puente (`fig4::puente`, `GL_QUADS`):** La rampa y la cara trasera se dividen en mitades para mantener convexidad: rampa `{P0, P1, P4, P3}` y `{P1, P2, P5, P4}`; ranura en V `{P3, P4, P7, P6}` y `{P4, P5, P8, P7}`; cara trasera `{P9, P10, P7, P6}` y `{P10, P11, P8, P7}`; base `{P0, P2, P11, P9}`.
- **Aristas (`GL_LINE_LOOP` y `GL_LINES`):** `aristasPared` traza los bucles pentagonales y uniones transversales; `aristasPuente` dibuja las 11 aristas de `ARISTAS[11]`.

##### e) Evidencia Gráfica — Figura 04
![Evidencia Figura 04](capturas/figura04.png)
> *Ángulo recomendado:* Vista isométrica frontal-superior para visualizar la simetría entre ambas paredes laterales y la ranura en `"V"` del puente central.

---

#### 4.3.2 Figura 06 (`03-cuadricula-simetrica/figura06.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** Grilla de `0..3` en `(d, w, h)` multiplicada por `ESCALA = 1.5f`, dando un cubo envolvente de **`4.5 x 4.5 x 4.5`** (`X = d*1.5`, `Y = h*1.5`, `Z = (3-w)*1.5`).
- **Secuencia de ensamblaje:**
  1. Se indexan los 28 vértices del sólido (`V[28]`) cubriendo la torre trasera (`d = 0..1`), los costados simétricos (`w = 0..1` y `w = 2..3`) y el canal central (`w = 1..2`).
  2. Se renderizan las `N_CARAS = 23` caras poligonales convexas (de 3, 4 y 5 vértices) en orden de paleta, cerrando base, respaldos, rampas y paredes internas del canal.
  3. Se trazan las `N_ARISTAS = 42` aristas negras con `GL_LINES` (`glLineWidth(2.0f)`) usando `GL_POLYGON_OFFSET_FILL`.

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Color `0` — Rojo suave `(0.88f, 0.55f, 0.55f)`:** 9 caras laterales paralelas al plano X-Y (pentágonos, rectángulos y triángulos en `w = 0, 1, 2, 3`).
- **Color `1` — Celeste `(0.55f, 0.78f, 0.80f)`:** 5 caras verticales frontales/traseras (`d = 0, 1, 3`).
- **Color `2` — Verde `(0.55f, 0.80f, 0.55f)`:** 4 caras inclinadas/horizontales de rampa y escalón (`V3-V2-V15-V16`, `V21-V20-V9-V10`, `V15-V18-V23-V20`, `V4-V3-V27-V25`).
- **Color `3` — Violeta `(0.58f, 0.55f, 0.88f)`:** 5 caras de base, tope superior, piso del canal y planos bajos (`V2-V6-V17-V15`, `V20-V22-V13-V9`, `V14-V15-V20-V19`, `V25-V27-V26-V24`, `V0-V5-V12-V7`).

##### c) Tabla de Coordenadas de Vértices — Figura 06 (C7)

| ID | `(d, w, h)` | Coordenada OpenGL `(X, Y, Z)` | ID | `(d, w, h)` | Coordenada OpenGL `(X, Y, Z)` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `V0` | `(0, 0, 0)` | `(0.0, 0.0, 4.5)` | `V14` | `(1, 1, 1)` | `(1.5, 1.5, 3.0)` |
| `V1` | `(2, 0, 0)` | `(3.0, 0.0, 4.5)` | `V15` | `(2, 1, 1)` | `(3.0, 1.5, 3.0)` |
| `V2` | `(2, 0, 1)` | `(3.0, 1.5, 4.5)` | `V16` | `(1, 1, 2)` | `(1.5, 3.0, 3.0)` |
| `V3` | `(1, 0, 2)` | `(1.5, 3.0, 4.5)` | `V17` | `(3, 1, 1)` | `(4.5, 1.5, 3.0)` |
| `V4` | `(0, 0, 2)` | `(0.0, 3.0, 4.5)` | `V18` | `(3, 1, 0)` | `(4.5, 0.0, 3.0)` |
| `V5` | `(3, 0, 0)` | `(4.5, 0.0, 4.5)` | `V19` | `(1, 2, 1)` | `(1.5, 1.5, 1.5)` |
| `V6` | `(3, 0, 1)` | `(4.5, 1.5, 4.5)` | `V20` | `(2, 2, 1)` | `(3.0, 1.5, 1.5)` |
| `V7` | `(0, 3, 0)` | `(0.0, 0.0, 0.0)` | `V21` | `(1, 2, 2)` | `(1.5, 3.0, 1.5)` |
| `V8` | `(2, 3, 0)` | `(3.0, 0.0, 0.0)` | `V22` | `(3, 2, 1)` | `(4.5, 1.5, 1.5)` |
| `V9` | `(2, 3, 1)` | `(3.0, 1.5, 0.0)` | `V23` | `(3, 2, 0)` | `(4.5, 0.0, 1.5)` |
| `V10` | `(1, 3, 2)` | `(1.5, 3.0, 0.0)` | `V24` | `(0, 3, 3)` | `(0.0, 4.5, 0.0)` |
| `V11` | `(0, 3, 2)` | `(0.0, 3.0, 0.0)` | `V25` | `(0, 1, 3)` | `(0.0, 4.5, 3.0)` |
| `V12` | `(3, 3, 0)` | `(4.5, 0.0, 0.0)` | `V26` | `(1, 3, 3)` | `(1.5, 4.5, 0.0)` |
| `V13` | `(3, 3, 1)` | `(4.5, 1.5, 0.0)` | `V27` | `(1, 1, 3)` | `(1.5, 4.5, 3.0)` |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Todas las caras se dibujan mediante un bucle sobre `CARAS[23]` usando `glBegin(GL_POLYGON)` y `fig6::v(...)`:
- **Caras de 5 vértices (pentágonos convexos):** `{0,1,2,3,4}` (lateral frontal `w=0`), `{7,8,9,10,11}` (lateral trasero `w=3`) y `{0,7,24,25,4}` (espalda `d=0`).
- **Caras de 3 vértices (triángulos internos del canal):** `{14,15,16}`, `{15,17,18}`, `{19,20,21}` y `{20,22,23}`.
- **Caras de 4 vértices (16 cuadriláteros):** Bases y topes (`{0,5,12,7}`, `{25,27,26,24}`), rampas y escalones (`{3,2,15,16}`, `{2,6,17,15}`, `{21,20,9,10}`, `{20,22,13,9}`, `{4,3,27,25}`), fondo del canal (`{14,15,20,19}`, `{15,18,23,20}`), y frentes/laterales restantes (`{1,5,6,2}`, `{8,12,13,9}`, `{3,10,26,27}`, `{14,19,21,16}`, `{5,18,17,6}`, `{23,12,13,22}`, `{11,10,26,24}`).
- **Aristas:** `glBegin(GL_LINES)` recorre los 42 pares de `ARISTAS[42]`.

##### e) Evidencia Gráfica — Figura 06
![Evidencia Figura 06](capturas/figura06.png)
> *Ángulo recomendado:* Vista isométrica frontal-derecha mostrando el bloque alto trasero, las rampas simétricas y el canal central inferior.

---

#### 4.3.3 Figura 08 (`03-cuadricula-simetrica/figura08.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** Prisma extruido de **`5 x 6 x 5`** en unidades enteras (`X = [0..5]`, `Y = [0..6]`, `Z = [0..5]`, `LARGO = 5.0f`).
- **Secuencia de ensamblaje:**
  1. **Definición del perfil simétrico (`PERFIL[18]`):** Se define en el plano `Z-Y` un polígono cerrado de 18 vértices con ranura inferior (`1 x 1`), ranura superior (`3 x 1` entre dos rieles de `1`) y dos muescas laterales en `"V"` (`Y = 2..4`, profundidad `1`).
  2. **Partición convexa de tapas (`TAPA[11]`):** Al ser un perfil cóncavo, las tapas en `X = 0` y `X = 5` se subdividen en 11 piezas convexas (7 rectángulos y 4 triángulos).
  3. **Extrusión lateral:** Se conecta cada par de vértices consecutivos del perfil entre `X = 0` y `X = 5` mediante 18 cuadriláteros.
  4. **Aristas:** `GL_LINE_LOOP` sobre ambos perfiles extremos y `GL_LINES` en las 18 aristas longitudinales.

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Tapa trasera (`X = 0`):** Gris medio `glColor3f(0.55f, 0.55f, 0.60f)`.
- **Tapa frontal (`X = 5`):** Gris azulado claro `glColor3f(0.75f, 0.78f, 0.85f)`.
- **Paredes longitudinales (`18` caras):** Asignación cíclica `PALETA[i % 6]` (rojo, azul, verde, naranja, violeta, celeste) para distinguir cada bisel, ranura y muesca en V.
- **Aristas negras:** `glColor3f(0.0f, 0.0f, 0.0f)` con `glLineWidth(2.0f)` y `GL_POLYGON_OFFSET_FILL`.

##### c) Tabla de Coordenadas de Vértices — Figura 08 (C7)

**Vértices del contorno del perfil (`PERFIL[18]`, extruidos en `X = 0.0` y `X = 5.0`):**

| Índice | `(Z, Y)` en Perfil | Tapa `X = 0` | Tapa `X = 5` | Ubicación en el Perfil Simétrico |
| :--- | :--- | :--- | :--- | :--- |
| `P0` | `(0, 0)` | `(0, 0, 0)` | `(5, 0, 0)` | Base esquina `Z = 0` |
| `P1` | `(2, 0)` | `(0, 0, 2)` | `(5, 0, 2)` | Inicio ranura inferior |
| `P2` | `(2, 1)` | `(0, 1, 2)` | `(5, 1, 2)` | Techo ranura inferior (`Z = 2`) |
| `P3` | `(3, 1)` | `(0, 1, 3)` | `(5, 1, 3)` | Techo ranura inferior (`Z = 3`) |
| `P4` | `(3, 0)` | `(0, 0, 3)` | `(5, 0, 3)` | Fin ranura inferior |
| `P5` | `(5, 0)` | `(0, 0, 5)` | `(5, 0, 5)` | Base esquina `Z = 5` |
| `P6` | `(5, 2)` | `(0, 2, 5)` | `(5, 2, 5)` | Inicio muesca V derecha |
| `P7` | `(4, 3)` | `(0, 3, 4)` | `(5, 3, 4)` | Vértice interno muesca V derecha |
| `P8` | `(5, 4)` | `(0, 4, 5)` | `(5, 4, 5)` | Fin muesca V derecha |
| `P9` | `(5, 6)` | `(0, 6, 5)` | `(5, 6, 5)` | Riel superior derecho (`Z = 5`) |
| `P10` | `(4, 6)` | `(0, 6, 4)` | `(5, 6, 4)` | Borde derecho ranura superior |
| `P11` | `(4, 5)` | `(0, 5, 4)` | `(5, 5, 4)` | Fondo derecho ranura superior |
| `P12` | `(1, 5)` | `(0, 5, 1)` | `(5, 5, 1)` | Fondo izquierdo ranura superior |
| `P13` | `(1, 6)` | `(0, 6, 1)` | `(5, 6, 1)` | Borde izquierdo ranura superior |
| `P14` | `(0, 6)` | `(0, 6, 0)` | `(5, 6, 0)` | Riel superior izquierdo (`Z = 0`) |
| `P15` | `(0, 4)` | `(0, 4, 0)` | `(5, 4, 0)` | Fin muesca V izquierda |
| `P16` | `(1, 3)` | `(0, 3, 1)` | `(5, 3, 1)` | Vértice interno muesca V izquierda |
| `P17` | `(0, 2)` | `(0, 2, 0)` | `(5, 2, 0)` | Inicio muesca V izquierda |

*(Vértices interiores auxiliares para la partición convexa `TAPA[11]`: `(x, 1, 0)`, `(x, 1, 5)`, `(x, 2, 1)`, `(x, 2, 4)`, `(x, 4, 1)`, `(x, 4, 4)`, `(x, 5, 0)` y `(x, 5, 5)` en `x ∈ {0, 5}`.)*

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
- **Tapas (`fig8::dibujarTapas`, `GL_POLYGON`):** Para `px = 0.0` y `px = 5.0`, itera las 11 piezas de `TAPA[11]`: 2 patas inferiores (`{0,0}-{2,0}-{2,1}-{0,1}` y `{3,0}-{5,0}-{5,1}-{3,1}`), franja `Y=1..2`, núcleo central `Z=1..4, Y=2..4`, 4 triángulos flanqueando las muescas en V, franja `Y=4..5` y los 2 rieles superiores `Y=5..6`.
- **Paredes (`fig8::dibujarParedes`, `GL_QUADS`):** Conecta cada arista `PERFIL[i] -> PERFIL[(i+1)%18]` entre `x = 0` y `x = 5`.
- **Aristas (`fig8::dibujarAristas`):** Dos `GL_LINE_LOOP` de 18 vértices en `x = 0` y `x = 5`, más 18 segmentos `GL_LINES` paralelos a `X`.

##### e) Evidencia Gráfica — Figura 08
![Evidencia Figura 08](capturas/figura08.png)
> *Ángulo recomendado:* Vista isométrica frontal-superior mostrando el perfil completo en `X = 5` junto con la extrusión longitudinal de las ranuras y muescas en `"V"`.

---

### 4.4 Bloque 4 — Figuras de Cuadrícula Escalonada (`04-cuadricula-escalonada/`)

#### 4.4.1 Figura 05 (`04-cuadricula-escalonada/figura05.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** `X = [0..6]`, `Y = [0..6]`, `Z = [0..6]` en **unidades enteras de cuadrícula (`1:1`)**, con niveles escalonados en `Y = 0, 2, 4, 6`.
- **Secuencia de ensamblaje:**
  1. **Horizontales por nivel:** Base `6 x 6` (`Y=0`), dos triángulos frontales en `Y=2`, plataforma media en `Y=4` (2 quads + 2 triángulos ajustados a los chaflanes) y techos de las dos torres traseras en `Y=6`.
  2. **Verticales envolventes:** Frente `Z=6` (franja baja + columna central `Y=2..4`), laterales escalonados `X=6` y `X=0` (3 tramos cada uno), espalda `Z=0` y frente de las torres `Z=2` (con corte en V hacia `(3,4)`).
  3. **Inclinados:** Chaflanes frontales izquierdo y derecho (`Y=2..4`) y las dos pendientes del valle superior entre las torres (`Y=4..6`).
  4. **Aristas:** Trazadas por nivel (`Y = 0, 2, 4, 6`), verticales y diagonales del valle mediante `f5Linea` (`GL_LINES`).

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Caras horizontales (Azul):** `glColor3f(0.25f, 0.55f, 0.85f)`.
- **Caras verticales (Amarillo):** `glColor3f(0.90f, 0.78f, 0.30f)`.
- **Caras inclinadas (Morado):** `glColor3f(0.65f, 0.40f, 0.80f)`.
- **Aristas negras:** `glColor3f(0.05f, 0.05f, 0.05f)`, `glLineWidth(1.5f)` con `GL_POLYGON_OFFSET_FILL`.

##### c) Tabla de Coordenadas de Vértices — Figura 05 (C7)

| ID | Coordenada `(X, Y, Z)` | ID | Coordenada `(X, Y, Z)` | Ubicación por Nivel |
| :--- | :--- | :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | `V17` | `(3, 4, 2)` | Base (`V1–V4`) / Valle (`V17`) |
| `V2` | `(6, 0, 0)` | `V18` | `(6, 4, 2)` | Nivel `Y = 0` / Nivel `Y = 4, Z = 2` |
| `V3` | `(6, 0, 6)` | `V19` | `(0, 4, 4)` | Nivel `Y = 0` / Plataforma `Y = 4, Z = 4` |
| `V4` | `(0, 0, 6)` | `V20` | `(2, 4, 4)` | Nivel `Y = 0` / Plataforma `Y = 4, Z = 4` |
| `V5` | `(0, 2, 0)` | `V21` | `(4, 4, 4)` | Nivel `Y = 2` / Plataforma `Y = 4, Z = 4` |
| `V6` | `(0, 2, 4)` | `V22` | `(6, 4, 4)` | Nivel `Y = 2` / Plataforma `Y = 4, Z = 4` |
| `V7` | `(0, 2, 6)` | `V23` | `(2, 4, 6)` | Nivel `Y = 2` / Tope chaflán izq `Y = 4` |
| `V8` | `(2, 2, 6)` | `V24` | `(4, 4, 6)` | Nivel `Y = 2` / Tope chaflán der `Y = 4` |
| `V9` | `(4, 2, 6)` | `V25` | `(0, 6, 0)` | Nivel `Y = 2` / Torre izq `Y = 6, Z = 0` |
| `V10` | `(6, 2, 6)` | `V26` | `(2, 6, 0)` | Nivel `Y = 2` / Torre izq `Y = 6, Z = 0` |
| `V11` | `(6, 2, 4)` | `V27` | `(4, 6, 0)` | Nivel `Y = 2` / Torre der `Y = 6, Z = 0` |
| `V12` | `(6, 2, 0)` | `V28` | `(6, 6, 0)` | Nivel `Y = 2` / Torre der `Y = 6, Z = 0` |
| `V13` | `(0, 4, 0)` | `V29` | `(0, 6, 2)` | Nivel `Y = 4` / Torre izq `Y = 6, Z = 2` |
| `V14` | `(3, 4, 0)` | `V30` | `(2, 6, 2)` | Fondo valle `Z = 0` / Torre izq `Z = 2` |
| `V15` | `(6, 4, 0)` | `V31` | `(4, 6, 2)` | Nivel `Y = 4` / Torre der `Y = 6, Z = 2` |
| `V16` | `(0, 4, 2)` | `V32` | `(6, 6, 2)` | Nivel `Y = 4` / Torre der `Y = 6, Z = 2` |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Se utilizan `f5Quad` (`GL_QUADS`) y `f5Tri` (`GL_TRIANGLES`):
- **Horizontales:** Base `f5Quad(V1, V2, V3, V4)`; escalones `Y=2` con `f5Tri(V10, V9, V11)` y `f5Tri(V7, V8, V6)`; plataforma `Y=4` con `f5Quad(V16, V18, V22, V19)`, `f5Quad(V20, V21, V24, V23)`, `f5Tri(V21, V22, V24)` y `f5Tri(V19, V20, V23)`; torres `Y=6` con `f5Quad(V25, V26, V30, V29)` y `f5Quad(V27, V28, V32, V31)`.
- **Verticales:** Frente `f5Quad(V4, V3, V10, V7)` y `f5Quad(V8, V9, V24, V23)`; derecha `f5Quad(V2, V3, V10, V12)`, `f5Quad(V12, V11, V22, V15)` y `f5Quad(V15, V18, V32, V28)`; izquierda `f5Quad(V1, V4, V7, V5)`, `f5Quad(V5, V6, V19, V13)` y `f5Quad(V13, V16, V29, V25)`; atrás `f5Quad(V1, V2, V15, V13)`, `f5Quad(V13, V14, V26, V25)` y `f5Quad(V14, V15, V28, V27)`; frente de torres `f5Quad(V16, V17, V30, V29)` y `f5Quad(V17, V18, V32, V31)`.
- **Inclinadas:** Chaflanes `f5Quad(V9, V11, V22, V24)` y `f5Quad(V6, V8, V23, V19)`; pendientes del valle superior `f5Quad(V26, V30, V17, V14)` y `f5Quad(V27, V14, V17, V31)`.

##### e) Evidencia Gráfica — Figura 05
![Evidencia Figura 05](capturas/figura05.png)
> *Ángulo recomendado:* Vista isométrica por defecto (`R`) mostrando los tres escalones de altura, los dos chaflanes frontales y el valle en `"V"` entre las torres superiores.

---

#### 4.4.2 Figura 07 (`04-cuadricula-escalonada/figura07.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** `X = [0..5]`, `Y = [0..6]`, `Z = [0..4]` en **unidades enteras de cuadrícula (`1:1`)**.
- **Secuencia de ensamblaje:**
  1. **Horizontales:** Base (`Y=0`) compuesta por un trapecio trasero (`Z=0..1`) y el rectángulo delantero (`X=1..4, Z=1..4`), más el tope trapezoidal superior (`Y=6`).
  2. **Verticales:** Espalda (`Z=0`), frente inferior (`Z=4`), frentes de placa (`Z=1`, flanqueando el nervio central), laterales de rampas (`X=1, 4`) y los dos costados triangulares del nervio central (`X=2, 3`).
  3. **Inclinados:** Chaflanes laterales de la placa trasera (`X=0..1` y `X=4..5`), dos rampas laterales (`Y=1..3`) y el nervio central inclinado (`Y=1..6`).
  4. **Aristas:** Trazadas por niveles (`Y = 0, 1, 3, 6`), verticales y diagonales mediante `f7Linea` (`GL_LINES`).

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Caras horizontales (Azul):** `glColor3f(0.25f, 0.55f, 0.85f)`.
- **Caras verticales (Amarillo):** `glColor3f(0.90f, 0.78f, 0.30f)`.
- **Caras inclinadas (Morado):** `glColor3f(0.65f, 0.40f, 0.80f)`.
- **Aristas negras:** `glColor3f(0.05f, 0.05f, 0.05f)`, `glLineWidth(1.5f)` con `GL_POLYGON_OFFSET_FILL`.

##### c) Tabla de Coordenadas de Vértices — Figura 07 (C7)

| ID | Coordenada `(X, Y, Z)` | Ubicación Geométrica |
| :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | Origen inferior trasero izquierdo |
| `V2` | `(5, 0, 0)` | Esquina inferior trasera derecha |
| `V3` | `(1, 0, 1)` | Base quiebre chaflán izquierdo (`Z = 1`) |
| `V4` | `(4, 0, 1)` | Base quiebre chaflán derecho (`Z = 1`) |
| `V5` | `(1, 0, 4)` | Base delantera izquierda (`Z = 4`) |
| `V6` | `(4, 0, 4)` | Base delantera derecha (`Z = 4`) |
| `V7` | `(1, 1, 4)` | Pie rampa izquierda (`Z = 4`) |
| `V8` | `(2, 1, 4)` | Pie izquierdo nervio central (`Z = 4`) |
| `V9` | `(3, 1, 4)` | Pie derecho nervio central (`Z = 4`) |
| `V10` | `(4, 1, 4)` | Pie rampa derecha (`Z = 4`) |
| `V11` | `(1, 3, 1)` | Tope rampa izquierda (`Z = 1`) |
| `V12` | `(2, 3, 1)` | Encuentro rampa izquierda con nervio (`Z = 1`) |
| `V13` | `(3, 3, 1)` | Encuentro rampa derecha con nervio (`Z = 1`) |
| `V14` | `(4, 3, 1)` | Tope rampa derecha (`Z = 1`) |
| `V15` | `(0, 6, 0)` | Techo esquina trasera izquierda |
| `V16` | `(5, 6, 0)` | Techo esquina trasera derecha |
| `V17` | `(1, 6, 1)` | Techo quiebre chaflán izquierdo (`Z = 1`) |
| `V18` | `(2, 6, 1)` | Tope superior izquierdo nervio central (`Z = 1`) |
| `V19` | `(3, 6, 1)` | Tope superior derecho nervio central (`Z = 1`) |
| `V20` | `(4, 6, 1)` | Techo quiebre chaflán derecho (`Z = 1`) |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
- **Horizontales (`f7Quad`):** Base `f7Quad(V1, V2, V4, V3)` y `f7Quad(V3, V4, V6, V5)`; tope superior `f7Quad(V15, V16, V20, V17)`.
- **Verticales:** Espalda `f7Quad(V1, V2, V16, V15)`; frente inferior `f7Quad(V5, V6, V10, V7)`; placa frontal `f7Quad(V11, V12, V18, V17)` y `f7Quad(V13, V14, V20, V19)`; laterales de rampa `f7Quad(V3, V5, V7, V11)` y `f7Quad(V4, V6, V10, V14)`; costados triangulares del nervio central con `f7Tri(V8, V12, V18)` y `f7Tri(V9, V13, V19)`.
- **Inclinadas (`f7Quad`):** Chaflanes traseros `f7Quad(V1, V3, V17, V15)` y `f7Quad(V4, V2, V16, V20)`; rampas laterales `f7Quad(V7, V8, V12, V11)` y `f7Quad(V9, V10, V14, V13)`; nervio central `f7Quad(V8, V9, V19, V18)`.

##### e) Evidencia Gráfica — Figura 07
![Evidencia Figura 07](capturas/figura07.png)
> *Ángulo recomendado:* Vista isométrica frontal-derecha enfocando el nervio central ascendente, las dos rampas laterales y los chaflanes traseros de la placa.

---

#### 4.4.3 Figura 09 (`04-cuadricula-escalonada/figura09.h`)

##### a) Planificación y secuencia de construcción (C5)
- **Dimensiones y escala:** `X = [0..4]`, `Y = [0..4]`, `Z = [0..4]` en **unidades enteras de cuadrícula (`1:1`)**.
- **Secuencia de ensamblaje:**
  1. **Horizontales:** Base `4 x 4` (`Y=0`), plataforma intermedia escalonada en `Y=1` (dividida en 3 rectángulos formando la lengua frontal `X=[2..3]`), y techos de las dos torres posteriores en `Y=4` (`X=[0..1]` y `X=[3..4]`).
  2. **Verticales:** Espalda (`Z=0` en 3 bloques), costados exteriores (`X=0` y `X=4`), cara frontal (`Z=4` con un rectángulo central y dos triángulos laterales bajo los chaflanes), triángulos internos en `Z=2` y caras interiores de ambas torres (`X=1, 3` y `Z=1`).
  3. **Inclinados:** Chaflanes frontales asimétricos izquierdo (`X=0..2`) y derecho (`X=3..4`) entre `Y=0` e `Y=1`.
  4. **Aristas:** Trazadas por nivel (`Y = 0, 1, 4`), verticales y diagonales mediante `f9Linea` (`GL_LINES`).

##### b) Descomposición geométrica y código de colores (C3, C6, C2)
- **Caras horizontales (Azul):** `glColor3f(0.25f, 0.55f, 0.85f)`.
- **Caras verticales (Amarillo):** `glColor3f(0.90f, 0.78f, 0.30f)`.
- **Caras inclinadas (Morado):** `glColor3f(0.65f, 0.40f, 0.80f)`.
- **Aristas negras:** `glColor3f(0.05f, 0.05f, 0.05f)`, `glLineWidth(1.5f)` con `GL_POLYGON_OFFSET_FILL`.

##### c) Tabla de Coordenadas de Vértices — Figura 09 (C7)

| ID | Coordenada `(X, Y, Z)` | ID | Coordenada `(X, Y, Z)` | Ubicación por Nivel |
| :--- | :--- | :--- | :--- | :--- |
| `V1` | `(0, 0, 0)` | `V16` | `(4, 1, 1)` | Base (`V1`) / Nivel `Y = 1` |
| `V2` | `(4, 0, 0)` | `V17` | `(0, 1, 2)` | Nivel `Y = 0` / Nivel `Y = 1, Z = 2` |
| `V3` | `(0, 0, 2)` | `V18` | `(2, 1, 2)` | Inicio chaflán izq / Tope chaflán izq |
| `V4` | `(4, 0, 2)` | `V19` | `(3, 1, 2)` | Inicio chaflán der / Tope chaflán der |
| `V5` | `(0, 0, 4)` | `V20` | `(4, 1, 2)` | Nivel `Y = 0, Z = 4` / Nivel `Y = 1, Z = 2` |
| `V6` | `(2, 0, 4)` | `V21` | `(2, 1, 4)` | Frente `Z = 4` (`Y = 0` / `Y = 1`) |
| `V7` | `(3, 0, 4)` | `V22` | `(3, 1, 4)` | Frente `Z = 4` (`Y = 0` / `Y = 1`) |
| `V8` | `(4, 0, 4)` | `V23` | `(0, 4, 0)` | Base / Torre izq `Y = 4, Z = 0` |
| `V9` | `(0, 1, 0)` | `V24` | `(1, 4, 0)` | Nivel `Y = 1` / Torre izq `Y = 4, Z = 0` |
| `V10` | `(1, 1, 0)` | `V25` | `(3, 4, 0)` | Nivel `Y = 1` / Torre der `Y = 4, Z = 0` |
| `V11` | `(3, 1, 0)` | `V26` | `(4, 4, 0)` | Nivel `Y = 1` / Torre der `Y = 4, Z = 0` |
| `V12` | `(4, 1, 0)` | `V27` | `(0, 4, 1)` | Nivel `Y = 1` / Torre izq `Y = 4, Z = 1` |
| `V13` | `(0, 1, 1)` | `V28` | `(1, 4, 1)` | Nivel `Y = 1` / Torre izq `Y = 4, Z = 1` |
| `V14` | `(1, 1, 1)` | `V29` | `(3, 4, 1)` | Nivel `Y = 1` / Torre der `Y = 4, Z = 1` |
| `V15` | `(3, 1, 1)` | `V30` | `(4, 4, 1)` | Nivel `Y = 1` / Torre der `Y = 4, Z = 1` |

##### d) Construcción de Caras e Instrucciones OpenGL (C11)
Se combinan `f9Quad` (`GL_QUADS`) y `f9Tri` (`GL_TRIANGLES`):
- **Horizontales:** Base `f9Quad(V1, V2, V8, V5)`; plataforma `Y=1` en `f9Quad(V10, V11, V15, V14)`, `f9Quad(V13, V16, V20, V17)` y `f9Quad(V18, V19, V22, V21)`; torres `Y=4` con `f9Quad(V23, V24, V28, V27)` y `f9Quad(V25, V26, V30, V29)`.
- **Verticales:** Espalda `f9Quad(V1, V2, V12, V9)`, `f9Quad(V9, V10, V24, V23)`, `f9Quad(V11, V12, V26, V25)`; izquierda `f9Quad(V1, V3, V17, V9)` y `f9Quad(V9, V13, V27, V23)`; derecha `f9Quad(V2, V4, V20, V12)` y `f9Quad(V12, V16, V30, V26)`; frente `Z=4` con `f9Tri(V5, V6, V21)`, `f9Quad(V6, V7, V22, V21)` y `f9Tri(V7, V8, V22)`; cierres triangulares en `Z=2` con `f9Tri(V3, V17, V18)` y `f9Tri(V19, V4, V20)`; caras internas de torres `f9Quad(V10, V14, V28, V24)`, `f9Quad(V13, V14, V28, V27)`, `f9Quad(V11, V15, V29, V25)` y `f9Quad(V15, V16, V30, V29)`.
- **Inclinadas:** Chaflán izquierdo `f9Quad(V5, V21, V18, V3)` y chaflán derecho `f9Quad(V22, V8, V4, V19)`.

##### e) Evidencia Gráfica — Figura 09
![Evidencia Figura 09](capturas/figura09.png)
> *Ángulo recomendado:* Vista isométrica frontal-superior para apreciar las dos torres traseras, la plataforma escalonada en `Y = 1` y los dos chaflanes frontales asimétricos.

---

## 5. Conclusiones

1. **Arquitectura modular y trabajo colaborativo:** Separar cada sólido en su propio archivo `.h` (`#pragma once`) agrupado por categoría geométrica y centralizar la cámara, ejes y eventos en `main.cpp` eliminó conflictos de integración y permitió validar e inspeccionar las figuras desde un único ejecutable (`ec01.exe`).
2. **Precisión geométrica mediante parametrización:** En sólidos con rampas e intersecciones complejas (Figuras 11 y 12), derivar las coordenadas mediante ecuaciones de pendiente (`F11_PEND = 2.0f / 5.8f` y `pend = 0.775`) garantizó la coplanaridad exacta entre caras inclinadas, túneles y ranuras, evitando rendijas por redondeos manuales.
3. **Sólidos cerrados y validación visual en pipeline fijo:** El uso estricto del Z-Buffer (`GL_DEPTH_TEST` con `GL_LEQUAL`), la descomposición de caras cóncavas en polígonos convexos (`GL_QUADS`, `GL_TRIANGLES`, `GL_POLYGON`), la diferenciación cromática por orientación de plano (`GL_FLAT`) y la aplicación de `GL_POLYGON_OFFSET_FILL` para el trazado de aristas negras permitieron validar visualmente el cierre hermético de los sólidos desde cualquier ángulo de rotación.

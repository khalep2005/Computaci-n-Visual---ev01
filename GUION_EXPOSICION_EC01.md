# Guion de Exposición — Evaluación Continua 01 (Computación Visual)

Guion estructurado por diapositivas para la sustentación del laboratorio **EC01: Modelado de Sólidos 3D en C++ y OpenGL (FreeGLUT)**, basado directamente en la implementación actual del repositorio `computacion-visual-lab01-opengl`.

---

## Diapositiva 1: Carátula

**Tiempo estimado:** 15–20 segundos

> "Buenos días profesor y compañeros. Hoy presentaremos nuestra Evaluación Continua 01 de Computación Visual, enfocada en el modelado geométrico tridimensional de 12 sólidos en C++ utilizando OpenGL clásico y la librería FreeGLUT. Para este proyecto diseñamos una arquitectura modular que organiza las figuras por su tipo de construcción geométrica y las integra en un único visor interactivo 3D."

---

## Diapositiva 2: Objetivos y Herramientas Utilizadas

**Tiempo estimado:** 25–30 segundos

> "El objetivo principal del laboratorio es trasladar planos isométricos con cotas y cuadrículas a coordenadas 3D exactas, garantizando sólidos cerrados, sin caras faltantes ni solapamientos visuales.
>
> Para ello utilizamos el siguiente stack técnico:
> - **C++** compilado con **MinGW / g++** (`g++ main.cpp -o ec01.exe -lfreeglut -lopengl32 -lglu32`).
> - **OpenGL (Pipeline Fijo)** con primitivas explícitas `glBegin` / `glEnd`, proyección en perspectiva mediante **GLU** (`gluPerspective(45.0f, aspect, 0.1f, 100.0f)`) y gestión de visibilidad mediante **Z-Buffer** (`GL_DEPTH_TEST` con `GL_LEQUAL`) y sombreado plano (`GL_FLAT`).
> - **FreeGLUT** para la gestión de ventana (`800x600`, doble buffer `GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH`) y callbacks de teclado y mouse.
> - **Git y GitHub** para el control de versiones colaborativo entre los integrantes."

---

## Diapositiva 3: Arquitectura Modular del Proyecto

**Tiempo estimado:** 30–35 segundos

> "Para evitar conflictos al trabajar en equipo sobre un mismo archivo, refactorizamos el repositorio en una arquitectura modular dividida en cuatro carpetas según la categoría geométrica de las figuras:
> 1. `01-cotados/` (`figura01.h`, `figura02.h`, `figura10.h`)
> 2. `02-cotados-y-cuadricula/` (`figura03.h`, `figura11.h`, `figura12.h`)
> 3. `03-cuadricula-simetrica/` (`figura04.h`, `figura06.h`, `figura08.h`)
> 4. `04-cuadricula-escalonada/` (`figura05.h`, `figura07.h`, `figura09.h`)
>
> Cada archivo `.h` utiliza la directiva `#pragma once` y encapsula únicamente la función `dibujarFiguraX()`. De esta forma, `main.cpp` actúa como punto de entrada único: importa los 12 encabezados, centraliza la cámara, los ejes locales y los eventos, y selecciona qué sólido renderizar mediante un `switch (figuraActual)` dentro de `display()`."

---

## Diapositiva 4: Sistema de Coordenadas, Origen y Controles de Cámara

**Tiempo estimado:** 35–40 segundos

> "En `main.cpp`, todos los sólidos se construyen anclados al origen `(0, 0, 0)` extendiéndose hacia los semiejes positivos. Para verificar visualmente la orientación en todo momento, la función `dibujarEjesLocales(6.5f)` dibuja con `GL_LINES` y grosor `2.5f` los tres ejes de referencia:
> - **Eje X en rojo** `(1, 0, 0)`
> - **Eje Y en verde** `(0, 1, 0)`
> - **Eje Z en azul** `(0, 0, 1)`
>
> En cuanto a la navegación interactiva implementada en `main.cpp`:
> - **Clic izquierdo + arrastrar**: desplaza la escena (pan) modificando `panX` y `panY`.
> - **Clic derecho + arrastrar** (o flechas direccionales): rota el sólido sobre los ejes X e Y (`anguloX`, `anguloY`).
> - **Rueda del mouse** (con `glutMouseWheelFunc` y respaldo X11 en `controlMouse`) o teclas **`W` / `S`**: acercan o alejan la cámara modificando `zoomZ`.
> - **Teclas `1`–`9`, `0` (Fig. 10), `-` (Fig. 11) y `=` (Fig. 12)**: alternan en tiempo real entre las 12 figuras.
> - **Tecla `R`**: restablece la vista inicial (`anguloX = 25°`, `anguloY = -35°`, `zoomZ = -14`, `panX = -1.5`, `panY = -2.0`)."

---

## Diapositivas de los Bloques 1, 3 y 4 (Resumen para Compañeros)

### Bloque 1: Figuras Cotadas (`01-cotados/`)
**Tiempo estimado:** 30–35 segundos

> "El primer bloque agrupa las figuras **1, 2 y 10** en `01-cotados/`, caracterizadas por definirse mediante cotas numéricas directas en lugar de una grilla unitaria. En la arquitectura actual del repositorio, `figura01.h` cuenta con un cuadrilátero `GL_QUADS` de prueba en el plano `Z = 0` de dimensiones `2 x 2`, mientras que `figura02.h` y `figura10.h` mantienen sus funciones `dibujarFigura2()` y `dibujarFigura10()` declaradas y enlazadas al `switch` principal, listas para recibir sus vértices escalados y caras cerradas."

### Bloque 3: Figuras de Cuadrícula Simétrica (`03-cuadricula-simetrica/`)
**Tiempo estimado:** 30–35 segundos

> "El tercer bloque comprende las figuras **4, 6 y 8** dentro de `03-cuadricula-simetrica/`. Estas piezas se caracterizan por presentar ejes de simetría sobre una grilla entera regular, lo que permite espejar coordenadas en X o Z manteniendo la coherencia de sus caras planas e inclinadas. En el proyecto ya se encuentran creados e importados sus encabezados (`figura04.h`, `figura06.h`, `figura08.h`) con las funciones `dibujarFigura4()`, `dibujarFigura6()` y `dibujarFigura8()` listas para su implementación."

### Bloque 4: Figuras de Cuadrícula Escalonada (`04-cuadricula-escalonada/`)
**Tiempo estimado:** 30–35 segundos

> "El cuarto bloque reúne las figuras **5, 7 y 9** en `04-cuadricula-escalonada/`. Su geometría se basa en múltiples niveles de altura o peldaños sucesivos sobre cuadrícula, exigiendo el cierre cuidadoso de las contrahuellas verticales y huellas horizontales para evitar huecos internos. Sus archivos `figura05.h`, `figura07.h` y `figura09.h` ya forman parte de la estructura modular e invocación en `main.cpp`."

---

## Mi Bloque Principal — Diapositiva del Bloque 2: Figuras Cotadas y con Cuadrícula (`02-cotados-y-cuadricula/`)

**Tiempo estimado:** 1 minuto 45 segundos – 2 minutos

> "A mí me correspondió implementar el **Bloque 2**, ubicado en `02-cotados-y-cuadricula/`, que reúne las figuras **3, 11 y 12**, las cuales combinan lectura de cuadrícula o perfil con cotas y planos inclinados.
>
> **1. Figura 3 (`figura03.h`):**
> Esta pieza está modelada sobre una cuadrícula exacta de **`X = [0..3]`, `Y = [0..3]` y `Z = [0..6]`**. En la vista por defecto, la esquina `(3, 0, 6)` queda al frente. Para que se lea con total claridad respecto a la guía, diferenciamos los colores según la orientación de cada plano: **azul** para los planos horizontales, **amarillo** para los verticales y **morado** para los inclinados.
> La geometría se descompuso usando funciones auxiliares `f3Quad` (`GL_QUADS`) y `f3Tri` (`GL_TRIANGLES`):
> - El techo en `Y = 3` tiene forma de `'L'` con la esquina frontal recortada, cerrándose con dos cuadriláteros y el triángulo `(0,3,4)-(2,3,4)-(0,3,6)`.
> - La cara frontal en `Z = 6` es un pentágono cóncavo dividido en un cuadrilátero y un triángulo para evitar polígonos no convexos.
> - En la zona inclinada frontal combinamos el triángulo esquinado `(0,3,6)-(2,3,4)-(2,1,6)` (plano `x + y + z = 9`) con la franja inclinada `y + z = 7`, y en la parte posterior cerramos la ranura (`Y = 1`) y la rampa trasera sellando sus costados triangulares en `X = 2` y `X = 3` para no dejar ningún hueco hacia el fondo.
> - Finalmente, aplicamos `GL_POLYGON_OFFSET_FILL` (`glPolygonOffset(1.0f, 1.0f)`) para dibujar luego las aristas negras con `GL_LINES` (`glLineWidth(3.0f)`) sin *z-fighting*.
>
> **2. Figura 11 (`figura11.h`):**
> En la Figura 11 trabajamos con cotas reales divididas entre **10** (`÷ 10.0f`), resultando en un volumen envolvente de **`X = [0..4.4]`, `Y = [0..5.8]` y `Z = [0..9.0]`**.
> Se trata de un perfil en `'C'` en el plano X-Y (columna trasera `X = 0..2.0`, base `Y = 0..1.8`, brazo superior `Y = 4.5..5.8`) extruido a lo largo de Z, con una muesca frontal en la base (`X = 3.4..4.4`, `Z = 3.2..6.4`).
> Lo particular de esta pieza es que **ambos extremos en Z son inclinados**: la base mide `9.0` de largo y el techo se reduce a `5.0` (`Z = 2..7`). Para no calcular vértices a mano en cada nivel, definimos la pendiente `F11_PEND = 2.0f / 5.8f` y las funciones `f11ZN(y)` y `f11ZF(y)`, que evalúan automáticamente la coordenada Z exacta en `Y = 1.8`, `4.5` y `5.8`. Igual que en la Figura 3, usamos `GL_POLYGON_OFFSET_FILL`, distintos tonos verdes por orientación de cara y aristas negras de `3.0f` con `f11Linea`.
>
> **3. Figura 12 (`figura12.h`):**
> Finalmente, la Figura 12 también convierte sus cotas dividiendo entre 10, ocupando **`X = [0..8.7]`, `Y = [0..4.6]` y `Z = [0..4.8]`**.
> El sólido parte de una rampa que sube desde `(X = 0, Y = 1.5)` hasta `(X = 4.0, Y = 4.6)` y continúa plano hasta la pared posterior `X = 8.7`. Para perforar con precisión el **túnel en forma de 'T' invertida** que recorre la pieza hasta `X = 8.7`, calculamos analíticamente la pendiente de la rampa:
> `pend = (4.6f - 1.5f) / 4.0f = 0.775`.
> Con esa pendiente obtuvimos los puntos exactos de intersección sobre la rampa:
> - `xF = (yT0 - 1.5f) / pend` (con `yT0 = 2.3f`, dando `≈ 1.032`) donde la rampa corta el piso del túnel.
> - `xC = (yT1 - 1.5f) / pend` (con `yT1 = 3.55f`) donde la rampa se abre hacia el techo del túnel y conecta con el tallo superior de la T (`Z = [2.0..2.8]`) hasta `X = 8.7`.
> De este modo, la boca del túnel sobre la rampa, las paredes laterales de la ranura y el techo interior del túnel (`Z = [1.0..3.8]`) empalman exactamente sin rendijas ni superposiciones."

---

## Diapositiva Final: Primitivas Gráficas, Retos Técnicos y Demo en Vivo

**Tiempo estimado:** 40–45 segundos

> "En resumen, todo el proyecto se construyó sobre tres primitivas fundamentales de OpenGL: `GL_QUADS` para caras rectangulares y trapezoidales, `GL_TRIANGLES` para chaflanes y descomposición de polígonos cóncavos, y `GL_LINES` para los ejes de referencia y el remarcado de aristas.
>
> Los principales retos técnicos que resolvimos fueron:
> 1. **Coplanaridad y rampas exactas**: garantizada mediante cálculos paramétricos por pendiente (`F11_PEND` y `pend`) en lugar de aproximaciones visuales.
> 2. **Cierre hermético de caras internas**: sellando paredes de ranuras, túneles y costados triangulares para que nunca se filtre el color de fondo.
> 3. **Visibilidad limpia**: activando el Z-buffer (`GL_DEPTH_TEST`) y `GL_POLYGON_OFFSET_FILL` para evitar parpadeos (*z-fighting*) entre las caras rellenas y las aristas negras.
>
> **Pasos para la Demo en Vivo:**
> 1. Ejecutar `./ec01.exe` desde la raíz del proyecto.
> 2. Presionar **`3`** para mostrar la **Figura 3** y rotar con clic derecho para evidenciar el sellado de la ranura y las rampas.
> 3. Presionar **`-`** para mostrar la **Figura 11**, haciendo zoom con la rueda del mouse sobre la muesca de la base y los extremos inclinados.
> 4. Presionar **`=`** para mostrar la **Figura 12** y rotar hacia la pared trasera `X = 8.7` y la rampa frontal para visualizar el túnel continuo en 'T' invertida.
> 5. Presionar **`R`** para demostrar el reinicio de cámara."

---

## Posibles Preguntas del Profesor (con Respuestas Cortas)

### 1. ¿Cómo funciona el Z-Buffer en su programa y qué pasaría si no lo activan?
**Respuesta:** En `initGL()` activamos `glEnable(GL_DEPTH_TEST)` con `glDepthFunc(GL_LEQUAL)`, y en `display()` limpiamos el buffer de profundidad en cada frame con `GL_DEPTH_BUFFER_BIT`. El Z-Buffer guarda la profundidad de cada píxel y solo dibuja un fragmento si está más cerca de la cámara que el anterior. Sin él, las caras se dibujarían según el orden de llamada en el código (algoritmo del pintor) y las caras traseras taparían a las frontales al rotar la pieza.

### 2. ¿Por qué usan distintos tonos RGB por cara si tienen `glDisable(GL_LIGHTING)`?
**Respuesta:** Como desactivamos la iluminación dinámica de OpenGL (`glDisable(GL_LIGHTING)`) y usamos sombreado plano (`GL_FLAT`), no hay cálculo de normales ni sombras automáticas. Asignar variaciones sutiles de color RGB según la orientación de cada cara (superior, frontal, lateral o inclinada) simula contraste direccional y permite distinguir inmediatamente las aristas y la profundidad del sólido.

### 3. ¿Para qué utilizan `GL_POLYGON_OFFSET_FILL` en las Figuras 3 y 11?
**Respuesta:** Cuando dibujamos un polígono relleno (`GL_QUADS` / `GL_TRIANGLES`) y encima dibujamos su contorno con `GL_LINES` usando exactamente las mismas coordenadas, ambos comparten la misma profundidad en el Z-Buffer y se produce *z-fighting* (líneas entrecortadas). `glEnable(GL_POLYGON_OFFSET_FILL)` con `glPolygonOffset(1.0f, 1.0f)` empuja ligeramente hacia atrás los polígonos rellenos en profundidad, logrando que las aristas negras se vean continuas y nítidas.

### 4. ¿Cómo calcularon exactamente la intersección del túnel en la rampa de la Figura 12?
**Respuesta:** La rampa sube linealmente de `Y = 1.5` en `X = 0` a `Y = 4.6` en `X = 4.0`, por lo que su pendiente es `pend = (4.6 - 1.5) / 4.0 = 0.775`. Sabiendo que el piso del túnel está en `yT0 = 2.3` y el borde superior en `yT1 = 3.55`, despejamos `X` de la ecuación de la recta: `xF = (yT0 - 1.5) / pend` y `xC = (yT1 - 1.5) / pend`. Así los vértices de la rampa coinciden matemáticamente con la boca del túnel.

### 5. ¿Cómo funcionan las transformaciones `glTranslatef` y `glRotatef` en `display()` de `main.cpp`?
**Respuesta:** En `display()` primero reiniciamos la matriz `GL_MODELVIEW` con `glLoadIdentity()`. Luego aplicamos `glTranslatef(panX, panY, zoomZ)` para alejar la escena en `-Z` y desplazarla en X/Y, y después `glRotatef(anguloX, 1, 0, 0)` seguido de `glRotatef(anguloY, 0, 1, 0)`. Como OpenGL multiplica las matrices en orden inverso respecto al objeto, el sólido primero rota sobre su propio origen `(0,0,0)` y luego se traslada frente a la cámara, permitiendo orbitar la pieza limpiamente sin que salga de pantalla.

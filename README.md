# Computación Visual — Laboratorio 01 (OpenGL / FreeGLUT)

Proyecto modular en C++ y OpenGL (FreeGLUT) para el modelado y visualización 3D de las 12 figuras geométricas del laboratorio EC01, organizado por categorías geométricas.

## Estructura del Proyecto

```text
computacion-visual-lab01-opengl/
├── main.cpp                        # Punto de entrada único: ventana, cámara, ejes y selector
├── README.md                       # Documentación del proyecto
├── .gitignore                      # Ignora binarios y configuración de editor
├── docs/                           # Guías y enunciados en PDF
├── 01-cotados/                     # Figuras con cotas directas
│   ├── figura01.h
│   ├── figura02.h
│   └── figura10.h
├── 02-cotados-y-cuadricula/        # Figuras mixtas (cotas y cuadrícula)
│   ├── figura03.h
│   ├── figura11.h
│   └── figura12.h
├── 03-cuadricula-simetrica/        # Figuras basadas en cuadrícula simétrica
│   ├── figura04.h
│   ├── figura06.h
│   └── figura08.h
└── 04-cuadricula-escalonada/       # Figuras basadas en cuadrícula escalonada
    ├── figura05.h
    ├── figura07.h
    └── figura09.h
```

## Reparto por Categoría Geométrica

| Categoría | Carpeta | Figuras | Teclas de selección | Estado |
| :--- | :--- | :--- | :--- | :--- |
| Cotados | `01-cotados/` | Figura 01, Figura 02, Figura 10 | `1`, `2`, `0` | Fig. 01 (cubo de prueba); 02 y 10 pendientes |
| Cotados y Cuadrícula | `02-cotados-y-cuadricula/` | Figura 03, Figura 11, Figura 12 | `3`, `-`, `=` | Implementadas |
| Cuadrícula Simétrica | `03-cuadricula-simetrica/` | Figura 04, Figura 06, Figura 08 | `4`, `6`, `8` | Pendientes |
| Cuadrícula Escalonada | `04-cuadricula-escalonada/` | Figura 05, Figura 07, Figura 09 | `5`, `7`, `9` | Pendientes |

## Controles de Cámara y Selección

- **Clic derecho + arrastrar**: Rotar la escena sobre los ejes X e Y.
- **Clic izquierdo + arrastrar**: Desplazar (pan) la escena.
- **Rueda del mouse** (o `W` / `S`): Acercar y alejar (zoom).
- **Flechas direccionales**: Rotación incremental de la cámara.
- **Tecla `R`**: Restablecer posición y rotación inicial de la cámara.
- **Selección de figura**:
  - `1` – `9`: Figuras 1 a 9
  - `0`: Figura 10
  - `-`: Figura 11
  - `=`: Figura 12

## Compilación (MinGW / g++)

Desde la raíz del proyecto, ejecuta:

```bash
g++ main.cpp -o ec01.exe -lfreeglut -lopengl32 -lglu32
```

Luego ejecuta el binario generado:

```bash
./ec01.exe
```

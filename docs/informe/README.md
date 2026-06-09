# Informe Final del Proyecto: Gem Collector 3D

Este documento describe el abordaje metodológico, los procesos de simulación e interacción implementados, y el diseño del espacio tridimensional para el proyecto **Gem Collector 3D**.

---

## 1. Abordaje del Proyecto

El desarrollo del proyecto **Gem Collector 3D** se estructuró bajo un enfoque **modular y orientado a componentes**, lo que permite separar responsabilidades y facilitar la colaboración en paralelo. La solución se construyó utilizando el lenguaje **C++** y la biblioteca gráfica **OpenGL** junto con **GLUT/FreeGLUT** para la gestión de ventanas, el ciclo de eventos y las callbacks de renderizado.

### Arquitectura de Módulos
La división del código en la carpeta `src/` se organizó de la siguiente forma:
* **`core/`**: Motor central que inicializa GLUT, define la ventana y coordina el Game Loop mediante callbacks estáticos (`displayCallback`, `idleCallback`, etc.) delegando la lógica a la escena actual.
* **`scene/`**: Implementa el patrón de diseño *State* para alternar dinámicamente entre el menú principal, la partida en curso, y las pantallas de victoria o derrota.
* **`entities/`**: Modelado de los objetos que habitan la escena virtual utilizando herencia desde una clase base `GameObject`. Incluye el jugador (`Player`), las gemas (`Gem`), los árboles (`Tree`) y las rocas (`Rock`).
* **`graphics/`**: Gestión de los aspectos visuales del motor, como el posicionamiento de la cámara (`Camera`), la configuración de luces (`Lighting`) y la administración de recursos de texturizado (`TextureManager`).
* **`input/`**: Escucha y almacena el estado de las teclas presionadas para permitir desplazamientos y giros continuos y suaves.
* **`collision/`**: Proporciona las estructuras geométricas (como cajas de colisión AABB) y algoritmos necesarios para resolver intersecciones físicas en tiempo real.
* **`ui/`**: Dibuja elementos de interfaz en 2D sobre la vista tridimensional, tales como el marcador de gemas y el cronómetro regresivo.

---

## 2. Procesos Cubiertos por la Solución (Simulaciones)

De acuerdo con el ciclo de vida y los requerimientos funcionales del sistema, se han desarrollado e integrado las siguientes simulaciones y procesos principales:

### 1. Simulación de la Navegación y Control en 3D (Equivalente al Crecimiento y Orientación)
Se encarga de simular el movimiento físico y la orientación del jugador dentro del plano virtual. A partir de las lecturas del teclado (capturadas por GLUT), el objeto `Player` actualiza su vector de velocidad y su ángulo de rotación horizontal (*Yaw*). Esto modifica su posición en los ejes $X$ y $Z$ aplicando fricción y límites de velocidad, y recalculando en consecuencia la posición e inclinación de la cámara para que el usuario experimente una navegación natural en tercera persona.

### 2. Simulación de la Absorción y Detección Física de Colisiones
Simula las propiedades sólidas de los objetos en el espacio virtual. Cada `GameObject` posee una caja delimitadora alineada con los ejes (`BoundingBox` tipo AABB). El módulo de colisiones evalúa frame a frame las intersecciones espaciales entre la caja del jugador y las cajas de las gemas u obstáculos (árboles y rocas). Si se interseca con un obstáculo sólido, se anula la velocidad del jugador en esa dirección, impidiendo que atraviese las paredes o la vegetación.

### 3. Simulación del Transporte de Datos y Recolección (Equivalente al Transporte de Nutrientes)
Representa el proceso en el cual una gema es "absorbida" por el jugador. Al detectarse una colisión entre el jugador y una gema, se inicia un flujo de transporte de información:
1. La gema detecta el contacto y cambia su bandera interna `active` a `false`.
2. El gestor de la escena activa (`PlayScene`) captura el suceso y remueve la gema del sub-bucle de renderizado.
3. Se transmite un mensaje de actualización al marcador (`HUD`), incrementando el número de gemas recolectadas y emitiendo un sonido de retroalimentación (opcional).

### 4. Simulación del Transcurso Temporal (Dinámica del Temporizador)
Simula el avance del tiempo en el universo del juego. Utilizando un temporizador basado en el reloj del sistema, se calcula la diferencia de milisegundos entre frames (`deltaTime`). Este factor resta de forma precisa y constante los segundos restantes del cronómetro regresivo global. El proceso determina una de las condiciones de terminación de la simulación si la reserva de tiempo llega a cero.

### 5. Simulación de la Transición de Escenas y Estados (Ciclo de Vida del Juego)
Administra el flujo global y ciclo de vida del juego mediante una máquina de estados finitos (`SceneManager`). Dependiendo de las condiciones del juego evaluadas en el loop, este proceso se encarga de alternar limpiamente las escenas activas de forma segura:
* **Menú Principal (`MenuScene`)** $\rightarrow$ Presionar Enter $\rightarrow$ **Juego (`PlayScene`)**
* **Juego (`PlayScene`)** $\rightarrow$ Recolectar todas las gemas $\rightarrow$ **Victoria (`WinScene`)**
* **Juego (`PlayScene`)** $\rightarrow$ Tiempo finalizado $\rightarrow$ **Derrota (`LoseScene`)**

### 6. Simulación del Renderizado e Iluminación (Equivalente a la Fotosíntesis)
Es el proceso de conversión de datos lógicos y matemáticos tridimensionales en energía lumínica y visual perceptible en la pantalla (pipeline gráfico). OpenGL toma las coordenadas de las primitivas de los objetos (el tronco cilíndrico del árbol, la copa cónica, el octaedro de la gema) y realiza transformaciones de matriz (proyección y vista). Aplica el modelo de iluminación fija de OpenGL (luces ambientales, difusas y especulares definidas en `Lighting.cpp`) y mapea coordenadas de textura sobre el suelo y los objetos para simular un ambiente natural realista.

---

## 3. Diagrama de Procesos (Game Loop & Interaction)

El siguiente diagrama detalla cómo interactúan y se ejecutan secuencialmente estos procesos en cada ciclo del juego (Game Loop):

```mermaid
flowchart TD
    A[Inicio: Game::init] --> B[Crear Ventana y Registrar Callbacks de GLUT]
    B --> C[Establecer Escena Inicial: MenuScene]
    C --> D[Game Loop: glutMainLoop]
    
    %% Bucle principal
    D --> E[displayCallback / render]
    D --> F[idleCallback / update]
    
    %% Input y Movimiento
    F --> G[Procesar Teclado]
    G --> H[Proceso 1: Actualizar Posición del Player y la Cámara]
    
    %% Colisiones y lógica
    H --> I[Proceso 2: Evaluar Colisiones AABB]
    I --> J{¿Colisión con Gema?}
    
    J -- Sí --> K[Proceso 3: Desactivar Gema y Enviar Datos al HUD]
    J -- No --> L{¿Colisión con Obstáculo?}
    
    L -- Sí --> M[Reversar Movimiento del Jugador / Bloqueo]
    L -- No --> N[Proceso 4: Restar deltaTime al Cronómetro]
    
    K --> N
    M --> N
    
    %% Estados de Victoria/Derrota
    N --> O{¿Gemas Restantes == 0?}
    O -- Sí --> P[Proceso 5: Cargar WinScene]
    O -- No --> Q{¿Tiempo Restante <= 0?}
    Q -- Sí --> R[Proceso 5: Cargar LoseScene]
    Q -- No --> S[Proceso 6: Dibujar Escenario, Iluminación y HUD]
    
    %% Flujo de retorno
    S --> E
    P --> T{¿Reiniciar?}
    R --> T
    T -- Sí --> C
    T -- No / Esc --> U[Salir del Juego]
```

---

## 4. Diseño y Bosquejo del Espacio 3D

El entorno de **Gem Collector 3D** consiste en un mundo tridimensional abierto limitado perimetralmente en el cual el jugador debe explorar el terreno.

### Sistema de Coordenadas de la Solución
El mundo se rige bajo un sistema cartesiano tridimensional:
* **Eje Y (Vertical - Altura)**: Define la altura del mundo. El suelo se encuentra en el nivel plano de $Y = 0.0$. La gravedad actúa para mantener al jugador sobre este plano. Las gemas flotan con una animación oscilatoria vertical de tipo senoidal en el rango $Y \in [0.5, 1.0]$.
* **Eje X (Horizontal - Latitud)**: Define el ancho del mapa, abarcando desde $-50.0$ hasta $50.0$.
* **Eje Z (Horizontal - Longitud)**: Define la profundidad del mapa, abarcando desde $-50.0$ hasta $50.0$.

### Distribución de Componentes
1. **El Terreno (Suelo)**: Es un plano texturizado con motivos de hierba o tierra dibujado mediante un `GL_QUADS` que se extiende en el plano horizontal $X-Z$.
2. **El Jugador (`Player`)**: Comienza en el centro geométrico del plano $(0,0,0)$ y se desplaza en las 4 direcciones principales sobre el suelo.
3. **Las Gemas (`Gems`)**: Están distribuidas en ubicaciones estratégicas del mapa (por ejemplo, en las esquinas, detrás de obstáculos o en el centro de zonas despejadas). Cada gema rota de forma autónoma sobre su eje vertical para llamar la atención del jugador.
4. **Obstáculos (`Rocks` y `Trees`)**: Los árboles (cilindros de tronco marrón con conos de follaje verde) y las rocas (esferas grises achatadas) están esparcidos para actuar como laberintos naturales e impedir trayectorias en línea recta, obligando al jugador a navegar.
5. **Límites de Escena**: Muros invisibles alrededor del plano en $X = \pm 50$ y $Z = \pm 50$ que devuelven colisiones de colindancia para evitar que el jugador sobrepase el área visualizada.

### Bosquejo Esquemático del Espacio 3D

El siguiente bosquejo ilustra la proyección cenital (plano $X-Z$) de la distribución tridimensional del escenario:

```text
    [-50, 50]  =================== LÍMITE NORTE ===================  [50, 50]
               |  ▲                                             ▲  |
               | [🌲] Árbol                                    [💎] Gema
               |               [🪨] Roca                           |
               |                                                   |
               |                                                   |
               |                     [🎥] Cámara                   |
               |                      |                            |
               |                      ▼                            |
               |     [💎] Gema     [🏃] PLAYER (0,0,0)             |
               |                                       [🌲] Árbol  |
               |                                                   |
               |                                                   |
               |          [🪨] Roca                                |
               |                                       [💎] Gema   |
               |  ▼                                             ▼  |
    [-50,-50]  =================== LÍMITE SUR ====================  [50,-50]
```

### Arquitectura Espacial de la Solución

```mermaid
classDiagram
    class Escenario3D {
        +Plano Suelo (Y = 0.0)
        +Límites Invisibles (X = ±50, Z = ±50)
        +Iluminación Global (Ambiental & Posicional)
    }
    class Player {
        +Posición (X, Z)
        +Caja AABB (1.0 x 1.0 x 1.0)
        +Cámara asociada (Tercera persona)
    }
    class Gema {
        +Posición fija (X, Y=0.7, Z)
        +Animación rotatoria en Y
        +Caja AABB de interacción
    }
    class Obstaculos {
        +Árbol (Tronco cilindro, Copa cono)
        +Roca (Esfera irregular)
        +Cajas AABB colisionables estáticas
    }
    
    Escenario3D *-- Player : contiene
    Escenario3D *-- Gema : distribuye [1..N]
    Escenario3D *-- Obstaculos : posiciona [1..M]
    Player ..> Gema : colisiona y recolecta
    Player ..> Obstaculos : colisiona y es bloqueado
```

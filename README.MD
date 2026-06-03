# 💎 Gem Collector 3D

## Descripción del Proyecto

Gem Collector 3D es una aplicación interactiva desarrollada en C++ utilizando OpenGL y GLUT como parte del curso de Computación Gráfica y Visual.

El proyecto consiste en un entorno tridimensional explorable donde el jugador deberá recorrer un escenario natural para recolectar gemas distribuidas en diferentes zonas del mapa antes de que el tiempo se agote.

Durante la exploración, el usuario interactuará con el entorno mediante controles de teclado, utilizará una cámara de navegación para desplazarse por el escenario y deberá localizar todas las gemas necesarias para completar el objetivo.

Además de su enfoque lúdico, el proyecto busca aplicar de forma práctica los conceptos fundamentales de computación gráfica aprendidos durante el curso.

---

# Problemática

Actualmente existen pocas herramientas interactivas que permitan combinar exploración espacial, visualización tridimensional e interacción en tiempo real para fines educativos o demostrativos.

Muchos sistemas presentan información de manera estática, desaprovechando el potencial de las tecnologías gráficas para mejorar la participación y la experiencia del usuario.

Este proyecto propone una experiencia interactiva en un entorno 3D que permite aplicar conceptos de computación gráfica mediante la exploración y recolección de objetos dentro de un escenario virtual.

---

# Objetivo General

Desarrollar una aplicación gráfica interactiva en 3D utilizando OpenGL que permita la exploración de un entorno virtual mediante la recolección de gemas distribuidas en el escenario.

---

# Objetivos Específicos

* Implementar un entorno tridimensional interactivo.
* Aplicar transformaciones geométricas en objetos y cámara.
* Incorporar iluminación y texturas para mejorar la representación visual.
* Implementar detección de colisiones para la recolección de gemas.
* Desarrollar un sistema de puntuación y temporizador.
* Aplicar buenas prácticas de programación y trabajo colaborativo mediante Git y GitHub.

---

# Tecnologías Utilizadas

* C++
* OpenGL
* GLUT / FreeGLUT
* Zinjai
* Git
* GitHub

---

# Componentes del Curso Aplicados

El proyecto contempla la aplicación de los siguientes temas vistos durante el curso:

* Primitivas gráficas
* Transformaciones 2D y 3D
* Transformación de vista
* Transformación de proyección
* Iluminación
* Texturizado
* Interacción mediante teclado
* Animaciones en tiempo real
* Gestión de escenas
* Detección de colisiones

---

# Arquitectura del Proyecto

El proyecto sigue una arquitectura modular basada en responsabilidades, permitiendo que los integrantes trabajen de manera independiente sobre diferentes módulos del sistema.

```text
src/
│
├── core/
├── entities/
├── graphics/
├── input/
├── collision/
├── ui/
├── scene/
└── main.cpp
```

## Descripción de Módulos

### core

Contiene la lógica principal del juego, control de ejecución y temporizadores.

### entities

Contiene las entidades presentes en el escenario:

* Player
* Gem
* Tree
* Rock

### graphics

Gestiona los elementos gráficos:

* Cámara
* Iluminación
* Texturas

### input

Gestiona la interacción del usuario mediante teclado.

### collision

Gestiona la detección de colisiones entre entidades.

### ui

Gestiona elementos visuales de interfaz:

* HUD
* Menús
* Pantallas de victoria y derrota

### scene

Gestiona los distintos estados del juego.

---

# Organización del Repositorio

Actualmente el proyecto utiliza la siguiente estrategia de ramas:

```text
main
develop

feature/player-camera
feature/environment
feature/gems-score
feature/collision-timer
feature/graphics-ui
```

Cada rama corresponde a una funcionalidad específica del sistema para facilitar el trabajo colaborativo y reducir conflictos durante la integración.

---

# Estado Actual del Proyecto

## Fase Actual

Planeamiento y diseño inicial.

## Actividades realizadas

* Definición de la idea principal del proyecto.
* Definición de la problemática.
* Definición de objetivos.
* Creación del repositorio GitHub.
* Definición de arquitectura modular.
* Definición de estructura de carpetas.
* Definición de ramas de desarrollo.

## Próximas actividades

* Implementación de movimiento del jugador.
* Implementación de cámara.
* Diseño del escenario.
* Implementación de gemas recolectables.
* Sistema de colisiones.
* Sistema de temporizador y puntuación.
* Integración de iluminación y texturas.

---

# Integrantes

* Alexis
* Erick
* Roy
* Joseph

---

# Licencia

Proyecto académico desarrollado para fines educativos.

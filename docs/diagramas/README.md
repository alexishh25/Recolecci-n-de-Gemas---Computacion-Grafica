# Diagramas del Proyecto: Gem Collector 3D

Este documento reúne los diagramas que definen la estructura de datos, clases e interacciones en el sistema.

---

## 1. Diagrama de Clases UML (Arquitectura de Software)

A continuación se presenta el diagrama de clases del motor de juego, basado en los módulos implementados en `src/`. El sistema utiliza herencia para los estados de escena (`Scene`) y los elementos del mapa (`GameObject`).

```mermaid
classDiagram
    class Game {
        -int windowWidth
        -int windowHeight
        -Scene* currentScene
        -bool isRunning
        -static Game* instance
        +Game()
        +init(int argc, char** argv)
        +run()
        +changeScene(Scene* newScene)
        +exitGame()
        +getWindowWidth() int
        +getWindowHeight() int
    }
    
    class Scene {
        #Game* game
        +init()*
        +update(float deltaTime)*
        +render()*
        +handleInput(unsigned char key, bool pressed)
        +handleSpecialInput(int key, bool pressed)
    }
    
    class MenuScene {
        +init()
        +update(float deltaTime)
        +render()
    }
    
    class PlayScene {
        +init()
        +update(float deltaTime)
        +render()
    }
    
    class WinScene {
        +init()
        +update(float deltaTime)
        +render()
    }
    
    class LoseScene {
        +init()
        +update(float deltaTime)
        +render()
    }
    
    class GameObject {
        #float posX, posY, posZ
        #float rotX, rotY, rotZ
        #float scaleX, scaleY, scaleZ
        #float radius
        #bool active
        #BoundingBox bbox
        +update(float deltaTime)
        +render()*
        +updateBoundingBox()
        +getBoundingBox() BoundingBox
    }
    
    class Player {
        -float speed
        +update(float deltaTime)
        +render()
        +moveForward(float amount)
        +rotateYaw(float angle)
    }
    
    class Gem {
        +render()
    }
    
    class Tree {
        +render()
    }
    
    class Rock {
        +render()
    }
    
    Game *-- Scene : gestiona
    Scene <|-- MenuScene
    Scene <|-- PlayScene
    Scene <|-- WinScene
    Scene <|-- LoseScene
    
    GameObject <|-- Player
    GameObject <|-- Gem
    GameObject <|-- Tree
    GameObject <|-- Rock
    
    PlayScene *-- Player : contiene
    PlayScene *-- Gem : contiene
    PlayScene *-- Tree : contiene
    PlayScene *-- Rock : contiene
```

---

## 2. Diagramas de Procesos e Interacciones

Los diagramas de secuencia e interacción física entre entidades, el control temporal y la detección de colisiones se encuentran detallados en el informe del proyecto:

* Ver [Diagrama de Procesos e Interacción en el Informe](file:///d:/Github/Recolección de Gemas - Computacion Grafica/docs/informe/README.md#3-diagrama-de-procesos-game-loop--interaction).
* Ver [Estructura del Espacio 3D en el Informe](file:///d:/Github/Recolección de Gemas - Computacion Grafica/docs/informe/README.md#4-diseño-y-bosquejo-del-espacio-3d).

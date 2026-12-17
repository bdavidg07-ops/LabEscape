# ESCAPE DE LABORATORIO

### [Enlace a vídeo] (https://youtu.be/d2v_xhv6wiY?si=abJN7R24NQofuw1a)
### INTEGRANTES
- Galarza Gonzalez Brian David.
- Velasco Casillas Saul Adan.
- Cahuantzi Figueroa Angel Gael.
- Gómez Medina Omar Alejandro

Objetivo del videojuego: 
El objetivo principal es lograr escapar del laboratorio mediante la
exploración de sus instalaciones, la recolección y utilización de objetos, y la resolución de los
distintos acertijos y desafíos que se presentan a lo largo del recorrido.


#### ESTRUCTURA
-  main.cpp          Integracion de todos los modulos
-  src/              Codigo fuente (.cpp)
-  include/          Encabezados (.h)
-  assets/images/    Imagenes del juego

### REQUISITOS
  - Compilador C++17 (g++ 9 o superior, clang++ o Visual Studio 2019/2022)
  - SFML 3.0.x (modulos graphics, window y system)

### COMPILAR
  Linux / macOS:
    g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o juego -lsfml-graphics -lsfml-window -lsfml-system

  Windows (MinGW, SFML instalado en C:\SFML-3.0.2):
    g++ -std=c++17 -Iinclude -IC:\SFML-3.0.2\include main.cpp src\*.cpp -o juego.exe -LC:\SFML-3.0.2\lib -lsfml-graphics -lsfml-window -lsfml-system
    Copiar sfml-graphics-3.dll, sfml-window-3.dll y sfml-system-3.dll junto a juego.exe.

  Visual Studio:
    Agregar main.cpp y src\*.cpp al proyecto, usar C++17, agregar "include" y el
    include de SFML a los directorios de inclusion, y enlazar sfml-graphics.lib,
    sfml-window.lib y sfml-system.lib.

EJECUTAR:
  Ejecutar desde esta carpeta (las imagenes se cargan con la ruta assets/images/...):
    ./juego        (Linux / macOS)
    juego.exe      (Windows)
  Los mensajes y las respuestas de los desafios se escriben en la consola.

### CONTROLES
  | Tecla | Función |
| :--- | :--- |
| `W A S D` | Mover al jugador |
| `0 - 7`  | Ir a la habitación con ese número (si hay una puerta) |
| `E` | Recoger objeto |
| `F`  | Resolver el desafío de la habitación |
| `U`  | Usar botiquin (curarse) |
| `I`  | Ver inventario |
| `H`  | Ver historial de partida |
| `M`  | Ver mapa |

> Orden recomendado para completar el juego
> 1. Recepción (0)   
>   Dirígete al almacén.
> 2. Almacén (1)  
>   Recoge la herramienta.
> 3. Laboratorio químico (2)
>   Recoge la pila y resuelve el acertijo con agua.
> 4. Servidores (5) 
>  Usa la pila que recogiste y responde 3142.
> 5. Regresa al almacén (1)  
>   Desde allí ve a enfermería.
> 6. Enfermería (3)  
>   Recoge el botiquín.
> 7. Seguridad (4)
>   Recoge la tarjeta de acceso.
> 8. Control central (6)  
>   Escribe 2718 y desbloquea la puerta con la tarjeta.
> 9. Salida de emergencia (7)
   
> ####  ¡Escapa del laboratorio!


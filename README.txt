ESCAPE DEL LABORATORIO - Proyecto Final EDD
Equipo: Brian, Gael, Saul y Alejandro (integracion)

ESTRUCTURA
  main.cpp          Integracion de todos los modulos
  src/              Codigo fuente (.cpp)
  include/          Encabezados (.h)
  assets/images/    Imagenes del juego

REQUISITOS
  - Compilador C++17 (g++ 9 o superior, clang++ o Visual Studio 2019/2022)
  - SFML 3.0.x (modulos graphics, window y system)

COMPILAR
  Linux / macOS:
    g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o juego -lsfml-graphics -lsfml-window -lsfml-system

  Windows (MinGW, SFML instalado en C:\SFML-3.0.2):
    g++ -std=c++17 -Iinclude -IC:\SFML-3.0.2\include main.cpp src\*.cpp -o juego.exe -LC:\SFML-3.0.2\lib -lsfml-graphics -lsfml-window -lsfml-system
    Copiar sfml-graphics-3.dll, sfml-window-3.dll y sfml-system-3.dll junto a juego.exe.

  Visual Studio:
    Agregar main.cpp y src\*.cpp al proyecto, usar C++17, agregar "include" y el
    include de SFML a los directorios de inclusion, y enlazar sfml-graphics.lib,
    sfml-window.lib y sfml-system.lib.

EJECUTAR
  Ejecutar desde esta carpeta (las imagenes se cargan con la ruta assets/images/...):
    ./juego        (Linux / macOS)
    juego.exe      (Windows)
  Los mensajes y las respuestas de los desafios se escriben en la consola.

CONTROLES
  W A S D   mover al jugador
  0 - 7     ir a la habitacion con ese numero (si hay una puerta)
  E         recoger objeto
  F         resolver el desafio de la habitacion
  U         usar botiquin
  I         inventario
  H         historial
  M         mapa

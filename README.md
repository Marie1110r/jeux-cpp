# Jeux en C++ dans la console

Deux jeux classiques programmés en **C++**, jouables dans le terminal Windows.

Créé le 12/10/2025.

## Les jeux

- **Snake** (`snake.cpp`) : le serpent se déplace au clavier, mange les fruits, grandit et marque des points. Utilise `conio.h` et `windows.h` pour lire les touches et positionner le curseur.
- **Morpion** (`morpion.cpp`) : morpion à deux joueurs sur une grille 3x3.

## Compiler et lancer

Sous Windows, avec g++ (MinGW) :

```bash
g++ snake.cpp -o snake.exe
./snake.exe

g++ morpion.cpp -o morpion.exe
./morpion.exe
```

Snake utilise des bibliothèques propres à Windows : il ne compile pas tel quel sous Linux ou macOS.

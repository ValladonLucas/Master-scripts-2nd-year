[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/uL7M5cYm)
# 5imi_animation

## Compilation 

### Depuis le CMakeLists.txt

```sh 
mkdir build
cd build
cmake ..
make
cd ../projet
../build/pgm
```

ou 

```sh 
cd projet
mkdir ../build
cmake .. -B ../build
make -C ../build
../build/pgm
```

### Depuis un IDE (VSCode, QtCreator, etc).

Le projet fonctionne sous windows avec Qt5 et cmake.
Le dossier glew à ajouter dans extern est disponible sur le e-campus.

Le répertoire d'execution doit être dans projet/
C'est a dire que le répertoire data/ doit être accessible.

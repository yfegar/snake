# snake

Youna Fegar - IMAC 1 - TD 1

## 1. Arborescence du projet

    snake/
    └── build/
    └── src/
        └── food.cpp
        └── food.hpp
        └── main.cpp
        └── plateau.cpp
        └── plateau.hpp
        └── position.cpp
        └── position.hpp
        └── snake.cpp
        └── snake.hpp
    ├── .gitignore  
    ├── CMakeLists.txt
    ├── README.md


## 2. Organisation du code


## 3. Difficultés rencontrées 

### Séparer les fonctions en plusieurs fichiers 

J'ai tout de suite cherché à diviser mon travail en plusieurs fichiers pour mieux segmenter les parties du code. Néanmoins, cela n'a pas fonctionné au début. J'ai compris que cela était dû au fait que je ne compilais pas ces nouveaux fichiers dans `CMakeLists.txt`. 


### Faire avancer le snake en prenant en compte la nourriture

J'ai essayé plusieurs méthodes pour séparer les actions et vérifications en fonctions. J'ai fini par adopter cette méthode :

`Position prochaine_position(Snake const& snake)`
qui détermine la nouvelle position de la tête et le déplacement à effectuer dans le direction du snake.

`bool avancer(Snake& snake, Position food)`
qui prend en compte cette nouvelle position, qui regarde si une nourriture se trouve à cette position. 
Si oui, on ajoute un élément au corps du snake et on augmente le score de 1 point. 
Si non, on enlève un élément du corps du snake pour le faire avancer. 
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


## 3. Amélioration apportée

J'ai choisi d'implémenter l'amélioration de personnalisation des commandes. Ainsi, quand le jeu commence, le joueur a le choix entre deux options dans le menu : 
- flèches (haut, bas, gauche, droite)
- touches ZQSD

Pour ajouter cette fonctionnalité, j'ai repris la partie du code qui permettait de détecter les touches tapées avec terminal_ctrl et je l'ai adapté pour reconnaître les touches ZQSD.

J'ai eu une erreur à ma première tentative, et j'ai compris que c'était dû à l'utilisation des touches en minuscule. 
À la base, par exemple pour la touche D, ma condition ressemblait à ceci : 

`if (*key == terminal_ctrl::KeyCode::KEY_D)`

Mais cela n'avait d'effet que si le joueur tapait la lettre en majuscule. Alors, j'ai ajouté une conversion avec la lettre minuscule. 


`if (*key == terminal_ctrl::KeyCode::KEY_D || *key == static_cast<terminal_ctrl::KeyCode>('d'))`


## 4. Bilan et difficultés rencontrées 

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
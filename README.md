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

### 2.1 Rôle des différents fichiers 

| Fichier | Rôle | 
|:-------- |:--------|
| main.cpp     | Déroulement du jeu et coordination des différentes fonctions   |
| food.cpp     | Fonction d'apparition de la nourriture   |
| plateau.cpp     | Gestion du plateau de jeu (dimensions et murs)   |
| position.cpp     | Structure Position : représentation d'un élément sur le plateau  |
| snake.cpp     | Définition du serpent (déplacements, direction et score)   |

### 2.2 Principales fonctions du jeu

| Fonction | Rôle | 
|:-------- |:--------|
| choisir_grille()   | Demande au joueur de choisir la taille du plateau   |
| choisir_commandes()     | Demande au joueur de choisir entre les flèches directionnelles et les touches ZQSD   |
| prochaine_position()     | Calcule la prochaine position de la tête du serpent en fonction de sa direction   |
| avancer()     | Déplace le serpend d'une case en vérifiant s'il mange une nourriture  |
| spawn_food()     | Génère une nourriture à une position aléatoire sur le plateau, en évitant le corps du serpent  |
| draw()     | Affiche le plateau, le serpent et la nourriture dans le terminal  |



## 3. Amélioration apportée

### 3.1 Personnalisation des commandes

J'ai choisi d'implémenter l'amélioration de personnalisation des commandes. Ainsi, quand le jeu commence, le joueur a le choix entre deux options dans le menu : 
- flèches directionnelles (haut, bas, gauche, droite)
- touches ZQSD

Pour ajouter cette fonctionnalité, j'ai repris la partie du code qui permettait de détecter les touches tapées avec terminal_ctrl et je l'ai adapté pour reconnaître les touches ZQSD.

J'ai eu une erreur à ma première tentative, et j'ai compris que c'était dû à l'utilisation des touches en minuscule. 
À la base, par exemple pour la touche D, ma condition ressemblait à ceci : 

`if (*key == terminal_ctrl::KeyCode::KEY_D)`

Mais cela n'avait d'effet que si le joueur tapait la lettre en majuscule. Alors, j'ai ajouté une conversion avec la lettre minuscule. 


`if (*key == terminal_ctrl::KeyCode::KEY_D || *key == static_cast<terminal_ctrl::KeyCode>('d'))`


## 4. Bilan et difficultés rencontrées 

### 4.1 Séparer les fonctions en plusieurs fichiers 

J'ai tout de suite cherché à diviser mon travail en plusieurs fichiers pour mieux segmenter les parties du code. Néanmoins, cela n'a pas fonctionné au début. J'ai compris que cela était dû au fait que je ne compilais pas ces nouveaux fichiers dans `CMakeLists.txt`. 


### 4.2 Faire avancer le snake en prenant en compte la nourriture

J'ai essayé plusieurs méthodes pour séparer les actions et vérifications en fonctions. J'ai fini par adopter cette méthode :

`Position prochaine_position(Snake const& snake)`
qui détermine la nouvelle position de la tête et le déplacement à effectuer dans le direction du snake.

`bool avancer(Snake& snake, Position food)`
qui prend en compte cette nouvelle position, qui regarde si une nourriture se trouve à cette position. 
Si oui, on ajoute un élément au corps du snake et on augmente le score de 1 point. 
Si non, on enlève un élément du corps du snake pour le faire avancer. 

### 4.3 Bilan 

Programmer ce jeu m'a permis de gagner en aisance avec le C++ et avec les logiques mises en place dans un jeu comme celui-ci. 
J'étais un peu intimidée au premier abord, mais les différents TDs du semestre m'ont bien préparés à l'exercice. 
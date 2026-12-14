#include "plateau.hpp"

bool Plateau::est_un_mur(Position position) const {
    return position.x <= 0 || position.x >= width - 1 || position.y <= 0 || position.y >= height - 1;
}


//     void Afficher()
//     {
//         // mur du haut
//         std::cout << '+';
//         for(int i {0}; i < width; i++)
//         {
//             std::cout << '-';
//         }
//         std::cout << '+' << std::endl;

//         // murs gauche et droite
//         for(int colonne { 0 }; colonne < height; colonne ++)
//         {
//             std::cout << '|';
//             for(int ligne { 0 }; ligne < width; ligne ++)
//             {
//                 std::cout << " ";
//             }   
//             std::cout << '|' << std::endl; 
//         }

//         // mur du bas
//         std::cout << '+';
//         for(int i {0}; i < width; i++)
//         {
//             std::cout << '-';
//         }
//         std::cout << '+' << std::endl;
//     }
// };

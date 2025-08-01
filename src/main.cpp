#include <iostream>
#include <string>
#include <vector>

#include "graphe.h"
#include "image.h"



int main()
{
    int choix = -1;
    std::string nomFichier1;
    std::string nomFichier2;
    
    Graphe img1;
    Graphe img2;



    while (true)
    {
        if (!img1.estBienCharger())
        {
            std::cout << "Bonjour, veuillez charger une image.\n";
            std::cout << "Chemin de l'image à charger : ";
            std::cin >> nomFichier1;
            img1 = Graphe (nomFichier1);
            img1.afficheSurlaConsole();
            continue;
        }


        std::cout << "\n==================== MENU ====================\n";
        std::cout << "1. Sauvegarder l'image dans un fichier pgm\n";
        std::cout << "2. Construction de l'image distant d'une forme\n";
        std::cout << "3. Projection d'un pixel d'une image sur une forme\n";
        std::cout << "4. Union de deux formes et projection d'un pixel sur cette union\n";
        std::cout << "5. Remettre l'image d'origine (Inverse) \n";
        std::cout << "6. Charger une autre image\n";
        std::cout << "7. Afficher l'image sur la console (couleur) \n";
        std::cout << "0. Fermer le programme\n";
        std::cout << "Votre choix : ";

        std::cin >> choix;

        switch (choix)
        {
            case 0:
            {
                std::cout << "Programme terminée !\n";
                return 0;
            }
            case 1:
            {
                std::cout << "Chemin où sauvegarder l'image : ";
                std::cin >> nomFichier1;
                img1.sauvegarderImage(nomFichier1);
                std::cout << "L'image a bien été sauvegarder. \n";
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            case 2:
            {
                img1.calculImageDistant();
                std::cout << "L'image de distant a bien été réaliser. \n";
                std::cout << "L'image distant a bien été réaliser. \n";
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            case 3:
            {
                int x, y;
                std::cout << "Quelle point voulez vous projetez. \n";
                std::cout << "Valeur x : ";
                std::cin >> x;
                std::cout << "Valeur y : ";
                std::cin >> y;
                Vecteur2D res = img1.projection(x, y);
                std::cout << "La projection de (" << x << ", " << y << ") vaut (" <<
                res.x << ", " << res.y << ")\n";
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            case 4:
            {
                if(!img1.distantRealiser()) img1.calculImageDistant();
                std::cout << "Veuillez charger une seconde image pour l'union.\n";
                std::cout << "Chemin de l'image à charger : ";
                std::cin >> nomFichier2;
                img2 = Graphe (nomFichier2);
                img2.calculImageDistant();
                img1.unionImage(img2);
                std::cout << "L'image a bien été charger. \n";
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            case 5:
            {
                img1.calculImageOrigine();
                std::cout << "L'image d'origine a bien été charger. \n";
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            case 6:
            {
                Graphe tmp;
                img1 = tmp;
                break;
            }
            case 7:
            {
                img1.afficheSurlaConsole();
                std::cout << "Appuyez sur une touche pour revenir au menu ...\n";
                std::cin.get();
                break;
            }
            default:
            {
                std::cout << "Mauvaise lecture !\n";
                break;
            }
        }
    }
}

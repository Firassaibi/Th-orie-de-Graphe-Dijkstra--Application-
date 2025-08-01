#include <iostream>
#include <queue>

#include "graphe.h"
#include "image.h"
#include "vecteur.h"


Graphe::Graphe() : tabDistance(nullptr), tabPredecesseur(nullptr), imageDistantRealiser(false) {}


Graphe::Graphe(const std::string& nomDuFichier) :
    img(nomDuFichier),
    tabDistance(nullptr),
    tabPredecesseur(nullptr),
    imageDistantRealiser(false)
{
    if (img.estCharger())
    {
        const int hauteur = img.getHauteur();
        const int largeur = img.getLargeur();
        
        tabPredecesseur = new Vecteur2D [hauteur*largeur];
        tabDistance = new int [hauteur*largeur];
        
        calculDistanceEtPredecesseur();
        imageDistantRealiser = true;
    }
}


void Graphe::operator=(const Graphe& g)
{
    if (g.estBienCharger())
    {
        const int hauteur = g.img.getHauteur();
        const int largeur = g.img.getLargeur();

        img = g.img;
        
        if (imageDistantRealiser)
        {
            delete[] tabDistance;
            delete[] tabPredecesseur;
        }
        
        tabDistance = new int [hauteur*largeur];
        tabPredecesseur = new Vecteur2D [hauteur*largeur];

        for (int i = 0; i < hauteur; ++i)
        {
            for (int j = 0; j < largeur; ++j)
            {
                tabDistance[i*largeur + j] = g.tabDistance[i*largeur + j];
                tabPredecesseur[i*largeur + j] = g.tabPredecesseur[i*largeur + j];
            }
        }

        calculDistanceEtPredecesseur();
        imageDistantRealiser = true;
    }
    else
    {
        img = g.img;
    }

}


Graphe::~Graphe()
{
    if (imageDistantRealiser)
    {
        delete[] tabDistance;
        delete[] tabPredecesseur;
        
        tabDistance = nullptr;
        tabPredecesseur = nullptr;
    }
}

bool Graphe::estBienCharger() const
{
    return img.estCharger();
}

bool Graphe::distantRealiser() const
{
    return imageDistantRealiser;
}


void Graphe::afficheSurlaConsole() const
{
    img.afficheSurlaConsole();
}


void Graphe::sauvegarderImage(const std::string& nomDuFichier) const
{
    img.sauvegarderImage(nomDuFichier);
}


void Graphe::calculImageOrigine()
{
    const int hauteur = img.getHauteur();
    const int largeur = img.getLargeur();

    for (int i = 0; i < hauteur; ++i)
    {
        for (int j = 0; j < largeur; ++j)
        {
            if (!img.estNoir(i, j)) 
            {
                img.setPixel(i, j, 255);
            }
  
        }
    }
    imageDistantRealiser = false;
}


void Graphe::calculImageDistant()
{
    const int hauteur = img.getHauteur();
    const int largeur = img.getLargeur();

    for (int i = 0; i < hauteur; ++i)
    {
        for (int j = 0; j < largeur; ++j)
        {
            Pixel valeur = tabDistance[i*largeur + j];
            if (valeur > 255) valeur = 255;
            img.setPixel(i, j, valeur);
        }

    }
    imageDistantRealiser = true;
}


void Graphe::calculDistanceEtPredecesseur()
{
    const int hauteur = img.getHauteur();
    const int largeur = img.getLargeur();
   

    std::priority_queue<Vecteur3D> fileDePriorite;


    // Directions pour les voisins
    // (0 : Ouest), (1 : NordOuest), (2 : Nord), (3 : NordEst)
    // (4 : Est), (5 : SudEst), (6 : Sud), (7 : SudOuest)
    const int dx[] = {0, 1, 1, 1, 0, -1, -1, -1};
    const int dy[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    const int valuation[] = {2, 3, 2, 3, 2, 3, 2, 3}; // 2 pour les côtés, 3 pour les diagonales

    // Initialisation : ajouter tous les pixels noirs à la file
    for (int i = 0; i < hauteur; ++i)
    {
        for (int j = 0; j < largeur; ++j)
        {
            if (img.estNoir(i, j)) 
            {
                tabDistance[i*largeur + j] = 0;
                tabPredecesseur[i*largeur + j] = {i, j};

                fileDePriorite.push({0, i, j});
            }
            else
            {
                tabDistance[i*largeur + j] = 999999;
            }
        }
    }

    // Début : Dijkstra
    while (!fileDePriorite.empty()) 
    {
        Vecteur3D celluleCourante = fileDePriorite.top();
        fileDePriorite.pop();


        // Parcour des voisins
        for (int k = 0; k < 8; ++k) 
        {
            int newHauteur = celluleCourante.y + dx[k];
            int newLargeur = celluleCourante.z + dy[k];            

            if (img.estValide(newHauteur, newLargeur))
            {
                int newDst = celluleCourante.x + valuation[k];
                int index = newHauteur*largeur + newLargeur;
                if (newDst < tabDistance[index])
                {
                    tabDistance[index] = newDst;
                    tabPredecesseur[index] = {celluleCourante.y, celluleCourante.z};
                    fileDePriorite.push({newDst, newHauteur, newLargeur});
                }
            }
        }
    }
}

Vecteur2D Graphe::projection(int x, int y) const
{
    if(!img.estValide(x, y))
    {
        std::cout << "Le point de projection n'est pas valide !\n";
        return {-1, -1};
    }

    const int largeur = img.getLargeur();

    Vecteur2D res = {x, y};
    while (!img.estNoir(res.x, res.y))
    {
        res = tabPredecesseur[res.x*largeur + res.y];
    }
    return res;
}

void Graphe::unionImage(const Graphe& g)
{
    const int hauteur = g.img.getHauteur();
    const int largeur = g.img.getLargeur();

    if(hauteur != img.getHauteur() || largeur != img.getLargeur())
    {
        std::cout << "Union non faite, taille des images différentes !\n";
        return;
    }

    for (int i = 0; i < hauteur; ++i)
    {
        for (int j = 0; j < largeur; ++j)
        {
            int index = i*largeur + j;
            if (g.tabDistance[index] < tabDistance[index])
            {
                tabDistance[index] = g.tabDistance[index];
                tabPredecesseur[index] = g.tabPredecesseur[index];

                Pixel valeur = tabDistance[i*largeur + j];
                if (valeur > 255) valeur = 255;
                img.setPixel(i, j, valeur);
            }
        }
    }
}

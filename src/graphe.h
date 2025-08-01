#ifndef GRAPHE_H
#define GRAPHE_H 

#include <string>

#include "image.h"
#include "vecteur.h"

/**
 * @class Graphe
 * @brief Permet de réaliser les différentes opérations liée au sujet de TP.
 */
class Graphe {
public:
    /**
     * @brief Constructeur par défaut.
     */
    Graphe();
    
    /**
     * @brief Constructeur avec paramétre.
     * @param nomDuFichier Chemin vers le fichier de l'image à stocker.
     */
    Graphe(const std::string& nomDuFichier);
    
    /**
     * @brief Destructeur de la classe.
     */
    ~Graphe();

    /**
     * @brief Réalise l'image par défaut.
     */
    void calculImageOrigine();

    /**
     * @brief Calcul Image distant.
     */
    void calculImageDistant();

    /**
     * @brief Permet d'exporter l'image dans un fichier pgm.
     */
    void sauvegarderImage(const std::string& nomDuFichier) const;

    /**
     * @brief Permet d'exporter les informations sur les predecesseur de chaque pixel.
     */
    void sauvegarderPredecesseur(const std::string& nomDuFichier) const;

    /**
     * @brief Vérifie si l'image est bien stocker.
     * @result Vrai si l'image est bien stocker.
     */
    bool estBienCharger() const;

    /**
     * @brief Vérifie si l'image a été réaliser.
     * @result Vrai si l'image distant a été faite.
     */
    bool distantRealiser() const;
    
    /**
     * @brief Permet d'afficher l'image sur la console.
     */
    void afficheSurlaConsole() const;

    /**
     * @brief Operateur d'aféctation.
     */
    void operator=(const Graphe& g);

    /**
     * @brief Revoie la projection d'un point.
     * @param x Hauteur.
     * @param y Largeur.
     * @result Résultat de la projection.
     */
    Vecteur2D projection(int x, int y) const;

    void unionImage(const Graphe& g);

private:
   Image img; ///< L'image stocker dans le graphe.
   int* tabDistance; ///< Tableau des distances de chaque pixel de l'image.
   Vecteur2D* tabPredecesseur; ///< Tableau des prédecesseurs de chaque pixel.
   bool imageDistantRealiser; ///< Indique si l'image distant a été réaliser;

    /**
     * @brief Permet de remplir le tableau des distance et des predecesseurs.
     */
    void calculDistanceEtPredecesseur();
};


 #endif /* GRAPHE_H */
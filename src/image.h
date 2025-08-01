#ifndef IMAGE_H
#define IMAGE_H 

#include <string>


typedef int Pixel;

/**
 * @class Image
 * @brief Permet de stocker ou d'exporter une image pgm au format ASCII (P2).
 */
class Image {
public:
    
    /**
     * @brief Constructeur par défaut.
     * @param nomDuFichier Chemin vers le fichier à stocker.
     */
    Image();

    /**
     * @brief Constructeur par défaut.
     * @param nomDuFichier Chemin vers le fichier à stocker.
     */
    Image(const std::string& nomDuFichier);

    /**
     * @brief Constructeur par copie.
     * @param img Nom de l'image à copier.
     */
    Image(const Image& img);

    /**
     * @brief Destructeur de la classe.
     */
    ~Image();
    
    /**
     * @brief Hauteur de l'image.
     */
    int getHauteur() const;

    /**
     * @brief Largeur de l'image.
     */
    int getLargeur() const;

    /**
     * @brief Pixel de coordonnée (x, y)
     * @param x Hauteur.
     * @param y Largeur.
     * @result Valeur numérique du pixel.
     */
    Pixel getPixel(int x, int y) const;
    
    /**
     * @brief Permet de modifier le pixel (x, y) de l'image.
     * @param x Hauteur.
     * @param y Largeur.
     * @param valeur Valeur numérique du pixel.
     */
    void setPixel(int x, int y, Pixel valeur);

    /**
     * @brief Vérifie si le pixel (x, y) est Noir.
     * @param x Hauteur.
     * @param y Largeur.
     * @result Vrai si le pixel (x, y) est Noir.
     */
    bool estNoir(int x, int y) const;

    /**
     * @brief Vérifie si la coordonée (x, y) est valide.
     * @param x Hauteur.
     * @param y Largeur.
     * @result Vrai si le pixel (x, y) appartient à l'image.
     */
    bool estValide(int x, int y) const;

    /**
     * @brief Vérifie si l'image est bien stocker.
     * @result Vrai si l'image est bien stocker.
     */
    bool estCharger() const;

    /**
     * @brief Permet d'exporter l'image dans un fichier pgm.
     */
    void sauvegarderImage(const std::string& nomDuFichier) const;

    /**
     * @brief Permet d'afficher l'image sur la console.
     */
    void afficheSurlaConsole() const;

    /**
     * @brief Operateur d'aféctation.
     */
    void operator=(const Image& img);

private:
    bool estBienCharger; ///< Si l'image est bien stocker.
    int hauteurImage; ///< Nombres de lignes dans l'image.
    int largeurImage; ///< Nombres de colonnes dans l'image.
    Pixel* pixelsImage; ///< Tableau des pixels de l'image.
};


#endif /* IMAGE_H */
 
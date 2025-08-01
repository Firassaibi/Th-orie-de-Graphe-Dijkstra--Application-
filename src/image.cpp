#include <fstream>
#include <iostream>
#include <string>
#include <cassert>

#include "image.h"


Image::Image() :
    estBienCharger(false),
    hauteurImage(0),
    largeurImage(0),
    pixelsImage(nullptr)
{}


Image::Image(const std::string& nomDuFichier) : estBienCharger(false)
{
    std::ifstream monImage(nomDuFichier);
    if (!monImage.is_open())
    {
        std::cerr << "Erreur d'ouverture du fichier : " << nomDuFichier << std::endl;
        return;
    }

    std::string p2;
    int intensite;

    monImage >> p2;
    monImage >> largeurImage >> hauteurImage;
    monImage >> intensite;
   
    pixelsImage = new Pixel [hauteurImage*largeurImage];
    for (int i = 0; i < hauteurImage*largeurImage; ++i)
    {
        monImage >> pixelsImage[i];
    }
    
    monImage.close();
    estBienCharger = true;
}

void Image::operator=(const Image& img)
{
    if (img.estCharger())
    {
        delete[] pixelsImage;
        
        hauteurImage = img.hauteurImage;
        largeurImage = img.largeurImage;
        
        pixelsImage = new Pixel [hauteurImage*largeurImage];
        
        for (int i = 0; i < hauteurImage*largeurImage; ++i)
        {
            pixelsImage[i] = img.pixelsImage[i];
        }
        estBienCharger = true;
    }
    else
    {
        estBienCharger = false;

        hauteurImage = 0;
        largeurImage = 0;
    }
}


Image::Image(const Image& img)
{
    *this = img;
}


void Image::sauvegarderImage(const std::string& nomDuFichier) const
{
    std::ofstream monImage(nomDuFichier);
    if (!monImage.is_open())
    {
        std::cerr << "Erreur lors de l'ouverture ou la création du fichier : " << nomDuFichier << std::endl;
        return;
    }

    monImage << "P2" << '\n';
    monImage << largeurImage << " " << hauteurImage << '\n';
    monImage << "255" << '\n';

    for (int i = 0; i < hauteurImage; ++i)
    {
        for(int j = 0; j < largeurImage; ++j)
        {
            monImage << pixelsImage[i*largeurImage + j] << " ";
        }
        monImage << '\n';
    }
    
    monImage.close();
}


Image::~Image()
{
    if (estBienCharger)
    {
        delete[] pixelsImage;
        pixelsImage = nullptr;
    }
}


int Image::getHauteur() const
{
    return hauteurImage;
}


int Image::getLargeur() const
{
    return largeurImage;
}


bool Image::estCharger() const
{
    return estBienCharger;
}


bool Image::estValide(int x, int y) const
{
    return x >= 0 && x < hauteurImage && y >= 0 && y < largeurImage;
}


void Image::setPixel(int x, int y, Pixel valeur)
{
    assert(estValide(x, y));

    pixelsImage[x*largeurImage + y] = valeur;
}


Pixel Image::getPixel(int x, int y) const
{
    assert(estValide(x, y));

    return pixelsImage[x*largeurImage + y];
}

bool Image::estNoir(int x, int y) const
{
    return getPixel(x, y) == 0;
}


void Image::afficheSurlaConsole() const
{
    for (int i = 0; i < hauteurImage; ++i)
    {
        for(int j = 0; j < largeurImage; ++j)
        {
            std::cout << "\033[48;5;" << getPixel(i, j) << "m  ";
        }

        std::cout << "\033[0m" << std::endl;
    }

    std::cout << "\033[0m" << std::endl;
}

#ifndef VECTEUR_H
#define VECTEUR_H



struct Vecteur2D
{
    int x;
    int y;
};


struct Vecteur3D
{
    int x;
    int y;
    int z;

    bool operator<(const Vecteur3D& v) const;
};


#endif /* VECTEUR_H */

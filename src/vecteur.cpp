#include "vecteur.h"


bool Vecteur3D::operator<(const Vecteur3D& v) const
{
    return x < v.x;
}

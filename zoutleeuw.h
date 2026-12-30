#ifndef ZOUTLEEUW_H
#define ZOUTLEEUW_H

#include "basisplaats.h"

class Zoutleeuw: public Basisplaats
{
public:
    Zoutleeuw();

    std::string toonWeerSamenvatting(bool toonDatum=true) const override;
};
/* Vereiste 33: 33. correct usage of inline function
    Dit is een zuivere conversie functie en kan makkelijk door andere cpp bestanden include worden. */
inline double msNaarKmh(double windMs)
{
    return windMs * 3.6;
}
#endif // ZOUTLEEUW_H

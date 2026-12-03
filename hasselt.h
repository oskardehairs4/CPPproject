#ifndef HASSELT_H
#define HASSELT_H
#include "basisplaats.h"

/* Vereiste 4: 4. useful and correct inheritance (explain why)
 *
 Hasselt is een klasse die alle basisparameters van de parentklasse overneemt maar een extra functionaliteit toevoegt. */

class Hasselt : public Basisplaats
{
private:
    int kansOpRegen;
public:
    Hasselt();

    int getKansOpRegen() const;
};

#endif // HASSELT_H

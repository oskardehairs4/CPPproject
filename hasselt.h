#ifndef HASSELT_H
#define HASSELT_H
#include "basisplaats.h"

/* Vereiste 13: 13. correct protections (for header files)
 * ifndef, define en endif zijn aanwezig in deze childe klasse Hasselt
 */

/* Vereiste 4: 4. useful and correct inheritance (explain why)
 *
 Hasselt is een klasse die alle basisparameters van de parentklasse overneemt maar extra functionaliteit toevoegt. */

class Hasselt : public Basisplaats
{
private:
    //int kansOpRegen;
    double regenMm1u = 0.0;
public:
    Hasselt();


    double getRegenMm1u() const;
    void setRegenMm1u(double mm);
    std::string toonWeerSamenvatting() const override;
};

#endif // HASSELT_H

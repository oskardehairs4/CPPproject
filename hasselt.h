#ifndef HASSELT_H
#define HASSELT_H
#include "basisplaats.h"

#include <cstdint>

/* Vereiste 13: 13. correct protections (for header files)
 * ifndef, define en endif zijn aanwezig in deze childe klasse Hasselt
 */

/* Vereiste 4: 4. useful and correct inheritance (explain why)
 *
 Hasselt is een klasse die alle basisparameters van de parentklasse overneemt maar extra functionaliteit toevoegt. */

class Hasselt : public Basisplaats
{
private:
/* Vereiste 37: 37. 2 useful unsigned chars or other better usage of memory efficient type
    regenMm1u en temperatuur (uit basisplaats.h) zijn meestal kleine waarden en altijd positief, zo kunnen we een 8-bit unisgned type
    nemen voor memory efficient te zijn. S*/
    std::uint8_t regenMm1u = 0.0;
/* Vereiste 21: 21. at least 2 default constructors
    De default constructor Hasselt() in deze klasse en die in basisplaats.h, zijn 2 goede toepassingen.*/
public:
    Hasselt() = default;


    double getRegenMm1u() const;
    void setRegenMm1u(double mm);
    std::string toonWeerSamenvatting(bool toonDatum= true) const override;
};

#endif // HASSELT_H

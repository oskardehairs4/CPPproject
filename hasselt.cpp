#include "hasselt.h"
#include <stdexcept>



/* Vereiste 32: 32. useful getters and setters for member variables
    In Hasselt klasse wordt de variebele regenMM1u dus de mm regen van afgelopen uur geinstantieerd en 1 getter en 1 setter gemaakt,
    in basisplaats zijn er aantal andere getters zoals getDatum.*/
double Hasselt::getRegenMm1u() const
{
    return regenMm1u;
}

/* Vereiste 48: 48. useful exception handling
    Stel als je het aantal regen in mm zou willen aanpassen, is het belangrijk dat er geen negatieve waarde mag ingegeven worden.*/
void Hasselt::setRegenMm1u(double mm)
{
    if (mm < 0.0) {
        throw std::invalid_argument("Regenval in mm kan niet negatief zijn.");
    }
    regenMm1u = mm;
}

std::string Hasselt::toonWeerSamenvatting(bool toonDatum) const {
    return  "extra voor Hasselt" + std::to_string(regenMm1u) + "regen %";
}
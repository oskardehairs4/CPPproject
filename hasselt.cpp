#include "hasselt.h"

Hasselt::Hasselt() {}

/* Vereiste 32: 32. useful getters and setters for member variables
    In Hasselt klasse wordt de variebele regenMM1u dus de mm regen van afgelopen uur geinstantieerd en 1 getter en 1 setter gemaakt,
    in basisplaats zijn er aantal andere getters zoals getDatum.*/
double Hasselt::getRegenMm1u() const
{
    return regenMm1u;
}

void Hasselt::setRegenMm1u(double mm)
{
    regenMm1u = mm;
}

std::string Hasselt::toonWeerSamenvatting() const {
    return  "extra voor Hasselt" + std::to_string(regenMm1u) + "regen %";
}
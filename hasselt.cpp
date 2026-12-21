#include "hasselt.h"

Hasselt::Hasselt() {}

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
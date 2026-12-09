#include "hasselt.h"

Hasselt::Hasselt() {}

int Hasselt::getKansOpRegen() const
{
    return kansOpRegen;
}

std::string Hasselt::toonWeerSamenvatting() const {
    return  "extra voor Hasselt" + std::to_string(kansOpRegen) + "regen %";
}
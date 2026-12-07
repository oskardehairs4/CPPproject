#include "basisplaats.h"


Basisplaats::Basisplaats() {}

int Basisplaats::getTemperatuur() const
{
    return temperatuur;
}

std::string Basisplaats::getDatum() const
{
    return datum;
}

std::string Basisplaats::toonWeerSamenvatting() const {
    return naam + " (" + datum + "): " + std::to_string(temperatuur) + "°C";
}
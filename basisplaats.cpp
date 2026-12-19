#include "basisplaats.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

// code voor het verkrijgen van de datum van vandaag
namespace {
std::string huidigeDatumAlsString()
{
    auto nu = std::chrono::system_clock::now();
    std::time_t tijdNu = std::chrono::system_clock::to_time_t(nu);

    std::tm lokaleTijd{};
#if defined(_WIN32)
    localtime_s(&lokaleTijd, &tijdNu);
#else
    localtime_r(&tijdNu, &lokaleTijd);
#endif

    std::ostringstream oss;
    oss << std::put_time(&lokaleTijd, "%Y-%m-%d");
    return oss.str();
}
} // namespace

/* Vereiste 25: 25. member initialization in constructors (the stuff behind a colon)
 * de basisplaats::Basisplaats() is een voorbeeld van member initialisatie
*/
Basisplaats::Basisplaats()
    : naam("Onbekend")
    , temperatuur(0)
    , datum(huidigeDatumAlsString())
{ }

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
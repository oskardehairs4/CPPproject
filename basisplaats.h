#ifndef BASISPLAATS_H
#define BASISPLAATS_H

#include <string>
#include <cstdint>
/* Vereiste 44: 44. useful string class usage (c++ functionality)
    in deze klasse, wordt meerdere malen std::string gebruikt voor variabelen zoals datum, naam en functies zoals getDatum. */

class Basisplaats
{
/* Vereiste 3: 3. useful and correct encapsulation (explain why)

  de private data zoals naam, temperatuur zijn enkel toegankelijk vanuit deze klasse en kunnen enkel opgeroepen via public getters.*/

/* Vereiste 31: 31. 31. useful member variabel

    in deze klasse zijn variabelen zoals naam, temperatuur en datum nuttige member variabelen. */
private:
    std::string naam;
    std::uint8_t temperatuur;
    std::string datum; // mss andere type gebruiken

/* Vereiste 7: 7. useful and correct base class
 *
 * De basisplaats klasse wordt gebruikt als de basis voor weerklasses zoals Hasselt en Zoutleeuw en is dus een "foundiatonal klasse". */
public:
    Basisplaats();
    virtual ~Basisplaats() = default; // virtuele destructor

    int getTemperatuur() const;
    std::string getDatum() const;
/* Vereiste 9: 9. useful and correct virtual function
    Deze functie toonWeerSamenvatting wordt override in de child klassen en krijgt daar een eigen invulling. */

    virtual std::string toonWeerSamenvatting(bool toonDatum = true) const;
};

#endif // BASISPLAATS_H

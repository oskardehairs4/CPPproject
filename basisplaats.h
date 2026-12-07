#ifndef BASISPLAATS_H
#define BASISPLAATS_H

#include <string>

class Basisplaats
{
/* Vereiste 3: 3. useful and correct encapsulation (explain why)

  de private data zoals naam, temperatuur zijn enkel toegankelijk vanuit deze klasse en kunnen enkel opgeroepen via public getters.*/
private:
    std::string naam;
    int temperatuur;
    std::string datum; // mss andere type gebruiken

/* Vereiste 7: 7. useful and correct base class
 *
 * De basisplaats klasse wordt gebruikt als de basis voor mijn weerklasse zoals Hasselt en Zoutleeuw en is dus een "foundiatonal klasse". */
public:
    Basisplaats();
    virtual ~Basisplaats() = default; // virtuele destructor

    int getTemperatuur() const;
    std::string getDatum() const;
/* Vereiste 9: 9. useful and correct virtual function

    Deze functie toonWeerSamenvatting wordt override in de child klassen en krijgt daar een eigen invulling,
    in deze klasse krijgt het geen body. */
    virtual std::string toonWeerSamenvatting() const;
};

#endif // BASISPLAATS_H

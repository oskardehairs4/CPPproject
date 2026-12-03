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

public:
    Basisplaats();


    int getTemperatuur() const;
    std::string getDatum() const;
};

#endif // BASISPLAATS_H

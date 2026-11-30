#ifndef BASISPLAATS_H
#define BASISPLAATS_H

#include <string>

class Basisplaats
{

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

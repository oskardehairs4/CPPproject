#ifndef ZOUTLEEUW_H
#define ZOUTLEEUW_H

#include "basisplaats.h"

class Zoutleeuw: public Basisplaats
{
public:
    Zoutleeuw();

    std::string toonWeerSamenvatting() const override;
};

#endif // ZOUTLEEUW_H

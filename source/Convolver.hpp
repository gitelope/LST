
#ifndef Convolver_hpp
#define Convolver_hpp

#include "Source2.hpp"
#include "Source.h"

class Convolver : public Source2 {
public:
    virtual ~Convolver()=0;
    // perhaps better to use a pointer of some sort instead
    virtual void AddNewImpulseResponse(std::vector<double> const & IR) = 0;
    virtual void AddNewSource(SharedSource const & source) = 0;
};

#endif
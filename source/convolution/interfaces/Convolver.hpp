
#ifndef LST_Convolver_hpp
#define LST_Convolver_hpp

#include "Source.hpp"
#include <vector>

class Convolver : public lst::Source {
public:
    virtual ~Convolver()=0;
    // perhaps better to use a pointer of some sort instead
    virtual void AddNewImpulseResponse(std::vector<double> const & IR) = 0;
    virtual void AddNewSource(Source & source) = 0;
};

#endif
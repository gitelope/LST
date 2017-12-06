
#ifndef LST_ConvolverSingleSource_hpp
#define LST_ConvolverSingleSource_hpp

#include "Convolver.hpp"

class ConvolverSingleSource : public Convolver {
public:
    virtual ~ConvolverSingleSource()=0;
    
    virtual bool hasSameSource(Source const & source) const = 0;
};

#endif
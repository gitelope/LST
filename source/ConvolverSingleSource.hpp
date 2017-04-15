
#ifndef ConvolverSingleSource_hpp
#define ConvolverSingleSource_hpp

#include "Convolver.hpp"

class ConvolverSingleSource : public Convolver {
public:
    virtual ~ConvolverSingleSource()=0;
    
    virtual bool hasSameSource(SharedSource const & source) const = 0;
};

#endif
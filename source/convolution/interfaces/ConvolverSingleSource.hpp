
#ifndef LST_ConvolverSingleSource_hpp
#define LST_ConvolverSingleSource_hpp

#include "Convolver.hpp"

namespace lst
{

class ConvolverSingleSource : public Convolver {
public:
    virtual ~ConvolverSingleSource()=0;
    virtual bool hasSameSource(Source const & source) const = 0;
};

} // namespace lst

#endif
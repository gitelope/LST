
#ifndef LST_Convolver_hpp
#define LST_Convolver_hpp

#include "../../Source.hpp"
#include <vector>

namespace lst
{

class Convolver : public Source
{
public:
    virtual ~Convolver()=0;
    // consider whether it is better to use a pointer.
    virtual void AddNewImpulseResponse(std::vector<double> const & IR) = 0;
    virtual void AddNewSource(Source & source) = 0;
    virtual bool hasSameSource(Source const & source) const = 0;
};
    
} // namespace lst

#endif

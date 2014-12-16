
#ifndef LookupTable_h
#define LookupTable_h

///Lookup table abstract base class

//Knows nothing about speed, frequency, or sample rates.

#include <vector>
#include <cmath>

class LookupTable {
public:
    
    virtual ~LookupTable()=0;
    
    virtual size_t length() const=0;
    
    //interpolating look up
    virtual double amplitudeViaPhase(double phase) const=0;
    virtual double amplitudeViaSample(double sample) const=0;
    //non-interpolating look up
    virtual double amplitudeViaSample(size_t sample) const=0;
};

#endif

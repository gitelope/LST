
#ifndef LookupTable_h
#define LookupTable_h

///Lookup table abstract base class

//Knows nothing about speed, frequency, or sample rates.

#include <vector>
#include <cmath>

class LookupTable {
public:
    
    virtual ~LookupTable()=0;
    
    virtual std::size_t size() const=0;
    
    //interpolating look up
    virtual double amplitudeViaPhase(double phase) const=0;
    virtual double amplitudeViaPhaseReversePlayback(double phase) const=0;
    virtual double amplitudeViaSample(double sample) const=0;
    //non-interpolating look up
    virtual double amplitudeViaWholeNumberSample(std::size_t sample) const=0;
};

#endif

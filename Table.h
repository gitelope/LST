
#ifndef TABLE_H
#define TABLE_H

///Table abstract base class.

//Knows nothing about speed, frequency, or sample rates.

#include <vector>
#include <math.h>

class Table {
public:
    virtual ~Table()=0;
    virtual int length() const=0;
    virtual void Resize(int tableSize)=0;
    
    virtual void WriteAmplitude(int sample, double amplitude)=0;
    
    //interpolating look up
    virtual double amplitudeViaPhase(double phase) const=0;
    virtual double amplitudeViaSample(double sample) const=0;
    
    //non-interpolating look up
    virtual double amplitudeViaSample(int sample) const=0;
};

#endif

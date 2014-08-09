
//Table abstract base class

#ifndef TABLE_H
#define TABLE_H

#include <vector>
#include <math.h>

class Table {
public:
    virtual ~Table(){};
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

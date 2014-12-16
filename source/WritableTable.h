
#ifndef WritableTable_h
#define WritableTable_h

#include "LookupTable.h"
#include <cmath>
#include <vector>

class WritableTable : public LookupTable{
    
public:
    
    WritableTable(int size);
    WritableTable(std::vector<double> const & samples);
    
    void Reset();
    void Resize(int tableSize);
    void WriteSample(int sample, double amplitude);
    
    /*LookupTable*/
    //performs linear interpolation
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaSample(double sample) const;
    //no interpolation
    double amplitudeViaSample(int sample) const;
    size_t length() const;
    /*end LookupTable*/
    
private:
    
    bool InitializeWavetable();
    double linearInterpolation(double sample, std::vector<double> const & table) const;
    std::vector<double> mTable;
};

#endif

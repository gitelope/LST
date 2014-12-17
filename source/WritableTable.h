
#ifndef WritableTable_h
#define WritableTable_h

#include "LookupTable.h"
#include <cmath>
#include <vector>

class WritableTable : public LookupTable{
    
public:
    
    WritableTable(size_t size);
    WritableTable(std::vector<double> const & samples);
    
    void Reset();
    void Resize(size_t tableSize);
    void WriteSample(size_t sample, double amplitude);
    
    /*LookupTable*/
    //performs linear interpolation
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaSample(double sample) const;
    //no interpolation
    double amplitudeViaSample(size_t sample) const;
    std::size_t length() const;
    /*end LookupTable*/
    
private:
    
    bool InitializeWavetable();
    double linearInterpolation(double sample, std::vector<double> const & table) const;
    std::vector<double> mTable;
};

#endif

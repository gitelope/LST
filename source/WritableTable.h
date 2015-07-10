
#ifndef WritableTable_h
#define WritableTable_h

#include "LookupTable.h"
#include <vector>

using SharedWritableTable = std::shared_ptr<class WritableTable>;

class WritableTable : public LookupTable{
    
public:
    
    WritableTable();
    WritableTable(std::size_t size);
    WritableTable(std::vector<double> const & samples);
    
    void Reset();
    void Resize(std::size_t tableSize);
    void WriteSample(std::size_t sample, double amplitude);
    
    /*LookupTable*/
    //performs linear interpolation
    double amplitudeViaPhase(double phase) const override;
    //double amplitudeViaSample(double sample) const;
    //no interpolation
    double amplitudeViaSample(std::size_t sample) const override;
    std::size_t size() const override;
    /*end LookupTable*/
    
private:

    double linearInterpolation(double sample, std::vector<double> const & table) const;
    std::vector<double> table;
};

#endif


#ifndef WritableTable_h
#define WritableTable_h

#include "LookupTable.h"
#include <vector>

class WritableTable;

// wavetable generation
enum class WaveShape{SINE, INVERTED_SINE, COSINE, INVERTED_COSINE};
void GenerateSineTable(WritableTable & buffer);
void GenerateCosineTable(WritableTable & buffer);
void GenerateInvertedSineTable(WritableTable & buffer);
void GenerateInvertedCosineTable(WritableTable & buffer);
void GenerateWavetable(WaveShape shape, WritableTable & buffer);

class WritableTable : public LookupTable
{
    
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
    double amplitudeViaPhaseReversePlayback(double phase) const override;
    double amplitudeViaSample(double sample) const override;
    //no interpolation
    double amplitudeViaWholeNumberSample(std::size_t sample) const override;
    std::size_t size() const override;
    /*end LookupTable*/
    
private:

    double linearInterpolation(double sample, std::vector<double> const & table) const;
    std::vector<double> table;
};

#endif

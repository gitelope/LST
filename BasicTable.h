
#ifndef BasicTable_h
#define BasicTable_h

#include "LookupTable.h"

///Basic implementation of Table interface. Convenience functions to load sine and cosine waveforms.



class BasicTable : public LookupTable{
    
public:
    /*unique to BasicTable*/
    enum class Shapes{SINE, COSINE};
    BasicTable();
    BasicTable(int size);
    BasicTable(std::vector<double> const & samples);
    BasicTable(Shapes shape, int size);
    void WriteArrayToBufferVector(double const * const array, int length);
    void Resize(int tableSize);
    void WriteAmplitude(int sample, double amplitude);
    
    /*Table*/
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaSample(double sample) const;
    double amplitudeViaSample(int sample) const;
    int length() const;
    /*end of Table*/

private:
    //what does this do? do I really need it? When should I be using it that I'm not already?
    bool InitializeWavetable();
    double linearInterpolation(double a, double b, double distance) const;
    void GenerateCosineTable();
    void GenerateSineTable();
    
    std::vector<double> mTable;
};

#endif

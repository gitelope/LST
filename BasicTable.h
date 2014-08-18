
#ifndef BasicTable_h
#define BasicTable_h

#include "Table.h"

///Basic implementation of Table interface. Convenience functions to load sine and cosine waveforms.

class BasicTable : public Table{
    
public:
    /*unique to BasicTable*/
    BasicTable();
    BasicTable(int size);
    BasicTable(std::vector<double> const & samples);
    void WriteArrayToBufferVector(double const * const array, int length);
    void GenerateCosineTable();
    void GenerateSineTable();
    
    /*Table interface implementation*/
    void WriteAmplitude(int sample, double amplitude);
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaSample(double sample) const;
    double amplitudeViaSample(int sample) const;
    int length() const;
    void Resize(int tableSize);
    /*end of Table*/

private:
    std::vector<double> mTable;
    
    //what does this do? do I really need it? When should I be using it that I'm not already?
    bool InitializeWavetable();
    double linearInterpolation(double a, double b, double distance) const;
};

#endif

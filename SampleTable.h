
#ifndef SAMPLETABLE_H
#define SAMPLETABLE_H

#include <sndfile.h>
#include <iostream>
#include "Table.h"
#include "BasicTable.h"

using std::cout;
using std::endl;

///A Table that can load a file from disk.
///Has a frequency() based on sample length and sample rate.

class SampleTable : public Table{

public:
    /*unique to SampleTable*/
    SampleTable(const char *path);
	SampleTable(const std::string & path);
    SampleTable(std::vector<double> const & table, double sampleRate);
    double freq();
    
    /*Table interface implementation*/
    void WriteAmplitude(int sample, double amplitude);
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaSample(double sample) const;
    double amplitudeViaSample(int sample) const;
    int length() const;
    void Resize(int tableSize);
    /*end of Table*/

private:
    bool InitializeWavetable(const char * path);
    
    BasicTable mBuffer;
    //const char * mFilePath;
    double mFrequency;
};

#endif

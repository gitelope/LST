
#ifndef SAMPLETABLE_H
#define SAMPLETABLE_H

#include <vector>
#include <string>
#include "LookupTable.h"

/// A Table that can load a file from disk.
/// Can also inititalize with a vector and sample rate.
/// Has a frequency() based on number of samples and sample rate.

class SampleTable : public LookupTable{

public:
    
    /* unique to SampleTable */
    SampleTable(char const * const path);
	SampleTable(const std::string & path);
    SampleTable(std::vector<double> const & table, double sampleRate);
    double freq() const;

    /* ABC LookupTable */
    
    //performs interpolation
    double amplitudeViaPhase(double phase) const override;
    double amplitudeViaPhaseReversePlayback(double phase) const override;
    double amplitudeViaSample(double sample) const override;
    
    //no interpolation
    double amplitudeViaWholeNumberSample(std::size_t sample) const override;
    std::size_t size() const override;
    /* end LookupTable */

private:
    bool InitializeWavetable(char const * const path);
    void CopyArrayToTable(double const * const array, std::size_t length);
    double linearInterpolation(double sample, std::vector<double> const & table) const;
    
    std::vector<double> table;
    double mFrequency;
};

#endif

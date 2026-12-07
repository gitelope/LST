// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Chorus_hpp
#define LST_Chorus_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/ChorusTap.hpp>
#include <LST/math/Mixer.hpp>

#include <list>

namespace lst
{

class Chorus : public Source
{

public:

    Chorus (Source & input, double dryGain, int tableSize, InterpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      LookupTable & waveform);

    void ResetHistory();

    std::string serialized() const;

private:

    void ReserveMaximumDelayInSeconds(double seconds);

    Mixer mixer;
    std::list<ChorusTap> chorusTaps; // List will not shift elements, invalidating pointers or references to them as vector will.
    RingBuffer ringBuffer;
    LookupTable sineTable;
    std::vector<Source *> children_ {&mixer};
};

} // namespace lst

#endif

// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_LookupOscillator_hpp
#define LST_LookupOscillator_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>

namespace lst
{

class LookupOscillator : public Source
{
public:

    LookupOscillator (double gain, double frequency,
           LookupTable & table);

    double gain() const;
    double frequency() const;
    int tableSize() {return table.size();}

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void incrementPhaseASample();

    double gain_;
    double frequency_;
    double sampleRate {0};
    double phase {0};
    LookupTable & table;
    Buffer buffer;
    std::vector<Source *> children_ {};
};

} // namespace lst

#endif

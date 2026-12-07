// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ButterworthBandpass_hpp
#define LST_ButterworthBandpass_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth bandpass using the bilinear transform
///
/// If the band reaches Nyquist, its top is clamped to 0.99 of Nyquist when the filter
/// is built, and its bottom is lowered if needed to stay below the top. The requested
/// cutoffs are kept, and take effect at any sufficiently high sample rate.
class ButterworthBandpass : public FilterCascade
{
public:

    ButterworthBandpass (Source & input);

    // Throws std::invalid_argument if any of these are true:
    //     prototypeOrder < 1
    //     either cutoff <= 0
    //     lowCutoff >= highCutoff
    ButterworthBandpass (Source & input,
                         int prototypeOrder, // order = 2 * prototypeOrder
                         double lowCutoff,
                         double highCutoff);

    // Not for use during playback.
    //
    // Throws std::invalid_argument if any of these are true:
    //     prototypeOrder < 1
    //     either cutoff <= 0
    //     lowCutoff >= highCutoff
    void SetOrderAndCutoffs (int prototypeOrder, // order = 2 * prototypeOrder
                             double lowCutoff,
                             double highCutoff);

private:

    void BuildSections () override;

    int prototypeOrder {0}; // order = 2 * prototypeOrder
    double lowCutoff {0};
    double highCutoff {0};
};

} // end namespace lst

#endif

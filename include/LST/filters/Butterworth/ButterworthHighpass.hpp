// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ButterworthHighpass_hpp
#define LST_ButterworthHighpass_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth highpass using the bilinear transform
///
/// A cutoff at or above Nyquist is clamped to 0.99 of Nyquist when the filter is built.
/// The requested cutoff is kept, and takes effect at any sufficiently high sample rate.
class ButterworthHighpass : public FilterCascade
{
public:

    ButterworthHighpass (Source & input);

    // Throws std::invalid_argument if any of these are true:
    //     order < 1
    //     cutoffFrequency <= 0
    ButterworthHighpass (Source & input,
                         int order,
                         double cutoffFrequency);

    // Not for use during playback.
    //
    // Throws std::invalid_argument if any of these are true:
    //     order < 1
    //     cutoffFrequency <= 0
    void SetOrderAndCutoff (int order,
                            double cutoffFrequency);

private:

    void BuildSections () override;

    int order {0};
    double cutoff {0};
};

} // end namespace lst

#endif

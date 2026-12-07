// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_FilterCascade_hpp
#define LST_FilterCascade_hpp

#include <LST/Buffer.hpp>
#include <LST/Source.hpp>
#include <vector>

namespace lst
{

/// A base class for filter cascades.

/*
 Each subclass should:
 a) Pass (Source) input reference to the base classes constructor.
 b) Define BuildSections using AddBiquad and AddFirstOrderFilter.
 */

class FilterCascade : public Source
{
public:

    FilterCascade (Source & input);
    std::vector<Buffer> coefficients() const;

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

protected:

    // These are protected b/c they are intended to be called by a subclass'
    // implementation of BuildSections, which will be called by PrepareToPlay
    // which is where the sample rate is injected.
    // Whenever PrepareToPlay is called with a new sample rate, 
    // BuildSections will be called so that the cascade can be rebuilt
    // using the new sample rate.
    void AddBiquad (double b0, double b1, double b2, double a1, double a2);
    void AddFirstOrderFilter (double b0, double b1, double a1);

    double sampleRate {0};

    void Clear (); // delete sections

private:

    virtual void BuildSections () = 0;
    void Reset (); // zero-out filter memory

    Source & input;
    std::vector<Source *> children_ {&input};
    Buffer output;

    // not meant to function on its own as a Source (with its own output buffer, etc.)
    class Biquad
    {
    public:
        Biquad (double b0, double b1, double b2, double a1, double a2);
        void Reset();
        double out (double in);
        Buffer coefficients() const; // returns a0 (which is equal to 1)
    private:
        double b0, b1, b2;
        double neg_a1, neg_a2;
        double d1, d2;
    };

    // not meant to function on its own as a Source (with its own output buffer, etc.)
    class FirstOrderFilter
    {
    public:
        FirstOrderFilter (double b0, double b1, double a1);
        void Reset();
        double out (double in);
        Buffer coefficients() const; // returns a0 (which is equal to 1)
    private:
        double b0, b1;
        double neg_a1;
        double d;
    };

    std::vector<FirstOrderFilter> firstOrderFilters;
    std::vector<Biquad> biquads;
};

} // namespace lst

#endif

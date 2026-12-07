// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Constant_hpp
#define LST_Constant_hpp

#include <LST/Source.hpp>

namespace lst
{

class Constant : public Source
{
public:

    explicit Constant (double value);
    double value() const;

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    double mValue;
    Buffer buffer;

    std::vector<Source *> children_ {};
};

} // namespace lst

#endif

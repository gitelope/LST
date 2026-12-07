// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Cosine_hpp
#define LST_Cosine_hpp

#include <LST/Source.hpp>

namespace lst
{

class Cosine : public Source
{
public:

    Cosine (Source & input);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;
    std::vector<Source *> children_ {&input};
    Buffer output;
};

} // namespace lst

#endif

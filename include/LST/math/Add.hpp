// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Add_hpp
#define LST_Add_hpp

#include <LST/Source.hpp>

namespace lst
{

class Add :  public Source
{

public:

    Add (Source & A, Source & B);

    // If setting up a feedback loop, you can pass in a DummySource for B
    // and then replace it with the feedback input later, when it is available,
    // using SetSecondInput():
    void SetSecondInput (Source & B);

    /* Source interface */
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    /* end Source */

private:

    Source & inputA;
    Source * inputB_ptr {nullptr};

    Buffer output;

    std::vector<Source *> children_ {&inputA, inputB_ptr};
};

} // namespace lst

#endif

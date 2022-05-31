
#ifndef LinearInterpolator_Tests_hpp
#define LinearInterpolator_Tests_hpp

#include "lst/LinearInterpolator.hpp"
#include "lst/GraphManager.hpp"

void TestLinearInterpolator(TestLog & log)
{
    const double startingValue = 0;
    const double targetValue1 = 0.5;
    const double targetValue2 = startingValue;
    const double scale = 2.;

    const std::vector<double> correctOutput1
    {0.0, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8, 0.9}; // next sample will be 1
    const std::vector<double> correctOutput2
    {1.0, 0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2, 0.1}; // next sample will be 0

    const size_t framesPerBuffer = correctOutput1.size();
    const double sampleRate = framesPerBuffer; // arbitrary choice

    // give exactly enough (no more no less) time to go from
    // start to target during a buffer
    const double maximumChangeInUnitsPerSecond
    = (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

    lst::LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);
    
    lst::GraphManager graphManager (interpolator);
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    bool result = true;
    {
        interpolator.SetTargetValue (targetValue1);
        const auto output = graphManager.out();
        if(!areEqual (output, correctOutput1, THRESHOLD))
            result = false;
    }
    {
        interpolator.SetTargetValue (targetValue2);
        const auto output = graphManager.out();
        if(!areEqual (output, correctOutput2, THRESHOLD))
            result = false;
    }
    log.Record (result,"LinearInterpolator");
}

#endif

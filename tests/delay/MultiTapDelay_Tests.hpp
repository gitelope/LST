
#ifndef MultiTapDelay_Tests_hpp
#define MultiTapDelay_Tests_hpp

#include "MultiTapDelay.h"
#include "SampleTable.h"
#include "Constant.h"
#include "TabPlay.h"
#include "GraphManager.hpp"
#include <algorithm> // for std::max()

void TestMultiTapDelay()
{
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 48000;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;

        auto input = std::vector<double>
        {8,6,7,5,3,0,9};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        // output from GraphManager will be empty by design.
        // MTD designed to be used in conjunction with Tap classes.
        // calling out(), however on GM gets most of the work done for us.
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        // 0 delay again.
        // This time, using a Source to supply a (constant) buffer of delay times instead of supplying a scalar.
        Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();

        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        const double tapLengthInSamples = delayTime.value() * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
    
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // constant single-sample delay provided by a Source
        Constant delayTime(1./sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        const double tapLengthInSamples = delayTime.value() * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // fractional delay with linear interpolation
        const double delayTime = 0.5/sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // constant fractional delay (driven by a Source) with linear interpolation
        Constant delayTime(0.5/sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        
        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        const double tapLengthInSamples = delayTime.value() * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // constant fractional delay (driven by a Source) with linear interpolation
        Constant delayTime(0.75/sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {1.25,4.75,3.75,2.75,1.75};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        
        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        const double tapLengthInSamples = delayTime.value() * sampleRate;
        mtd.out(tapLengthInSamples, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // ramping delay (driven by a Source)
        auto delayRamp = std::vector<double>
        {
            4./sampleRate,
            3./sampleRate,
            2./sampleRate,
            1./sampleRate,
            0./sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));

        SampleTable delayTable(delayRamp,sampleRate);
        TabPlay delayTime(&delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,5,3,1};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        mtd.out(delayTime, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // ramping delay (driven by a Source and using linear interpolation)
        auto delayRamp = std::vector<double>
        {
            4.5/sampleRate,
            3.5/sampleRate,
            2.5/sampleRate,
            1.5/sampleRate,
            0.5/sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));
        
        SampleTable delayTable(delayRamp,sampleRate);
        TabPlay delayTime(&delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        GraphManager graphManager(&mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0);
        mtd.out(delayTime, output);
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif

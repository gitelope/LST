
#ifndef VariableDelayTap_Tests_hpp
#define VariableDelayTap_Tests_hpp

#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestVariableDelayTap()
{
    //arbitrary
    const double sampleRate = 48000;
    {
        // constant 0 delay
        Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        VariableDelayTap vdt(&mtd,&delayTime);

        GraphManager graphManager(&vdt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        // constant single-sample delay
        Constant delayTime(1./sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        VariableDelayTap vdt(&mtd,&delayTime);

        GraphManager graphManager(&vdt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // constant fractional delay (with linear interpolation)
        Constant delayTime(0.5/sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        VariableDelayTap vdt(&mtd,&delayTime);

        GraphManager graphManager(&vdt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // ramping delay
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
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,5,3,1};

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);

        VariableDelayTap vdt(&mtd,&delayTime);

        GraphManager graphManager(&vdt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // ramping fractional delay (with linear interpolation)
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
        const size_t framesPerBuffer = input.size();
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);

        VariableDelayTap vdt(&mtd,&delayTime);

        GraphManager graphManager(&vdt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif

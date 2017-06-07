
#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include "Delay.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestDelay()
{
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 1;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;
        auto input = std::vector<double>
        {1,0,0,0};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        Delay delay(delayTime,&tabPlay);
        
        GraphManager graphManager(&delay);
        graphManager.PrepareToPlay(sampleRate, input.size());
        auto const output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        //delay input impulse by a sample
        const double delayTime = 1./sampleRate;

        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {0,1,0,0};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        Delay delay(delayTime,&tabPlay);

        GraphManager graphManager(&delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());
        auto const output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 0.5/sampleRate;

        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {0.5,0.5,0,0};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        Delay delay(delayTime,&tabPlay);
        
        GraphManager graphManager(&delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());
        auto const output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif

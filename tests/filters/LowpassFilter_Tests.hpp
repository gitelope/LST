
#ifndef LowpassFilter_Tests_hpp
#define LowpassFilter_Tests_hpp

#include "LowpassFilter.h"
#include "GraphManager.hpp"
#include "SampleTable.h"
#include "TabPlay.h"

void TestLowpassFilter()
{
    // simple IIR lowpass filter with input gain
    // y[i] = (α * gain) * x[i] + (1-α) * y[i-1])

    {
        // generate tests for Lowpass Filter
        const bool display = false;
        
        auto in = std::vector<double>
        {1,2,3,2,1, 0,0,0,0,0};
        
        const double f = 1/(2.*M_PI);
        const double sr = 1;
        const double gain = 1024;
        
        const double RC = 1/(2.*M_PI*f);
        const double alpha = (1/sr)/(1/sr + RC);
        if(display) std::cout << "\nalpha: " << alpha << std::endl;
        auto out = std::vector<double>(in.size());
        
        out[0] = alpha * gain * in[0];
        if(display) std::cout << "out: " << out[0] << " ";
        for(size_t i=1; i < in.size(); ++i)
        {
            out[i] = (alpha * gain) * in[i] + (1-alpha) * out[i-1];
            if(display) std::cout << out[i] << " ";
        }
        if(display) std::cout << '\n' << std::endl;
    }
    
    {
        const double gain = 1024;
        const double frequency = 1./(2.*M_PI);
        const double sampleRate = 1; //samples per second
        
        auto input = std::vector<double>{1,2,3,2,1};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput1 = std::vector<double>{512,1280,2176,2112,1568};
        const auto correctOutput2 = std::vector<double>{784,392,196,98,49};
        
        SampleTable table(input,sampleRate);
        TabPlay inputTable(&table,false);
        
        LowpassFilter filter(frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out1 = graphManager.out();
        assert(areEqual(out1, correctOutput1, THRESHOLD));
        const auto out2 = graphManager.out();
        assert(areEqual(out2, correctOutput2, THRESHOLD));
    }
    {
        // make sure is alpha computed correctly
        const double gain = 1;
        const double frequency = 1./(2.*M_PI);
        const double RC = 1./(2.*M_PI*frequency); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = samplePeriod/(samplePeriod+RC);

        // y[0] = α
        const auto input = std::vector<double>{1};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>{alpha};
    
        SampleTable table(input,sampleRate);
        TabPlay inputTable(&table,false);
        
        LowpassFilter filter(frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out = graphManager.out();
        assert(areEqual(out, correctOutput, THRESHOLD));
    }
}

/*
{
    // generate tests for LowpassFilter
    auto in = std::vector<double>
    {1,2,3,2,1, 0,0,0,0,0};
    
    const double f = 1/(2.*M_PI);
    const double sr = 1;
    const double gain = 1024;
    
    const double RC = 1/(2.*M_PI*f);
    const double alpha = (1/sr)/(1/sr + RC);
    std::cout << "alpha: " << alpha << std::endl;
    auto out = std::vector<double>(in.size());
    
    out[0] = alpha * gain * in[0];
    std::cout << out[0] << " ";
    for(size_t i=1; i < in.size(); ++i)
    {
        out[i] = (alpha * gain) * in[i] + (1-alpha) * out[i-1];
        std::cout << out[i] << " ";
    }
    std::cout << std::endl;
}
*/

#endif

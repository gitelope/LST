
#ifndef VariableLowpassFilter_Tests_hpp
#define VariableLowpassFilter_Tests_hpp

#include "VariableLowpassFilter.h"
#include "GraphManager.hpp"
#include "SampleTable.h"
#include "TabPlay.h"

void TestVariableLowpassFilter()
{
    {
        // static cutoff frequency
        const double gain = 1024;
        Constant frequency( 1./(2.*M_PI) );
        const double sampleRate = 1; //samples per second
        
        const auto input = std::vector<double>{1,2,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        const auto correctOutput1 = std::vector<double>{512,1280,2176,2112,1568};
        const auto correctOutput2 = std::vector<double>{784,392,196,98,49};
        
        SampleTable table(input,sampleRate);
        TabPlay inputTable(&table,false);
        
        VariableLowpassFilter filter(&frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        // test handling of history by requesting more than one buffer
        const auto out1 = graphManager.out();
        assert(areEqual(out1, correctOutput1, THRESHOLD));
        const auto out2 = graphManager.out();
        assert(areEqual(out2, correctOutput2, THRESHOLD));
    }
    {
        // variable cutoff frequency
        const double gain = 100000;
        const auto frequencies = std::vector<double>
        {
            1./(2.*M_PI),
            1./(8.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(8.*M_PI)
        };
        const double sampleRate = 1; //samples per second
        SampleTable frequencyTable(frequencies,sampleRate);
        TabPlay frequency(&frequencyTable,false);

        const auto input = std::vector<double>{1,2,3,4,5};
        const size_t framesPerBuffer = input.size();
        
        const auto correctOutput1 = std::vector<double>{50000,80000,190000,274000,387000};
        const auto correctOutput2 = std::vector<double>{272200,236100,261660,330830,364664};
        
        SampleTable table(input,sampleRate);
        TabPlay inputTable(&table,true); // looping enabled
        
        VariableLowpassFilter filter(&frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        // test handling of history by requesting more than one buffer
        const auto out1 = graphManager.out();
        assert(areEqual(out1, correctOutput1, THRESHOLD));
        const auto out2 = graphManager.out();
        assert(areEqual(out2, correctOutput2, THRESHOLD));
    }
    {
        // make sure is alpha computed correctly
        // y[0] = (α * gain) * x[0]
        const double gain = 1;
        Constant frequency(1./(2.*M_PI));
        const double RC = 1./(2.*M_PI*frequency.value()); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = samplePeriod/(samplePeriod+RC);
        
        // y[0] = α
        const auto input = std::vector<double>{1};
        const auto correctOutput = std::vector<double>{alpha};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay inputTable(&table,false);
        
        VariableLowpassFilter filter(&frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out = graphManager.out();
        assert(areEqual(out, correctOutput, THRESHOLD));
    }
    /*
    {
        // generate tests for VariableLowpassFilter
        auto in = std::vector<double>
        {1,2,3,4,5, 1,2,3,4,5};
        
        const double sampleRate = 1;
        const double gain = 100000;
        
        const auto frequencies = std::vector<double>
        {
            1./(2.*M_PI),
            1./(8.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(8.*M_PI)
        };
        
        auto alpha = std::vector<double>();
        for(auto f : frequencies)
        {
            alpha.push_back(1./(sampleRate/(2*M_PI*f)+1));
            std::cout << alpha.back()<< " ";
        }
        std::cout << std::endl;
        
        auto out = std::vector<double>(in.size());
        
        out[0] = alpha[0] * gain * in[0];
        std::cout << out[0] << " ";
        for(size_t i=1; i < in.size(); ++i)
        {
            out[i] = (alpha[i] * gain) * in[i] + (1-alpha[i]) * out[i-1];
            std::cout << out[i] << " ";
        }
        std::cout << std::endl;
    }
    */
}

#endif

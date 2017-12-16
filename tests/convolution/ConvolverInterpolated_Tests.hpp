
#ifndef ConvolverInterpolated_Tests_hpp
#define ConvolverInterpolated_Tests_hpp

#include "ConvolverInterpolated.hpp"
#include "LookupTable.hpp"
#include "TabPlay.hpp"
#include "GraphManager.hpp"

void TestConvolverInterpolated(TestLog & log)
{
    {
        // test with ramping one-sample IR
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse1 {0};
        const std::vector<double> impulseResponse2 {4};
        const std::vector<double> input {1,1,1,1, 1,1,1,1, 1,1,1,1};

        const std::vector<double> correctOutput {0,1,2,3,  4,3,2,1,  0,0,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        // first IR to 2nd IR
        auto output = graphManager.out();
        {
            // back to the first IR (0)
            convolver.AddNewImpulseResponse(impulseResponse1);
            const auto newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }
        {
            // stay on first IR
            convolver.AddNewImpulseResponse(impulseResponse1);
            const auto newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }

        log.Record(areEqual(output, correctOutput, THRESHOLD), "ConvolverInterpolated - both IRs have one sample");
    }
    {
        // test with ramping IR two samples wide
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse1{0,0};
        const std::vector<double> impulseResponse2{4,4};
        
        auto input = std::vector<double>{1,1,1,1,1,1,1,1};

        const std::vector<double> correctOutput
        {0,1,3,5,  3,0,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        // back to the first IR (silence) for both IRs
        convolver.AddNewImpulseResponse(impulseResponse1);
        convolver.AddNewImpulseResponse(impulseResponse1);
        const auto output2 = graphManager.out();
        output.insert(std::end(output),std::begin(output2),std::end(output2));

        log.Record(areEqual(output, correctOutput, THRESHOLD), "ConvolverInterpolated - 2-sample IRs");
    }
    {
        // IR 1: 2 samples, IR 2: 3 samples
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse1{4,8};
        const std::vector<double> impulseResponse2{8,16,32};
        
        auto input = std::vector<double>
        {1,2,3,4,0,0,0,0};

        const auto correctOutput = std::vector<double>
        {4,18,38,80,  104,96,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        // usage of shorter impulse should not result in
        // deletion of history from internal buffer "extra"
        convolver.AddNewImpulseResponse(impulseResponse1);
        convolver.AddNewImpulseResponse(impulseResponse1);
        const auto output2 = graphManager.out();
        output.insert(std::end(output),std::begin(output2),std::end(output2));

        log.Record(areEqual(output, correctOutput, THRESHOLD), "ConvolverInterpolated - 2-sample IR to 3-sample IR");
    }
    {
        // IR 1: 3 samples, IR 2: 2 samples
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse1{8,16,32};
        const std::vector<double> impulseResponse2{4,8};

        const std::vector<double> input{1,1,1,1, 1,1,1,1, 0,0,0,0};
        const std::vector<double> correctOutput
        {8,23,52,41,  34,31,52,41,  26,8,0,0};
        unsigned int buffers = 3;

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        while(--buffers)
        {
            const auto newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }

        log.Record(areEqual( output, correctOutput, THRESHOLD ), "ConvolverInterpolated - 3-sample IR to 2-sample IR");
    }
    {
        // IR double input length
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 3;
        
        const std::vector<double> impulseResponse1 {0,3,6,9,12,15};
        const std::vector<double> impulseResponse2 = {0};
        
        const std::vector<double> input {1,2,4,0,0,0,0,0,0};

        const std::vector<double> correctOutput
        {0,3,10,  21,32,43,  36,20,0};
        unsigned int buffers = 3;

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();

        while(--buffers)
        {
            const auto newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }

        log.Record(areEqual( output, correctOutput, THRESHOLD ), "ConvolverInterpolated - IR length is double input length");
    }
}

#endif

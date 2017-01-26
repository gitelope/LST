
#include "ConvolverInterpolated.hpp"
#include <cassert>
#include <iostream>

void ConvolverInterpolated::ResetVisitedStatus(){}

ConvolverInterpolated::ConvolverInterpolated(std::vector<double> const & impulseResponse, std::vector<double> const & impulseResponse2, SharedSource & inputSignal)
:
impulseResponse(impulseResponse),
impulseResponse2(impulseResponse2),
inputSignal(inputSignal),
currentTimeInSamples(-1),
prepared(false),
sampleRate(0)
{
    assert(inputSignal != nullptr);
    assert(impulseResponse.size() > 0);
    assert(impulseResponse2.size() > 0);
    // the number of values computed for
    // each input buffer is equal to the
    // length of the IR minus one.
    
    const size_t size = std::max(impulseResponse.size(), impulseResponse2.size());

    interpolated = std::vector<double>(size);

    // could have a size of 0 if IR has length 1
    extra.resize(size - 1);
}
bool ConvolverInterpolated::hasSameSource(SharedSource const & source) const
{
    return source == inputSignal;
}
void ConvolverInterpolated::ComputeInterpolatedImpulse(double ratio)
{
    if(impulseResponse.size() > impulseResponse2.size())
    {
        for(std::size_t i = 0; i < impulseResponse2.size(); ++i)
        {
            const double difference = impulseResponse2[i] - impulseResponse[i];
            interpolated[i] = impulseResponse[i] + difference * ratio;
        }
        for(std::size_t i = impulseResponse2.size(); i < interpolated.size(); ++i)
        {
            interpolated[i] =  impulseResponse[i] * (1.-ratio);
        }
    }
    else if(impulseResponse.size() == impulseResponse2.size())
    {
        for(std::size_t i = 0; i < interpolated.size(); ++i)
        {
            const double difference = impulseResponse2[i] - impulseResponse[i];
            interpolated[i] = impulseResponse[i] + difference * ratio;
        }
    }
    else{ // IR2 larger than IR1
        for(std::size_t i = 0; i < impulseResponse.size(); ++i)
        {
            const double difference = impulseResponse2[i] - impulseResponse[i];
            interpolated[i] = impulseResponse[i] + difference * ratio;
        }
        for(std::size_t i = impulseResponse.size(); i < interpolated.size(); ++i)
        {
            interpolated[i] =  impulseResponse2[i] * ratio;
        }
    }
}
// ** maybe better to avoid this copying **
void ConvolverInterpolated::AddNewImpulseResponse(std::vector<double> const & newImpulseResponse)
{
    assert(newImpulseResponse.size() > 0);
    // ending IR becomes beginning IR
    impulseResponse = impulseResponse2;
    // new IR becomes ending IR
    impulseResponse2 = newImpulseResponse;
    
    // maybe this resizing is wasteful.
    // i wonder if unneccessary allocation is occurring.
    const size_t size = std::max(impulseResponse.size(), impulseResponse2.size());
    interpolated.resize(size);
    // only grow. (would need more sophisticated strategy
    // for shrinking without losing information or spending
    // too much time.)
    //if(size - 1 > extra.size()) extra.resize(size - 1);
    //extra.resize(size - 1);
}
void ConvolverInterpolated::MoveExtraIntoOutput()
{
    if(output.size() >= extra.size())
    {
        for(std::size_t i = 0; i < extra.size(); ++i)
        {
            // copy all of extra to output
            output[i] = extra[i];
            // zero out extra in the process
            extra[i] = 0;
        }
        // zero out the rest (if any) of the output buffer
        for(std::size_t i = extra.size(); i < output.size(); ++i)
        {
            output[i] = 0;
        }
    }
    else if(output.size() < extra.size())
    {
        // copy over as many elements from extra as there
        // are in output
        for(std::size_t i = 0; i < output.size(); ++i)
        {
            output[i] = extra[i];
        }
        // copy over remaining elements from the end of
        // extra to the beginning of extra
        for(std::size_t i = output.size(); i < extra.size(); ++i)
        {
            extra[i-output.size()] = extra[i];
        }
        // zero out part of extra that was not written to
        for(std::size_t i = extra.size() - output.size(); i < extra.size(); ++i)
        {
            extra[i] = 0;
        }
    }
}
std::vector<double> ConvolverInterpolated::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        assert(impulseResponse.size() > 0);
        assert(impulseResponse2.size() > 0);
        assert(inputSignal != nullptr);

        currentTimeInSamples = time;
        prepared = false;
        
        // get buffer from input signal
        auto const & input = inputSignal->out(time);

        // move all or part of "extra" from last buffer over into "output"
        MoveExtraIntoOutput();

        if(extra.size() < interpolated.size() - 1)
        {
            extra.resize(interpolated.size() - 1);
        }
        
        // for each sample of input
        for(std::size_t t = 0; t < input.size(); ++t)
        {
            assert(input.size() == output.size());

            // compute interpolated IR
            const double ratio = static_cast<double>(t)/input.size();
            ComputeInterpolatedImpulse(ratio);

            // for each sample of IR
            for(std::size_t u = 0; u < interpolated.size(); ++u)
            {

                // multiply each sample from input buffer by that and
                // += to output or extra as appropriate.
                
                const std::size_t v = t + u;
                const double value = input[t] * interpolated[u];
                if(v < output.size())
                {
                    output[v] += value;
                }
                else
                {
                    extra[v-output.size()] += value;
                }
            }
        }
        assert(output.size() == input.size());
    }
    return output;
}
void ConvolverInterpolated::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        for(auto & eachSample : extra) eachSample = 0;
        output.resize(framesPerBuffer);
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void ConvolverInterpolated::AddNewSource(SharedSource const & newSource)
{
    inputSignal = newSource;
}
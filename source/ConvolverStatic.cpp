
#include "ConvolverStatic.hpp"
#include <cassert>

ConvolverStatic::ConvolverStatic(std::vector<double> const & impulseResponse,
                     SharedSource & signal)
:
impulseResponse(impulseResponse),
inputSignal(signal)
{
    assert(impulseResponse.size() > 0);
    // the number of values computed for
    // each input buffer is equal to the
    // length of the IR minus one.
    
    // could have a size of 0 if IR has length 1
    extra.resize(impulseResponse.size() - 1);
    assert(inputSignal != nullptr);
}

std::vector<double> const & ConvolverStatic::out(){
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        assert(impulseResponse.size() > 0);
        assert(inputSignal != nullptr);

        // get buffer from input signal
        auto const & input = inputSignal->out();
        
        // shift extra region from last buffer over into output

        if(output.size() >= extra.size()){
            for(std::size_t i = 0; i < extra.size(); ++i){
                // copy all of extra to output
                output[i] = extra[i];
                // zero out extra in the process
                extra[i] = 0;
            }
            // zero out the rest (if any) of the output buffer
            for(std::size_t i = extra.size(); i < output.size(); ++i){
                output[i] = 0;
            }
        }
        else if(output.size() < extra.size()){
            // copy over as many elements from extra as there
            // are in output
            for(std::size_t i = 0; i < output.size(); ++i){
                output[i] = extra[i];
            }
            // copy over remaining elements from the end of
            // extra to the beginning of extra
            for(std::size_t i = output.size(); i < extra.size(); ++i){
                extra[i-output.size()] = extra[i];
            }
            // zero out part of extra that was not written to
            for(std::size_t i = extra.size() - output.size(); i < extra.size(); ++i){
                extra[i] = 0;
            }
        }

        // for each sample of input
        for(std::size_t t = 0; t < input.size(); ++t){
            assert(input.size() == output.size());

            // for each sample of IR
            for(std::size_t u = 0; u < impulseResponse.size(); ++u){

                // multiply each sample from input buffer by that and
                // += to output or extra as appropriate.

                const std::size_t v = t + u;
                const double value = input[t] * impulseResponse[u];
                if(v < output.size()){
                    output[v] += value;
                }
                else {
                    extra[v-output.size()] += value;
                }
            }
        }
        
//        // for each sample of IR
//        for(std::size_t t = 0; t < impulseResponse.size(); ++t){
//            // multiply each sample from input buffer by that and
//            // += to output or extra as appropriate.
//            auto const & input = inputSignal->out();
//            for(std::size_t u = 0; u < input.size(); ++u){
//                const std::size_t v = t + u;
//                if(v < output.size()){
//                    output[v] +=
//                }
//                impulseResponse[t] * input[u];
//            }
//        }
    }
    assert(output.size() > 0);
    return output;
}
void ConvolverStatic::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        inputSignal->ResetVisitedStatus();
    }
}
void ConvolverStatic::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        for(auto & eachSample :  extra) eachSample = 0;
        output.resize(framesPerBuffer);
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
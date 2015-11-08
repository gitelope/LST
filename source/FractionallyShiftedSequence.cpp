
#include "FractionallyShiftedSequence.h"

FractionallyShiftedSequence::FractionallyShiftedSequence(std::vector<double> const & sequence, double delay)
:sequence(sequence),
delayInSamples(delay)
{}

double FractionallyShiftedSequence::delay() const{
    return delayInSamples;
}
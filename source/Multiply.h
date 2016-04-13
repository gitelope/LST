#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.h"
#include <vector>
#include <memory>

using SharedMultiply = std::shared_ptr<class Multiply>;

class Multiply : public Source{
public:

	Multiply(SharedSource & A,
               SharedSource & B);

    //Source interface
	std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source

private:

    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
    double sampleRate;

	void ComputeProduct(std::vector<double> const & A, std::vector<double> const & B);
};

#endif

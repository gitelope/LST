#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.h"
#include <vector>
#include <memory>

using SharedMultiplier = std::shared_ptr<class Multiplier>;

class Multiplier : public Source{
public:

	Multiplier(SharedSource & A,
               SharedSource & B);

    //Source interface
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source

private:

    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
    double sampleRate;

	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif

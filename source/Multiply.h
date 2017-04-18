#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.hpp"
#include <vector>
#include <memory>

using SharedMultiply = std::shared_ptr<class Multiply>;

class Multiply : public Source{
public:

	Multiply(SharedSource & A,
               SharedSource & B);

    //Source interface
	void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source

private:

    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    double sampleRate;

	void ComputeProduct(std::vector<double> const & A, std::vector<double> const & B);
};

#endif

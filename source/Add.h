#ifndef ADD_H
#define ADD_H

#include <vector>
#include <memory>
#include "Source.hpp"

using SharedAdd = std::shared_ptr<class Add>;

class Add :  public Source
{
public:
	
    Add();
    Add(SharedSource & A, SharedSource & B);
    void SetInputs(SharedSource & A, SharedSource & B);

    /* Source ABC */
	void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<SharedSource> children() override;
    /* end Source */

private:
	
    void ComputeSum(std::vector<double> const & A,
             std::vector<double> const & B);

    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
};

#endif

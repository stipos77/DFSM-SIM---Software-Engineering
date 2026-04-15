/*! \file */

#include "Clock.h"

using namespace sgnl;
using namespace std;


Clock::Clock(
	sgnl::Nanoseconds a_period,
	sgnl::Nanoseconds a_phase) :
		Source(),
		t_(0),
		period_(a_period),
		phase_(a_phase)
{

}

void Clock::simulationStep()
{
	if(phase_ >= 0)
	{
		if((t_+phase_)%period_ >= (period_/2) )
		{
			output_ = HIGH_LEVEL_VOLT;
		}
		else
		{
			output_ = LOW_LEVEL_VOLT;
		}
	}
	else
	{
		if((t_-phase_)%period_ >= (period_/2) )
		{
			output_ = HIGH_LEVEL_VOLT;
		}
		else
		{
			output_ = LOW_LEVEL_VOLT;
		}
	}
	output_ = applyNoise(output_);
	t_++;
	return;
}


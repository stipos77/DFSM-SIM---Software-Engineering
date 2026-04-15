/*! \file */

#include "Constant.h"

using namespace sgnl;
using namespace std;


Constant::Constant(
	sgnl::Volt a_voltage) :
		Source(),
		voltage_(a_voltage)
{

}

void Constant::simulationStep()
{
	output_ = applyNoise(voltage_);
	return;
}

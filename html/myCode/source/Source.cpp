/*! \file */

#include "Source.h"

using namespace sgnl;


Source::Source() :
	output_(LOW_LEVEL_VOLT)
{

}

Source::~Source()
{

}

sgnl::Volt Source::output() const
{
	return output_;
}

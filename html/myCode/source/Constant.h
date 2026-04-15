/*! \file */

#ifndef CONSTANT_H_
#define CONSTANT_H_

#include "Source.h"
#include "../signal/Signal.h"


//! Eine Konstantsignalquelle
class Constant : public Source
{
public:
	//! konstruktor
    /*!
     * Initialisiert die Konstantsignalquelle
	 * \param a_voltage Konstantspannung
	 */
	Constant(sgnl::Volt a_voltage);

	void simulationStep();

private:
	sgnl::Volt voltage_;  /*!< Konstantspannung */
};

#endif /* CONSTANT_H_ */

/*! \file */

#ifndef CLOCK_H_
#define CLOCK_H_

#include "Source.h"
#include "../signal/Signal.h"


//! Eine Rechtecksignalquelle 
/*! 
 * Es lassen sich Periode und Phase des erzeugten Rechtecks festlegen
 */
class Clock : public Source
{
public:
	//! Konstruktor
    /*!
     * Initialisiert die Rechtecksignalquelle mit den übergebenen Parametern
	 * \param a_period Periode
	 * \param a_phase Zeitlicher Versatz (Phase)
	 */
	Clock(sgnl::Nanoseconds a_period, sgnl::Nanoseconds a_phase);

	void simulationStep();

private:
	sgnl::Nanoseconds t_; /*!< Simulationszeit */
	sgnl::Nanoseconds period_; /*!< Periode */
	sgnl::Nanoseconds phase_; /*!< Zeitlicher Versatz (Phase) */
};

#endif /* CLOCK_H_ */

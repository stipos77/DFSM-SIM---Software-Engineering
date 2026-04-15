/*! \file */

#ifndef SOURCE_SOURCE_H_
#define SOURCE_SOURCE_H_

#include <string>
#include "../signal/Signal.h"


//! Eine Signalquelle
/*! 
 * Konkrete Signalquellentypen erben von dieser Basisklasse
 */
class Source
{
public:
	//! Konstruktor
	Source();

	//! \brief Destruktor
	virtual ~Source();

	//! Führt einen Simulationsschritt durch (einen Schritt von der einen Nanosekunde auf die nächste).
	virtual void simulationStep() = 0;

	//! Gibt die Ausgangsspannung im aktuellen Simulationsschritt zurück
    /*!
	 * \return Ausgangsspannung im aktuellen Simulationsschritt
	 */
	sgnl::Volt output() const;

protected:
	sgnl::Volt output_;  /*!< Ausgangsspannung im aktuellen Simulationsschritt */

};

#endif /* SOURCE_H_ */

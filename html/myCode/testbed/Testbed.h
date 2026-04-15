/*
 * Testbed.h
 *
 *  Created on: Oct 13, 2024
 *      Author: Steven Atmodjo
 */

#ifndef TESTBED_TESTBED_H_
#define TESTBED_TESTBED_H_

#include "../network/Network.h"
#include "../source/Clock.h"
#include "../source/Constant.h"
#include "../source/Source.h"
#include "../plot/BMPPlot.h"
//#include "../signal/Signal.h"
#include <map>
#include <vector>
#include <iostream>

using namespace sgnl;

/*!
 * \brief Pruefstandklasse (entsprechend A014), wobei ein Network angeschlossen
 * wird, Signalquellen zur Verfuegung gestellt werden kann, und ein Simulation
 * durchgefuehrt werden kann (Vorbereitung, Simulation und Plot als .bmp).
 *
 */
class Testbed
{
private:
	Network m_Network; /*!< uebergebene Network */
	std::map<std::string, Clock> m_clockSources; /*!< Rechteckquellen */
	std::map<std::string, Constant> m_constantSources; /*!< Konstantquellen */
	std::map<std::string, std::vector<sgnl::Volt>> m_Inputs;/*!< Eingaenge */
	std::map<std::string, std::vector<sgnl::Volt>> m_Outputs;/*!< Ausgaenge */

public:

	//! Konstruktor
	/*!
	 * Initialisiert diese Pruefstand-Klasse mit dem uebergebenen Network
	 * (erzeugt ein neues Testbed)
	 * \param a_Network zu uebergebene Network
	 */
	Testbed(const Network &a_Network);

	/*! \brief hinzufuegt eine Konstantquelle durch Angabe des ihren
	 * zuzuordnenden Network-Inputnamens und der gewuenschten Konstantspannung
	 *
	 * \param a_inputName Name vom Network-Input
	 * \param a_voltage Konstantspannung
	 * \return true, falls Quelle erfolgreich hinzugefuegt wurde.
	 */
	bool addConstantSource(const std::string &a_inputName,
			const Volt &a_voltage);

	/*! \brief hinzufuegt eine Rechteckquelle durch Angabe des ihren
	 * zuzuordnenden Network-Inputnamens, der Periode und der Phase(in
	 * Nanosekunden)
	 *
	 * \param a_inputName Name vom Network-Input
	 * \param a_period Periode
	 * \param a_phase Phase
	 * \return true, falls Quelle erfolgreich hinzugefuegt wurde.
	 */
	bool addClockSource(const std::string &a_inputName,
			const Nanoseconds &a_period, const Nanoseconds &a_phase);

	/*! \brief repraesentiert einen Testlauf unter Angabe der Simulationsdauer
	 * (in Nanosekunden). Ein erfolgreicher Testlauf endet mit dem Plotten der
	 * Simulationsergebnisse.
	 *
	 * \param a_duration Zeitdauer von der Simulation
	 */
	void runTest(const Nanoseconds &a_duration);
};

#endif /* TESTBED_TESTBED_H_ */

/*! \file */

#ifndef GATE_H_
#define GATE_H_


#include "GateLogic.h"
#include "PredefinedGateLogics.h"
#include "../signal/Signal.h"

#include <vector>
#include <string>


//! Modelliert ein digitales Logikgatter
/*!
 *  Die Gatelogik wird ueber ein Pointer-Member auf eines der vordefinierten
 *  Gatelogik-Objekte bereitgestellt
 */
class Gate
{
public:
	//! Parameterloser Konstruktor
	/*!
	 * Dieser Konstruktor wird allein benoetigt, um std::map::operator[]
	 * mit Gate als value-type verwendbar zu machen. Es wird ein nicht
	 * verwendbares Gate erzeugt!
	 */
	Gate();

	//! Konstruktor
	/*!
	 * Initialisiert das Gate mit den uebergebenen Parameterwerten. Die
	 * Groeßen der Vektoren fuer Eingangs-, Ausgangsspannungen und
	 * Logiklevel werden entsprechend der in der uebergebenen Gatelogik
	 * hinterlegten Anzahlen an Inputs und Outputs angepasst und die
	 * hinterlegten Werte mit 0V bzw. false initialisiert
	 * \param a_name Name
	 * \param a_pLogic Pointer auf ein vordefiniertes Gatelogik-Objekt
	 * \param a_propagationDelay Gatterlaufzeit
	 */
	Gate(
		const std::string &a_name,
		const GateLogic* a_pLogic,
		const sgnl::Nanoseconds a_propagationDelay);

	//! Setzt den Input mit dem angegeben Index auf den uebergebenen Spannungswert
	/*! 
     * \param a_idx Nummer (Index) des Inputs
	 * \param a_voltage Zu setzende Spannung an diesem Input
	 */
	void setInput(const int a_idx, const sgnl::Volt a_voltage);

	//! Fuehrt einen Simulationsschritt durch (einen Schritt von der einen Nanosekunde auf die nächste)
	/*!
	 * Ablauf:
	 * - Eingangs-Logiklevel aus Eingangsspannungen ermitteln
	 * - Neue Ausgangs-Logiklevel entsprechend der Gatelogik ermitteln
	 * - Ausgangsspannungen aus Ausgangs-Logikleveln ermitteln
	 * - Ausgangsspannungen mit Verzoegerung durch Gatterlaufzeit und
	 * mit Rauschen beaufschlagen
	 * - Neue Werte fuer nächsten Simulationsschritt merken
	 */
	void simulationStep();

	//! Gibt die Ausgangsspannungen im aktuellen Simulationsschritt zurueck
    /*!
	 * \return Ausgangsspannungen im aktuellen Simulationsschritt
	 */
	std::vector<sgnl::Volt> outputs() const;

	//! Gibt die Anzahl der Inputs zurueck
	/*! 
     * \return Anzahl der Inputs
	 */
	int nInputs() const;

	//! Gibt die Anzahl der Outputs zurueck
	/*! 
     * \return Anzahl der Outputs
	 */
	int nOutputs() const;

	//! Gibt den Namen der Gatelogik zurueck
	/*! 
     * \return Name der Gatelogik
	 */
	std::string logicName() const;

private:
	const GateLogic* pLogic_;  /*!< Pointer auf ein vordefiniertes
		Gatelogik-Objekt. Dieses bestimmt, welche Logikfunktion dieses Gate
		erfuellt */
	sgnl::Nanoseconds propagationDelay_;  /*!< Gatterlaufzeit */
	std::string name_;  /**< Name */

	std::vector<sgnl::Volt> prevInputs_;   /*!< Eingangsspannungen
		im vorherigen Simulationsschritt */
	std::vector<sgnl::Volt> inputs_;       /*!< Eingangsspannungen
		im aktuellen Simulationsschritt */
	std::vector<bool> prevInputs_logical_;     /*!< Eingangs-Logiklevel
			im vorherigen Simulationssschritt */
	std::vector<sgnl::Volt> prevOutputs_;  /*!< Ausgangsspannungen
		im vorherigen Simulationssschritt */
	std::vector<bool> prevOutputs_logical_;     /*!< Ausgangs-Logiklevel
		im vorherigen Simulationssschritt */
	std::vector<sgnl::Volt> outputs_;      /*!< Ausgansspannungen
		im aktuellen Simulationsschritt */

	//! Beaufschlagt die uebergebenen Ausgangsspannungen mit der Verzoegerung infolge der Gatterlaufzeit.
    /*! 
     * Dafuer werden die vorherigen Werte der Ausgangsspannungen herangezogen
	 * \param a_outputs Ausgangsspannungen
	 * \return Ausgangsspannungen, verzoegert infolge der Gatterlaufzeit
	 */
	std::vector<sgnl::Volt> applyPropagationDelay(
		std::vector<sgnl::Volt> a_outputs);
};


#endif /* GATE_H_ */

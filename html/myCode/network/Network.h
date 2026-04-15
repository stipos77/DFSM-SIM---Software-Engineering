/*
 * Network.h
 *
 *  Created on: Nov 4, 2024
 *      Author: Steven Atmodjo
 */

#ifndef NETWORK_NETWORK_H_
#define NETWORK_NETWORK_H_
#include "../gate/Gate.h"
#include "../gate/Pin.h"
#include "../signal/Signal.h"
#include "../gate/GateLogic.h"

#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <string>

/*!
 * \brief Modelliert ein Network von Logikgattern
 *
 * Es werden verschiedenen Gates erzeugt, die dann an Inputs bzw. Outputs verbunden werden um
 * ein Network von Logikgattern zu erstellen.
 */
class Network
{
	/*!
	 * \brief FileOutput wird als friend-Klasse vom Klasse Network deklariert.
	 */
	friend class FileOutput;
public:

	//! Konstruktor
	/*!
	 * Initialisiert das Network mit dem uebergebenen Name und Gatterlaufzeit
	 * \param a_name Name des Networks
	 * \param a_propagationDelay Gatterlaufzeit des Networks
	 */
	Network(const std::string& a_name,
			const sgnl::Nanoseconds& a_propagationDelay);

	/*!
	 * \brief Giebt der Name des Networks zurueck.
	 * \return Der Name des Networks.
	 */
	std::string name() const;

	/*!
	 * \brief Gibt zurueck ein Vektor der Namen der Outputs.
	 * \return ein Vektor von Strings
	 */
	std::vector<std::string> outputNames() const;

	/*!
	 * \brief Gibt zurueck ein Vektor der Namen der Inputs.
	 * \return ein Vektor von Strings
	 */
	std::vector<std::string> inputNames() const;

	/*!
	 * \brief Prueft, ob in Parameter uebergebene Pin schon Verbunden ist
	 * \param a_inPin zu pruefende Input-Pin
	 * \return true, wenn Pin schon verbunden ist, sonst false.
	 */
	bool inPinAlreadyConnected(const Pin a_inPin) const;

	/*!
	 * \brief Prueft, ob in Parameter uebergebene Name schon im Network verfuegbar ist.
	 * \param a_name zu pruefende Name
	 * \return true, falls Name noch nicht verwendet wurde.
	 */
	bool assert_NameValid(const std::string &a_name) const;

	/*!
	 * \brief Fuegt ein Input Pin zum namen-entsprechenden Netzwerk hinzu. Im Network
	 * muessen die Namen der Input, Gate und Output unterschiedbar sein. (Die muessen auch
	 * existieren, sonst wird False zurueckgegeben [NamenKonflikt] )
	 * \param a_name gewuenschte Name des Inputs
	 *
	 * \return wird zurueckgegeben, ob Input Pin erfolgreich hinzugefuegt wurde.
	 */
	bool addInput(const std::string &a_name);

	/*!
	 * \brief Fuegt ein Output Pin zum namenentsprechenden Netzwerk hinzu. Im  Network
	 * sollen die Namen der Input, Gate und Output unterscheidbar sein. (Die muessen auch
	 * existieren, sonst Fehler [NamenKonflikt])
	 * \param a_name gewuenschte Name des Outputs
	 *
	 * \return wird zurueckgegeben, ob Output Pin erfolgreich hinzugefuegt wurde.
	 */
	bool addOutput(const std::string &a_name);

	/*!
	 * \brief Fuegt ein vordefinierte , zu nutzende Logikgatter als Gate-Objekt zum
	 * namenentsprechenden Netzwerk hinzu. Im  Network sollen die Namen
	 * der Input, Gate und Output unterscheidbar sein. (Die muessen auch
	 * existieren, sonst Fehler)
	 * \param a_name Name des Inputs
	 * \param *a_logic Zeiger auf zu nutzende vordefinierte Gatterlogik
	 *
	 * \return wird zurueckgegeben, ob zu nutzende Logikgatter erfolgreich hinzugefuegt wurde
	 */
	bool addGate(const std::string &a_name, const GateLogic &a_logic);

	/*!
	 * \brief Verbindet ein Pin zu einem Gate-Input-Pin eines Networks
	 * Im  Network sollen die Namen der Input oder Gate oder Output unterscheidbar sein.
	 * (Die muessen auch existieren, sonst Fehler [Namenkonflikt])
	 *
	 * \param a_inputName 	Name des gewuenschten Input Pins
	 * \param a_inGateName Name des zu verbindenden Gates
	 * \param a_inPinIdx 	 Index des zu verbindenden Pins
	 *
	 * \return wird zurueckgegeben, ob Verbindung zwischen Eingang und Gate-Input-Pin erfolgreich hergestellt wurde
	 */
	bool connectInput(const std::string &a_inputName,
			const std::string &a_inGateName, const int a_inPinIdx);

	/*!
	 * \brief Verbindet ein Pin zu einem Gate-Input-Pin eines Networks
	 * Im  Network sollen die Namen der Input oder Gate oder Output unterscheidbar sein.
	 * (Die muessen auch existieren, sonst Fehler [Namenkonflikt] )
	 *
	 * \param a_outputName 	gewuenschte Name des Input Pins
	 * \param a_outPinIdx 	Index des zu verbindenden Pins
	 * \param a_outGateName Name des zu verbindenden Gates
	 *
	 * \return wird zurueckgegeben, ob Gate erfolgreich hinzugefuegt wurde
	 */
	bool connectOutput(const std::string &a_outputName,
			const std::string &a_outGateName, const int a_outPinIdx);

	/*!
	 * \brief Verbindet den Ausgang von einem Gate mit dem Eingang von einem
	 * anderem
	 * Die Verbindungen werden mit der Pin Klasse in dem Attribut
	 * gate2GateConnections_ gespeichert. Hierbei wird der Output Pin als key
	 * fuer die Eingangspins verwendet.
	 * \param a_outGateName Name von dem Gatter dessen Ausgang verbunden wird
	 * \param a_outPinIdx Ausgangs Pin der mit dem anderen Gatter verbunden wird
	 * \param a_inGateName Name von dem Gatter dessen Eingang angeschlossen wird
	 * \param a_inPinIdx Eingangs Pin der verbunden wird
	 * \return ob die Verbindung erfolgreich hergestellt wurde
	 */
	bool connectGates(const std::string &a_outGateName, const int a_outPinIdx,
			const std::string &a_inGateName, const int a_inPinIdx);

	/*!
	 * \brief Diese Methode ueberprueft ob das Netzwerk konsistent/simulationsfaehig ist.
	 *
	 * Bedingungen fuer Konsistenz:
	 *
	 * 	- Gate Inputs/Netzwerk Outputs duerfen nur mit einem Gate verbunden sein
	 * 	- Das Network hat mind. einen Input
	 * 	- Das Network hat mind. einen Output
	 * 	- Das Network hat mind. ein Gate
	 * 	- Alle Outputs sind verbunden
	 * 	- Alle Inputs sind verbunden
	 * 	- Gate Inputs sind genau einmal verbunden (Fan-Out)
	 * 	- Gate Outputs sind genau einmal verbunden (Fan-Out)
	 * 	- Outputs koennen nicht mit Output verbunden sein.
	 *
	 * \return wird zurueckgegeben, ob Network konsistent ist.
	 */
	bool consistent() const;

	/*!
	 * \brief Diese Methode fuehrt einen Simulationsschritt des Networks. Mit jedem Aufruf schreitet
	 * die Simulationszeit eine Nanosekunde voran. Damit die Methode die uebergebenen Spannungen den
	 * richtigen Eingaengen zuordnen kann, geschieht der Zugriff auf die Spannungen per Angabe des
	 * Network-Input-Namens. Es wird davon ausgegangen, dass alle Network-Inputs bedient werden (keine
	 * Spannungen)
	 *
	 * \param &a_inputs Name des Networkeingangs als key fuer Zugriff auf entsprechender Spannung.
	 */
	void simulationStep(const std::map<const std::string, const sgnl::Volt> &a_inputs);

	/*!
	 * \brief Diese Methode gibt die Spannungen (die an den Ausgaengen liegen) zurueck.
	 *
	 * \return Die Spannungen an den Ausgaengen. Name des Ausgangs wird als key
	 * fuer die einzelnen Spannungen verwendet.
	 */
	std::map<std::string, sgnl::Volt> outputs() const;

	/*!
	 * \brief Diese Methode gibt die Struktur des Networks auf der Konsole aus
	 *
	 *
	 * Beispielausgabe:
	 *
	 * 	----------Network: a_name ----------
	 * 	Propagation Delay: TIME ns
	 *
	 * 	Gates:
	 * 		- GATE_NAME1 : GATE_TYPE
	 * 		- GATE_NAME2 : GATE_TYPE
	 * 		- ...
	 * 	Inputs:
	 * 		- INPUT_NAME1
	 * 		- INPUT_NAME2
	 * 		- ...
	 * 	Outputs:
	 * 		- OUTPUT_NAME1
	 * 		- OUTPUT_NAME2
	 * 		- ...
	 *
	 * Wobei alle Eingaenge, Ausgaenge und Gates ausgegeben werden sollten.
	 *
	 */
	void prettyPrint() const;

private:

	std::map<std::string, Gate> gates_; /**< Die vorhandene Gates im Network*/
	std::map<std::string, std::vector<Pin>> inputConnections_; /**< Network-Eingänge*/
	std::map<std::string, Pin> outputConnections_; /**< Network-Ausgänge*/
	std::map<Pin, std::vector<Pin>> gate2GateConnections_; /**< Verbindungen zwischen Gates*/
	std::string name_; /**< Name des Networks */
	sgnl::Nanoseconds propagationDelay_; /**< Gatterlaufzeit des Networks*/

};

#endif /* NETWORK_NETWORK_H_ */

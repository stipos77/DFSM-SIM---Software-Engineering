/*! \file */

#include "gate/Gate.h"
#include "network/Network.h"
#include "Tests.h"
#include "testbed/Testbed.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace pgl;
using namespace sgnl;
using namespace std;

//! Hauptprogramm
/*!
 * \return 0
 */
int main()
{
	std::cout << "DFSM-SIM Testprogramm gestartet." << std::endl;

	std::cout << "Test ID: T 01" << endl;
	std::cout << "Testen, ob das Network konsistent ist: ";
	std::cout << (test::testNetwork1to2demuxConsistent() ? "OK" : "NOK")
			<< std::endl << std::endl;

	std::cout << "Test ID: T 02" << std::endl;
	std::cout << "Testen,ob das Struktur des Networks korrekt ausgegeben wird: "
			<< std::endl;
	std::cout << (test::testPrettyPrint() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 03" << std::endl;
	std::cout
			<< "Testen, ob die Signalverlaeufe von 1-2- Demux die Erwartung entspricht: "
			<< std::endl;
	std::cout << (test::testPlotDemux() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T04" << std::endl;
	std::cout << "Testen, ob der Name des Networks ausgegeben werden kann: ";
	std::cout << (test::testNetworkName() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 05" << std::endl;
	std::cout << "Testen, ob der Name des Inputs ausgegeben werden kann: ";
	std::cout << (test::testInputName() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 06" << std::endl;
	std::cout << "Testen, ob der Name des Outputs ausgegeben werden kann: ";
	std::cout << (test::testOutputName() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 07" << std::endl;
	std::cout
			<< "Testen, ob bei negativer Gatterlaufzeit eine Fehlermeldung angezeigt wird: ";
	std::cout << (test::testNegativeDelay() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 08" << std::endl;
	std::cout << "Testen, ob fehlende Eingangsverbindung erkannt wird: ";
	std::cout << (test::testMissingInput() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 09" << std::endl;
	std::cout << "Testen, ob fehlende Ausgangsverbindung erkannt wird: ";
	std::cout << (test::testMissingOutput() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 10" << std::endl;
	std::cout
			<< "Testen, ob die Verbindung zwischen Input und Gate gueltig ist: ";
	std::cout << test::testInvalidInput();
	std::cout << std::endl << std::endl;

	std::cout << "Test ID: T 11" << std::endl;
	std::cout
			<< "Testen, ob die Verbindung zwischen Output und Gate gueltig ist: ";
	std::cout << (test::testInvalidOutput() ? "OK" : "NOK") << std::endl
			<< std::endl << std::endl;

	std::cout << "Test ID: T 12" << std::endl;
	std::cout
			<< "Testen, ob die Verbindung zwischen Gate und Gate gueltig ist: ";
	std::cout << (test::testInvalidGate() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 13" << std::endl;
	std::cout << "Testen, ob Input mit dem richtigen Input-Index verbindet: ";
	std::cout << (test::testInputwithInvalidInput() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 14" << std::endl;
	std::cout << "Testen, ob Output mit richtigem GateIndex verbindet: ";
	std::cout << (test::testOutputwithInvalidInput() ? "OK" : "NOK")
			<< std::endl << std::endl;

	std::cout << "Test ID: T 15" << std::endl;
	std::cout
			<< "Testen, ob die Namen vom Input, Output und Gate schon deklariert werden: ";
	std::cout << (test::testAssert_NameValid() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 16" << std::endl;
	std::cout << "Testen, ob das Network Zustandautomaten konsistent ist: ";
	std::cout << (test::testZustandautomatConsistent() ? "OK" : "NOK")
			<< std::endl << std::endl;

	std::cout << "Test ID: T 17" << std::endl;
	std::cout
			<< "Testen, ob das Struktur des Zustandautomatens korrekt ausgegeben wird: ";
	std::cout << (test::testPrettyPrintZustandautomat() ? "OK" : "NOK")
			<< std::endl << std::endl;

	std::cout << "Test ID: T 18" << std::endl;
	std::cout
			<< "Testen, ob die Signalverlaeufe des Zustandautomaten die Erwartung entspricht: ";
	std::cout << (test::testPlotZustandautomaten() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 19" << std::endl;
	std::cout << "Testen, ob die C0-Coverage Abdeckung 100% ist: ";
	std::cout << (test::networkConsistentC0() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 20" << std::endl;
	std::cout
			<< "Testen, ob die Speicherung des Schieberegisters die Erwartung entspricht: ";
	std::cout << (test::testSaveNetwork() ? "OK" : "NOK") << std::endl
			<< std::endl;

	std::cout << "Test ID: T 21" << std::endl;
	std::cout
			<< "Testen, ob das Laden des Schieberegisters die Erwartung entspricht: ";
	std::cout << std::endl << std::endl << test::testLoadNetwork() << std::endl
			<< std::endl;

// 3. Labor Durchfuehrung ( Test fuer 1.2.3)

	//	FileInput test;
	//	test.load("example").prettyPrint();

// Probe mit 1-2-Demux Network

	//	Network Demux = test::make12Demux();
	//	Testbed testBed(Demux);

// 4-Bit-Shift-Register wird aus Saves-Ordner erst geladen.
	FileInput test;
	const Network load = test.load(test::makeShiftregister().name());


	std::cout << "Test ID: T 22" << std::endl;
		std::cout
				<< "Testen, ob das Laden und das Plotten  des Schieberegisters  "
				" mittels Pruefstandklasse Testbed Erwartungen entspricht: " << std::endl << std::endl;
	//Danach wird Testbed fuer das Schieberegister instanziert.
	Testbed testBed(load);

	//Rechteckquelle fuer Eingang CLK des Schieberegisters wird konfiguriert.
	testBed.addClockSource("CLK", 50, 0);

	//Rechteckquelle fuer Eingang D des Schieberegisters wird konfiguriert.
	testBed.addClockSource("D", 60, 0);

	//Simulationsdauer von 1000 Sekunden wird gestartet.
	testBed.runTest(1000);

	std::cout << std::endl;
	std::cout << "DFSM-SIM Testprogramm beendet." << std::endl;


// vom 1. Labor (auskomentiert, um aufzurauemen)
//
//	Gate myTff_1("myTff_1", &tff, 5);
//	Gate myTff_2("myTff_2", &tff, 5);
//	Gate myTff_3("myTff_3", &tff, 5);
//
//	//  Gatterlaufzeit: 10 Nanosekunden
//	Gate myDff("DFF", &dff, 120);
//	Volt CLK_In = 0;
//	Volt D_In = 0;
//	Volt Q_Out = 0.0;
//
//	// Ein- bzw. Ausgabe wird in .csv gespeichert
//	std::ofstream outFile("Plots/d_flip_flop_data.csv");
//	outFile << "time,CLK_In,D_In,Q_Out" << "\n";
//
//	for (sgnl::Nanoseconds time = 0; time <= 1000; time++)
//	{
//		// D (60 ns) und  CLK (50 ns) Eingaenge werden berechnet
//		if (60 <= time % 120 && time % 120 < 120)
//		{
//			D_In = HIGH_LEVEL_VOLT;
//		}
//		else
//		{
//			D_In = LOW_LEVEL_VOLT;
//		}
//
//		if (50 <= time % 100 && time % 100 < 100)
//		{
//			CLK_In = HIGH_LEVEL_VOLT;
//		}
//		else
//		{
//			CLK_In = LOW_LEVEL_VOLT;
//		}
//
//		// D und CLK Eingaenge werden gesetzt
//		myDff.setInput(0, D_In);
//		myDff.setInput(1, CLK_In);
//
//		// SimulationAnschritt wird durchgefuehrt
//		myDff.simulationStep();
//		Q_Out = myDff.outputs()[0];
//
//		// Data wird ins File gespeichert
//		outFile << time << "," << CLK_In << "," << D_In << "," << Q_Out << "\n";
//
//	}
//
//	// File schliessen
//	outFile.close();

//	// .exe File oeffnen, um Coverage zu erstellen. Enter auf Konsole druecken (Fehler).
//		const char* exe = R"(D:\Sinau\SEM4\SWE\WS2425\Labor\DFSM_SIM\swe_gcov_windows.exe)";
//		system(exe);

	return 0;
}

/*! \mainpage Labor Software Engineering: Dokumentation
 *  Bitte lesen: \ref einstieg "Einstieg ins Projekt"
 */

/*! \page lab_1 Labor 1
 * Vorbereitung
 * ------------
 * ## a1
 *Hinter sgnl::Volt steckt der Datentyp Double und hinter sgnl::Nanoseconds steht der Datentyp Integer.

 *## a2
 * Die Verwendung von Aliasen bietet den Vorteil, dass es nicht mehr notwendig ist, Einheiten an Variablennamen anzuhaengen.
 * Dadurch wird der Code uebersichtlicher und Fehler werden vermieden.
 * Aufgrund dessen werden die Einheiten immer klar definiert und nicht vermischt.
 *
 *## a3
 *sgnl:: entspricht dem Namespace Signal.
 *
 *## a4
 *Die Verwendung von Namespaces zielt darauf ab, Namenskonflikte im Code zu verhindern,
 *indem sie in fuer einen festgelegten Wertebereich fuer Bezeichner oder Datentypen gueltig sind.
 *Dadurch wird eine verbesserte Struktur und Uebersichtlichkeit des Codes erreicht.
 *
 *## b1
 *Die Lebensdauer der globalen Objekte wie and2, tff und buf1 ist die gesamte
 Laufzeit des Programms.

 *## b2
 *	Gate myTff_1("myTff_1", &tff, 5);
 *	Gate myTff_2("myTff_2", &tff, 5);
 *	Gate myTff_3("myTff_3", &tff, 5);
 *
 *## b3
 * Da es sich bei den myTff-Objekten, um Instanzen der Klasse GateLogic handelt,
 * die zu der Gate-Klasse eine Assoziationsbeziehung fuehren, sind diese
 * unabhaengig voneinander und koennen auf dasselbe pgl::tff-Objekt zugreifen.
 * GateLogic wird nur fuers Logik der Gatter verwendet, deshalb werden der
 * Zustand der Flipflops nicht im pgl::tff-Objekt gespeichert.
 * Stattdessen wird der Zustand jedes Flipflops in den jeweiligen
 * Instanzvariablen der Gate-Objekte (myTff_1, myTff_2, myTff_3) gespeichert.
 *
 * Durchfuehrung
 * ------------
 *## 1.2.1
 *
 * - Das System heisst DFSM-SIM
 * - Der Akteur heisst Benutzer (z.B. Geschaeftsfuehrer oder DigiSoft Bielefeld GmbH (aus Durchfuehrung).
 * - UC1, UC2, UC3
 *
 *##2.1.2 Attribute
 *
 *- std::map< std::string, Gate> gate_;
 *- std::map< std::string, std::vector<Pin>> inputConnections_;
 *- std::map< std::string, Pin> outputConnections_;
 *- std::map< Pin, std::vector<Pin>> gate2GateConnections_;
 *- std::string name_;
 *- sgnl::Nanoseconds propagationDelay;
 *
 *##2.1.3 Konstruktor und Methoden
 *
 *- Network::Network(std::string a_name, sgnl::Nanoseconds a_propagationDelay);
 *- bool Network::addInput(std::string a_name);
 *- bool Network::addOutput(std::string a_name);
 *- bool Network::addGate(std::string a_name, GateLogic* a_logic);
 *- bool Network::connectInput(std::string a_inputName, std::string a_inGateName, int a_inPinIdx);
 *- bool Network::connectOutput(std::string a_outputName, std::string a_outGateName, int a_outPinIdx);
 *- bool Network::connectGates(std::string a_outGateName, int a_outPinIdx, std::string a_onGateName, int a_inPinIdx);
 *- bool Network::consistent();
 *- void Network::simulationStep(std::map <std::string, sgnl::Volt> a_inputs);
 *- std::map< std::string, sgnl::Volt> Network::outputs();
 *- void Network::prettyPrint();
 *
 *## 2.1.4 Zugriffsrechte
 * - Die Methoden sind public, damit Benutzer der Zugriff an Funktionen des
 * Networks hat(Methoden, die Werte von Attributen veraendern oder nur auslesen
 * stehen hier zur Verfuegung). Die Attributen sind private, damit der Kunde die
 * Attributen (die nicht veraendert werden sollen) nur auslesen kann. .
 *
 * - (Beispiel: Kunden koennen nur mittels std::map<std::string, sgnl::Volt>
 * outputs() die Spannungen an den Ausgaengen zugreifen, aber nicht veraendern).
 *
 */

/*! \page lab_2 Labor 2
 *###   Labor 2   ###

 * Vorbereitung:
 * ------------
 *		...
 *
 * Durchfuehrung:
 * ------------
 * ## 2.1 const-Methoden (Tips)
 *
 * - In unserem Fall kann man den "const_iterator" benutzen, um auf
 *  iterierte Objekte zuzugreifen (stl_map.h, Zeile 165).
 *
 * - Wenn man mit dem []-operator auf ein nicht existierende Objekt
 * einer std::map mit einem bestimmten Key zugreift, so wird ein leeres Objekt
 * mit diesem Key hinzugefuegt. find und at sind sicherer, wenn man nur auf
 * existierende Objekte zugreifen moechten (ohne das Verhalten von std::map
 * zu veraendern
 *
 */

/*! \page lab_3 Labor 3
 *###   Labor 3   ###

 * Vorbereitung:
 * ------------
 *	 ##1.2.1 Integration von FileOutput
 *
 *##a
 * Da const refractoring durchgefuehrt wurde, steigert die Codequalitaet. Die
 * Werte, die nicht geaendert werden darf werden nicht veraenderbar. Die
 * Methoden von Network Klasse sind "gefahrlos" aufrufbar. Darueber hinaus,
 * liest die Klasse FileOutput nur die Attributen von im Parameter uebergebenen
 * Network-Objekt ein. Deswegen macht es Sinn FileOutput als friend von Network
 * zu deklarieren, damit keine zusaetzliche Massnahme zur Integration
 * erforderlich ist.
 *
 *##b
 * Die Methode gehoert zur Klasse und nicht zur Instanz. Es wird ermoeglicht,
 * die Methode unabhaengig von einem Objekt der Klasse aufzurufen
 * [Objektfreier-Zugriff = Klassenname::methode()]. Beim Aufruf mittels Objekt
 * wird jedoch das Objekt ignoriert, und noch auf Klassenebene existieren.
 *
 *##c
 *
 * Im namespace gibt es keine Instanz (Objekt). Da FileOutput nur static
 * Methoden enthaelt, kann FileOutput als namespace sein.
 *
 * Durchfuehrung:
 * ------------
 *
 * ##1.2.2 Implementierung
 *
 * ##b
 *
 * Wenn ein Parameter als Kopie/Value eingegeben wird, wird eine "Kopie"
 * erstellt, der in Funktion verwendet wird, d.h. das originale Variable werden
 * sich nicht aendert. Da a_lineNumber inkrementiert wird, muss a_lineNumber als
 * Referenz in Parameter uebergeben.
 *
 * ##1.2.3 Test
 *
 * ##b
 * Die Diskrepanz ergibt sich daraus, dass Block::prettyPrint() als allgemeine Methode
 * konzipiert ist (zu Debuggen z.B.), waehrend example.nw ein stark
 * strukturiertes Format (JSON) ist.. In FileOutput wuerde die spezifische
 * String-Bloecke mittels Methode ( wie z.B. FileOutput::makeInputsBlock()
 * eingefuegt.
 *
 */

/*! \page lab_4 Labor 4
 *###   Labor 4   ###

 * Vorbereitung:
 * ------------
 * ##1.1 Fremdquellen
 *
 *##a
 * Falsch
 *
 *##b
 * Falsch
 *
 *##c
 * Richtig (ohne Mangelgewaehr)
 *
 *##d
 * Richtig (ohne Mangelgewaehr, Urheber wird nicht haftbar)
 *
 *##e
 * Richtig
 *
 *##f
 * Richtig
 *
 *##g
 * Falsch
 *
 *##h
 * Falsch (darf auch verkauft werden)
 *
 *##i
 * Richtig
 *
 * Durchfuehrung:
 * ------------
 *
 */

/*! \page klassendiagramm Klassendiagramm
 *
 *	Diese Seite enthaelt das Klassendiagramm des Projekts DFSM-SIM
 *
 * \image html UMLVL1.png
 *
 */

/*! \page dflipflop DFlipFlop (Vorbereitung Labor 1 Aufgabe 1.2.2.)
 *
 *	Diese Seite enthaelt das Aktivitaetsdiagramm des Plotten des D FlipFlops und das Signalverlauf
 *
 * \image html 01VorLabor_Aktivitaetsdiagramm_SimulationsStep.png
 *
 * Die folgende Abbildung zeigt den Signalverlauf eines DFlipFlops mit den Perioden 120 Ns  fuer Input D und 100 Ns fuer CLK
 *
 * \image html DFF_Matlab_newest.png
 * \include Plots\Zustandautomat.m
 */

/*! \page simulationstep SimulationStep (Durchfuehrung Labor 1 Aufgabe 2.3.2.)
 *
 *	Diese Seite enthaelt das Aktivitaetsdiagramm von der Methode
 *	simulationStep() der Klasse Network
 *
 * \image html Aktivitaetsdiagramm_SimulationsStep.png
 *
 */

/*! \page demux 1-2-Demux (Vorbereitung Labor 2 Aufgabe 1.3.1.)
 *
 *	Diese Seite enthaelt das Signalverlauf eines 1-2-Demuxs
 *
 * \image html 12Demux_Matlab.png
 * \include Plots\sim12Demux.m
 */

/*! \page zustandautomat Zustandautomat (Vorbereitung Labor 2 Aufgabe 1.4.1.)
 *	Diese Seite enthaelt das Signalverlauf eines Zustandautomats
 *
 * \image html Zustandautomat_Matlab.png
 * \include Plots\Zustandautomat.m
 */

/*! \page usecasediagramm Use-Case-Diagramm
 *	Diese Seite enthaelt das Use-Case-Diagramm fuer dieses Projekt
 *	(Erklaert die Beziehung zwischen Akteur und Funktionen des Programms).
 *
 *  \image html UseCaseDiagramm.png
 */

/*! \page c0coverage C0-Coverage
 *
 *	Auf dieser Seite steht die Coverage von Funktion networkConsistentC0 der
 *	Klasse Tests zur Verfuegung. In dieser Funktion wurde verschiedene (insg. 7)
 *	Schlechtfaelle der Funktion "bool consistent()" in Klasse Network ermittelt.
 *
 *  \image html Covg_C0.png
 *
 *  Die Coverage dieser Funktion wurde mittels Schlechtfaelle (entsprechend des
 *  Aktivitaetsdiagramm in Network_consistent.png) durchgefuehrt. Damit wurde
 *  bewiesen, dass jedes einzelne Statement von Methode "bool consistent()"
 *  mindestens einmal getroffer worden sein.
 *
 *  \image html Network_consistent.png
 */

/*! \page coverage Coverage
 *
 *	Auf dieser Seite steht ein Screenshot von Coverage_Summary.html zur
 *	Verfuegung. Coverage ist ein Mass (hier Prozentual) fuer wie viel des
 *	Quellcodes beim Testen ausgefuehrt wurde. Damit koennen nicht getestete
 *	Teile des Codes identifiziert, um sicherzustellen, dass die Tests umfassend
 *	sind. (coverage Ordner muss zuerst ins doc Ordner Eingefuegt)
 *
 *  \image html Covg_Summary.png
 */

/*! \page save FileOutput::save(..) Sequenzdiagramm
 *
 *	Auf dieser Seite steht das Sequenzdiagramm fuer FileOutput::save() und andere
 *	Dokumentation. Hier wird dargestellt, wie ein Network Objekt in Form eines
 *	Save-Files (JSON-Format) gespeichert wird.
 *
 *  \image html Sequenzdiagramm.png
 *
 *  Inhalt des .nw Save-Files fuers 4-Bit-Schieberegister (JSON-Format)
 *
 *  \include Saves\4-Bit-ShiftRegister.nw
 *
 */

/*! \page parse FileInput::parse() Zustandsdiagramm
 *
 * Auf dieser Seite steht das Zustandsdiagramm fuer FileInput::parse(). Dieses
 * Diagramm erklaert was bei jeden Zustand von FileInput::parse() passieren wird.
 *
 * \image html parse_Methode_Zustandsdiagramm.png
 */

/*! \page testbed Testbed::runTest() Test- und Signal- verlauf
 *
 * Diese Seite enthaelt der Signalverlauf eines 4-Bit-Schieberegisters und deren
 * Signal- bzw. Testlauf (Vorbereitung, Simulation und Plot) der mittels
 * Tesbed::runTest() simuliert, und geplottet wurde.
 *
 * \image html Testlauf_AktDia.png
 * \image html plottestBed.bmp
 */

/*! \page anforderungen Anforderungen
 *
 * Anforderungsliste
 * =================
 *
 *  | ID    | Anforderung                              																               															  | U, W? | Erlaeuterungen	  							   	  	| F / NF | Test-ID (falls F) 				   | UC-ID (falls F) |
 *  | ----- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------| ----- | --------------------------------------------------- | ------ | ----------------------------------- | --------------- |
 *  | A001  | Die Klasse soll in der Lage sein, beliebige Gattertypen abzubilden.                        	     	       																	  |       |               	            					    |   F    | T001		          				   | UC-1      	   	 |
 *  | A002  | Die Gatterlaufzeit soll einstellbar sein.											              																				  |       |               	  		    					    |   F    | T007              				   | UC-1            |
 *  | A003  | Die Inputs des Gatters werden gesetzt, eine Funktion zur Simulation wird aufgerufen, und die Outputs werden abgeholt.  														  |   U   | die Network::simulationStep()  wird hier aufgerufen. |   F    | n.z.	             				   | UC-3            |
 *  | A004  | Es soll moeglich sein, viele einzelne Gatter als Netzwerk zu simulieren.																										  |       |													    |   F    | T001	        				       | UC-2            |
 *  | A005  | Gatteroutputs sollen mit Gatterinputs verbunden werden koennen.						              				          													  |       |               									    |   F    | n.z.	             				   | UC-11           |
 *  | A006  | Das Programm soll sich gut debuggen lassen						              																								  |   U   | was bedeutet "gut debuggen" ?					    |   NF   | n.z.	             				   | n.z.            |
 *  | A007  | Ein Network enthaelt immer einen Input und einen Output.              						  			              														  |       |               				                        |   F    | T005, T006, T008, T009              | UC-7/UC-8       |
 *  | A008  | Inputs und Outputs sollen benennbar sein.							            																								  |   U   |               								        |   NF   | T005, T006			               | n.z.            |
 *  | A009  | Auf einem Input darf nur ein einziges Signal anliegen. 								 		              																	  |   U   | 		      								        |   F    | T015					               | UC-13           |
 *  | A010  | Auf einem Output duerfen auf beliebig viele (verschiedene) Inputs gelegt werden (Fan-Out).					                  												  |       |               								        |   F	 | n.z.             				   | UC-13           |
 *  | A011  | Es muss sichergestellt werden, dass alle Inputs und Outputs verwendet werden, und zwar "konsistent". 																			  |   W   | Sanity Check										|   F	 | T010, T011, T012, ,T013, T014       | UC-13           |
 *  | A012  | Die Netzwerkstruktur soll schoen formatiert auf der Konsole ausgegeben werden koennen. 											   											  |   U   | "schoen"       									    |   F	 | T002             				   | n. z.           |
 *  | A013  | Das Netzwerk soll fertig definiert und benannt werden koennen und zur Simulation bereit sein.   		 											  				  			  |       |               										|   F    | T004						           | UC-3            |
 *  | A014  | Die Simulation soll von einer Pruefstand-Klasse uebernommen werden.				    													  				  					  |       |               										|   F    | T003						           | UC-3            |
 *  | A015  | Signalquellen wie z.B. Taktsignale sollen zur Verfuegung gestellt werden.    									   										     				  	  |       |               										|   F    | n.z.		             			   | UC-2            |
 *  | A016  | Das Netzwerk soll an den Pruefstand angeschlossen werden. 																												      |       |               										|   F    | n.z.		             			   | UC-2            |
 *  | A017  | Die Signalquellen am Pruefstand werden konfiguriert und mit den Netzwerkinputs verbunden, zum Schluss wird eine Simulation durchgefuehrt. 								 	  |       |               										|   F    | T003		      			           | UC-14/UC-15     |
 *  | A018  | Ein Bitmap-Bild soll automatisch gespeichert werden, das die Zeitverlaeufe der Simulationsergebnisse zeigt.											 				 		  |       |               										|   F    | n.z.		             			   | UC-4            |
 *  | A019  | Ein definiertes, konsistentes Netzwerk soll in einer Datei gespeichert und spaeter geladen werden koennen.  										   				  			  |       |               										|   F    | n.z.		             			   | UC-1            |
 *  | A020  | Selbstserklaerende Namen sollen fuer Variablen, Funktionen usw. verwendet werden, die ihren entsprechenden Zweck widerspiegeln. 					  				  			  |       |               										|   NF   | n.z.		             			   | n. z.           |
 *  | A021  | Den Code soll im Allman-Style formatiert werden.   									  																	  				  	  |       |               										|   NF   | n.z. 	        				   | n. z.           |
 *  | A022  | Zeilen duerfen nicht breiter als 80 Zeichen sein.                                        				  														  				  |       |               										|   NF	 | n.z. 	        				   | n. z.           |
 *  | A023  | Kommentare sollen sparsam eingesetzt werden.                                         																	  				   	  	  |       |               										|   NF   | n.z. 	        				   | n. z.           |
 *  | A024  | Bevor Kommentar geschrieben werden, soll der Code zuerst vereinfacht werden.	                                          											  			  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A025  | Funktionen sollen nicht zu lang sein. (z. B. 50 Zeilen und mehr)                                          												  				  	  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A026  | Doppelter Code und "Magic Numbers" sollen vermieden werden, stattdessen sollen Konstanten verwendet werden.                             									  	  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A027  | Alle Dokumentationen (Diagramme, Texte, Codebeispiele, Tabellen) sollen in die Webseite (HTML) integriert werden. 								  				  			  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A028  | Unklarheiten sollen in einem zugehoerigen Beschreibungstext erklaert werden.                                          										  				  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A029  | Jede hinzugefuegte Methode oder Klasse soll umfassend getestet werden.                        											  				  					  |       |               										|   F    | n.z.  	      	 				   | n. z.           |
 *  | A030  | Die Projektlaufzeit wird auf ca. drei Monaten festgelegt.	  																													  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *  | A031  | Const-Correctness soll durchgefuehrt werden (Durchfuehrung Labor 2).	  																										  |       |               										|   NF   | n.z.  	      	 				   | n. z.           |
 *
 * NF = nicht funktional F = funktional n.Z. = nicht Zugeordnet
 */

/*! \page tests Tests
 *
 * Tests
 * =====
 *
 *  | ID    | Systemzustand     		 		  	  	 						 	 | Test / Testschritt          							   			    	  												  	 				 			| Anforderungs-ID  | Erwartetes Verhalten	                 								| Beobachtetes Verhalten 	       	       			        		          										  | Ergebnis OK / NOK |
 *  | ----- | ---------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------| ---------------- | --------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------  | ----------------- |
 *  | T001  | 1-2 Demux Network 		    					  				 	 | 1. Ein 1-2-Demux Network soll erstellt und zurueckgegeben werden.     	  			   										 				 			| A004,A001        | Ob eine Verbindung zwischen Input und Output erzeugt werden koennen.  | Network ist Konsistent und  keine Fehler wurde gefunden 					  								 		  | OK                |
 *  |       | 				    		    					 		 		 	 | 2. Mithilfe der Network::consistent() soll das Network auf Konsistenz ueberprueft werden. 								     				 			|                  | ...					        	     								| ...						         				 						  										  | ...               |
 *  | T002  | 1-2 Demux Network 								    				 | Es soll getestet werden, ob das Struktur des Networks auf der Konsole mittels test::testPrettyPrint() korrekt ausgegeben wird.	 			 			| A012		     	| Struktur wird korrekt auf der Konsole ausgegeben.    	 				| Struktur wird korrekt auf der Konsole ausgegeben. 						  								 		  | OK                |
 *  | T003  | 1-2 Demux Network 		    					  		         	 | Eine Simulation fuer 1-zu-2 Demux wird durchgefuehrt und deren Outputs werden in einem CSV Datei gespeichert. 				 				 			| A014,A017        | Simulationsergebnis entspricht Wahrheitstabelle. 				    	| Simulationsergebnis entspricht Wahrheitstabelle.		    				  								 		  | OK                |
 *  | T004  | Network-Name wird vorhanden   					  				 	 | Es soll getestet werden, ob der Name des Networks ausgegebeben werden kann. 												  	 				 			| A013             | Wenn der Name vom Network existiert  wird True zurueckgegeben. 		| true wird zurueckgegeben da der Network-Name schon existiert. 			  										  | OK                |
 *  | T005  | Input-Name wird vorhanden     					  				 	 | Es soll getestet werden, ob der Name des Inputs ausgegeben werden kann.     												     				 			| A007,A008        | Wenn der Name vom Input existiert wird True zurueckgegeben. 			| true wird zurueckgegeben da der Input-Name schon existiert. 				  										  | OK                |
 *  | T006  | Output-Name wird vorhanden    					  	   			 	 | Es soll getestet werden, ob der Name des Outputs ausgegeben werden kann.	  												     				 			| A007,A008        | Wenn der Name vom Output existiert wird True zurueckgegeben. 			| true wird zurueckgegeben da der Output-Name schon existiert. 			     								 		  | OK 			      |
 *  | T007  | Network mit negativer Gatterlaufzeit wird vorhanden 				 	 | Es soll getestet werden, ob bei Erstellung eines Networks mit negativer  Gatterlaufzeit eine Fehlermeldung angezeigt wird.    				 			| A002             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.   		| Fehlermeldung wurde angezeigt "Network: Propagation delay must be >= 0."			    					 		  | OK                |
 *  | T008  | Network mit ungueltiger Input-Verbindung wird vorhanden.  		 	 | Es soll getestet werden, ob ein Network mit ungueltiger Input-Verbindung erkannt wuerde. 									 				 			| A007             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung wurde angezeigt "Network: Input " << it->first << " is not connected."  					 		  | OK                |
 *  | T009  | Network mit ungueltiger Output-Verbindung wird vorhanden. 		 	 | Es soll getestet werden, ob ein Network mit ungueltiger Output-Verbindung erkannt wuerde. 									 				 			| A007             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung wurde angezeigt "Network: Output " << it->first << " is not connected." 					 		  | OK				  |
 *  | T010  | Network mit ungueltigen Input und Gate-Verbindungen werden vorhanden.  | Es soll getestet werden, ob ein Network mit ungueltiger Verbindung zwischen Input und Gate erkannt wuerde. 					 				 			| A011             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B. "Network: inGateName: Gate with name " << a_inGateName << " does not exist."		  | OK				  |
 *  | T011  | Network mit ungueltigen Output und Gate-Verbindungen werden vorhanden. | Es soll getestet werden, ob ein Network mit ungueltiger Verbindung zwischen Output und Gate erkannt wuerde.					 				 			| A011             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B.	"Network: outGateName: Gate with name " <<a_outGateName<< " does not exist." 		  | OK				  |
 *  | T012  | Network mit ungueltigen Gate und Gate-Verbindungen werden vorhanden. 	 | Es soll getestet werden, ob ein Network mit ungueltiger Verbindung zwischen Gate und Gate erkannt wuerde.					 				 			| A011             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B.	"Network:Gate"<<a_inGateName<<", input" <<a_inPinIdx<< " has already been connected." | OK				  |
 *  | T013  | Network mit ungueltigen Input und Gate-Verbindungen werden vorhanden.  | Es soll getestet werden, ob ein Network mit ungueltiger Verbindung zwischen Input und Gate erkannt wuerde. 					 				 			| A011             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B. "Network: inputName: Input with name " << a_inputName << " does not exist."		   	  | OK				  |
 *  | T014  | Network mit ungueltigen Output und Gate-Verbindungen werden vorhanden. | Es soll getestet werden, ob ein Network mit ungueltiger Verbindung zwischen Output und Gate erkannt wuerde. 					 				 			| A011             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B. "Network: outGateName: Gate with name " << a_outGateName << " does not exist." 		  | OK				  |
 *  | T015  | Network mit Name von Input, Output oder Gate wird vorhanden.           | Es soll getestet werden, ob ein eingegebener Name von Input, Output oder Gate schon existiert oder nicht.					 				 			| A009             | Es wird kein Network erstellt, Fehlermeldung wird angezeigt.    		| Fehlermeldung angezeigt, z.B. "Network: An input with name " << a_name << " already exists."						  | OK				  |
 *  | T016  | Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden wird vorhanden.	 | Es soll ein Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden erstellt und deren Konsistenz ueberprueft werden. 			 				 			|                  | Zustandsautomat wird konsistent sein.     								| Zustandsautomat ist konsistent.																					  | OK				  |
 *  | T017  | Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden wird vorhanden.  | Es soll ein Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden erstellt und deren Ausgabe auf Konsole ueberprueft werden.  				 			|                  | Formartierte Ausgabe auf der Konsole wird ergolgreich.                	| Ausgabe ist erfolgreich.	                  										    							  | OK                |
 *	| T018  | Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden wird vorhanden.  | Es soll ein Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden erstellt und ein Signal damit erzeugt werden. 			     				 			|                  | Signal wird erfolgreich erzeugt.                  				    	| Signal wurde erfolgreich erzeugt.                    																  | OK                |
 *	| T019  | Unterschiedliche Networks und swe_gcov werden vorhanden. 				 | Es soll getestet werden, ob die Methode test::networkConsistentC0() und swe_gcov in verschiedenen Faellen noch richtig funktioniert (100% C0-Coverage).	|                  | test::consistent() wird die Networks richtig diagnostizieren.   		| consistent() diagnostiziert die Signale richtig.                    												  | OK                |
 *	| T020  | Zustandsautomat(4-Bit-Schieberegister) wird vorhanden.  			 | Es soll ein Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden erstellt und in Saves-Ordner als .nw File gespeichert werden. 			 	 			| A019             | Network wird erfolgreich gespeichert.                  				| Network wurde erfolgreich gespeichert.                    														  | OK                |
 *	| T021  | .nw (4-Bit-Schieberegister) Files in Saves Ordner wird vorhanden.  	 | Es soll ein Zustandsautomat mit Gatterlaufzeit von 5 Nanosekunden (.nw File) vom Saves-Ordner als Network Objekt geladen werden. 			 	 		| A019             | Network wird erfolgreich geladen.                  					| Network wurde erfolgreich geladen.                    															  | OK                |
 *	| T022  | .nw (4-Bit-Schieberegister) Files in Saves Ordner wird vorhanden.  	 | Es soll ein Zustandsautomat (.nw File) vom Saves-Ordner als Network Objekt geladen werden und mittels Methode von Pruefstandklasse Testbed::runTest() als .bmp geplottet. 			| A014 bis A019    | Network wird erfolgreich geladen und als .bmp geplottet.               | Network wurde erfolgreich geladen und geplottet.                    												  | OK                |
 *
 * - Tests muessen so formuliert sein, dass **kein Interpretationsspielraum** bezueglich Systemzustand, Vorgehen oder Verhalten
 *   bleibt - also eindeutig, sodass die Ergebnisse auch eindeutig *reproduzierbar* sind.
 * - Der Systemzustand ist der *Zustand, aus dem heraus der Test durchgefuehrt wird. Auch die Werte aller
 *   Klassenmember muessen angegeben sein*.
 * - Die Testschritte sollen Art und Abfolge der durch den Tester durchzufuehrenden Einzelschritte darlegen.
 * - Stimmt das erwartete mit dem beobachteten Verhalten ueberein, so ist das Ergebnis OK, ansonsten NOK.
 * - Die Tests sind sinnvoll *thematisch* zu *gruppieren*.
 */

/*! \page einstieg Einstieg ins Projekt
 *
 * Erzeugen der Dokumentation
 * ==========================
 *
 * + Passen Sie die Namen Ihrer Gruppenmitglieder an: Dafuer im File *doc/doxygen/doxygen_config.Doxyfile* den Eintrag *PROJECT_BRIEF* aendern.
 * + Stellen Sie sicher, dass alle Bilder und andere Ressourcen, auf die Sie in Ihrer Doku verweisen, im Ordner *doc* bereitliegen.
 * + Starten Sie *Doku_erstellen.bat*. Dadurch wird die HTML-Dokumentation im Ordner *doc/html* erzeugt.
 * + Der Link *Doku.html* fuehrt Sie direkt dort hin.
 *
 * Ordnerstruktur
 * ==============
 *
 * - **myCode** - Hier befindet sich der gesamte C++-Quellcode des Projekts.
 *
 * - **Debug** - Hier legt Eclipse die aus Ihrem Quellcode erstellte ausfuehrbare Datei rein.
 *
 * - **doc** - Hier ihre Bilder etc. fuer die Doku reinlegen.
 *   + **html** - Enthaelt die Doxygen-generierte Doku (siehe *Doku_erstellen.bat*)
 *
 * - **draw_io** - Enthaelt das Diagrammtool draw.io
 *   + **draw_io.exe** - draw.io, das Programm zum Bearbeiten Ihres Zustandsdiagramms und Exportieren als XML
 *
 * - **Doku_erstellen.bat** - Erzeugt mithilfe von Doxygen die Doku in *doc/html*.
 *
 * - **Doku.html** - Oeffnet die Startseite der Doku.
 *
 * Linuxer
 * =======
 *
 * **Folgendes ist nur wichtig, falls Sie unter Linux entwickeln:**
 * - Zunaechst *doxygen* installieren; Unter Debian/Ubuntu z. B. `sudo apt-get update`, dann `sudo apt-get install doxygen`.
 * - Statt *Doku_erstellen.bat* starten Sie *Doku_erstellen_linux.sh* aus einem Terminal heraus: `./Doku_erstellen_linux.sh`. Evtl. muessen Sie das Skript vorher ausfuehrbar machen: `chmod +x ./Doku_erstellen_linux.sh`.
 * - Statt *draw_io.exe* nutzen Sie *draw_io_linux.AppImage*. Evtl. muessen Sie das Programm vorher ausfuehrbar machen: `chmod +x ./draw_io_linux.AppImage`.
 */

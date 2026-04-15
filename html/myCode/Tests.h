/*
 * Tests.h
 *
 *  Created on: Nov 12, 2024
 *      Author: Steven Atmodjo
 */

#ifndef TESTS_H_
#define TESTS_H_

#include <iostream>
using namespace std;

#include <fstream>
#include "network/Network.h"
#include "fileIO/FileOutput.h"
#include "fileIO/FileInput.h"
#include "testbed/Testbed.h"

/*! \namespace test
 *  \brief Testumgebung fuer die Klasse Network
 */
namespace test
{

/*!\brief Demultiplexer (Demux)
 *
 * Erstellt ein 1-zu-2 Demultiplexer mit einer Gatterlaufzeit von 7 Nanosekunden
 *
 * \return Gibt zurueck, ob der Test erfolgreich war ( True == erfolgreich)
 */
Network make12Demux()
{
	Network Demux("1_zu_2_Demux_Network",7);

	//Inputs und Outputs hinzufuegen
	Demux.addInput("E");
	Demux.addInput("S");
	Demux.addOutput("Q0");
	Demux.addOutput("Q1");

	//Gates hinzufuegen ( zwei AND und ein NOT)
	Demux.addGate("first_AND2", pgl::and2);
	Demux.addGate("second_AND2", pgl::and2);
	Demux.addGate("NOT", pgl::not1);

	//Inputs verbinden
	Demux.connectInput("E", "first_AND2", 0);
	Demux.connectInput("S", "NOT", 0);

	Demux.connectInput("E", "second_AND2", 0);
	Demux.connectInput("S", "second_AND2", 1);

	//Gate verbinden
	Demux.connectGates("NOT", 0, "first_AND2", 1);

	//Output verbinden
	Demux.connectOutput("Q0", "first_AND2", 0);
	Demux.connectOutput("Q1", "second_AND2", 0);

	return Demux;

}

/*! \brief T01: Gibt zurueck, ob das Network konsistent oder nicht
 *
 * \return true
 */
bool testNetwork1to2demuxConsistent()
{
	Network test12Demux = test::make12Demux();
	return test12Demux.consistent();
}

/*! \brief T02: Gibt zurueck, ob alle Eigentschaften vom Network korrekt
 * ausgegeben werden (Struktur)
 *
 * \return true
 */
bool testPrettyPrint()
{
	Network test12Demux = test::make12Demux();
	test12Demux.prettyPrint();
	return true;
}

/*! \brief T03: Signalverlaeufe anzeigen, entsprechend der Bedingungen:
 * - E Taktsignal der Periode 120 Nanosekunden
 * - S Taktsignal der Periode 500 Nanosekunden
 * - Simulationsdauer: 1000 Nanosekunden
 * \return true
 */
bool testPlotDemux()
{
	Network test12Demux = test::make12Demux();

	sgnl::Volt S = 0;
	sgnl::Volt E = 0;

	// 1000ns max
	std::ofstream outFile;
	outFile.open("Plots/myResults.csv");
	outFile << "time,E,S,Q0,Q1" << "\n";
	for (int i = 0; i < 1000; i++)
	{
		if (0 < i % 120 && i % 120 <= 59)
		{
			E = LOW_LEVEL_VOLT;
		}
		else
		{
			E = HIGH_LEVEL_VOLT;
		}
		if (0 < i % 500 && i % 500 <= 249)
		{

			S = LOW_LEVEL_VOLT;
		}
		else
		{
			S = HIGH_LEVEL_VOLT;
		}

		std::map<std::string, sgnl::Volt> inputs;
		inputs["S"] = S;
		inputs["E"] = E;


		const std::map<const std::string, const sgnl::Volt> dummy(inputs.begin(),inputs.end());

		// Simulationsschritt somit die Werte werden übergeben
		test12Demux.simulationStep(dummy);

		std::map<std::string, sgnl::Volt> output;
		//Alle Autputs die mit String/Pin zugegriffen werden um den Spannungswert zuzuordnen
		output = test12Demux.outputs();

		outFile << i << "," << E << "," << S << "," << output["Q0"] << ","
				<< output["Q1"] << "\n";

		outFile << std::endl;

	}
	outFile.close();
	return true;
}
/*!
 * \brief T04: Gibt zurueck, ob der Name des Networks ausgegeben werden kann
 * \return true
 */
bool testNetworkName()
{
	Network test12Demux = test::make12Demux();
	cout << "Name des Netwerks ist: " << test12Demux.name() << endl << endl;
	return test12Demux.assert_NameValid(test12Demux.name());
}
/*!
 * \brief T05: Gibt zurueck, ob der Name des Inputs ausgegeben werden kann
 * \return true
 */
bool testInputName()
{
	Network test12Demux = test::make12Demux();
	cout << "Input Name des Netwerks sind: " << endl;
	vector<std::string> inputName = test12Demux.inputNames();
	for (unsigned int i = 0; i < inputName.size(); i++)
	{
		cout << inputName[i] << " ";
	}
	cout << endl << endl;
	return test12Demux.assert_NameValid(test12Demux.name());
}

/*!
 * \brief T06: Gibt zurueck, ob der Name des Outputs ausgegeben werden kann
 * \return true
 */
bool testOutputName()
{
	Network test12Demux = test::make12Demux();
	cout << "Output Name des Netwerks sind: " << endl;
	vector<std::string> outputName = test12Demux.outputNames();
	for (unsigned int i = 0; i < outputName.size(); i++)
	{
		cout << outputName[i] << " ";
	}
	cout << endl << endl;
	return true;
}

/*!
 * \brief T07: Gibt zurueck, ob bei negativer Gatterlaufzeit einer Fehlermeldung ausgibt
 * \return true
 */
bool testNegativeDelay()
{
	Network test("negativ", -10);
	return true;
}

/*!
 * \brief T08: Gibt zurueck, ob das Network mit ungueltiger Eingangsverbindung erkannt wird
 * \return true
 */
bool testMissingInput()
{
	Network test12Demux = test::make12Demux();
	// Einen Random Input hinzufügen und schauen, ob das System es erkennt, dass es nicht verbunden ist
	test12Demux.addInput("X");
	return test12Demux.consistent();
}

/*!
 * \brief T09: Gibt zurueck, ob das Network mit ungueltiger Ausgangsverbindung erkannt
 * \return true
 */
bool testMissingOutput()
{
	Network test12Demux = test::make12Demux();
	// Einen Random Output hinzufüegen und schauen, ob das System es erkennt, dass es nicht verbunden ist
	test12Demux.addOutput("Y");
	return test12Demux.consistent();
}

/*!
 * \brief T10: Gibt zurueck, ob das Network mit ungueltiger Verbindung zwischen
 * Input und Gate erkannt wird
 * \return ob Network noch konsistent wuerde.
 */
bool testInvalidInput()
{
	Network test12Demux = test::make12Demux();

	//wenn Input mit Output statt Gate verbundet wird
	if (test12Demux.connectInput("E", "Q0", 0))
	{
		return test12Demux.consistent();
	}
	//wenn Input mit Input verbundet wird
	if (test12Demux.connectInput("E", "S", 0))
	{
		return test12Demux.consistent();
	}

	//wenn Output-Name statt Input-Name eingegeben wird
	if (test12Demux.connectInput("Q0", "first_AND2", 0))
	{
		return test12Demux.consistent();
	}

	//wenn selben Input verbundet wird
	if (test12Demux.connectInput("E", "first_AND2", 0))
	{
		return test12Demux.consistent();
	}

	return true;
}

/*!
 * \brief T11: Gibt zurueck, ob das Network mit ungueltige Verbindung zwischen Output und Gate erkannt
 * \return ob Network noch konsistent wuerde.
 */
bool testInvalidOutput()
{
	Network test12Demux = test::make12Demux();

	//wenn Output mit Input statt Gate verbundet werden
	return test12Demux.connectOutput("Q0", "E", 0);

	//wenn Input-Name statt Output-Name eingegeben wird
	return test12Demux.connectOutput("E", "first_AND2", 0);

	//wenn demselben Output verbundet wird
	return test12Demux.connectOutput("Q0", "first_AND2", 0);

	//wenn Output mit Output verbundet wird
	return test12Demux.connectOutput("Q0", "Q1", 0);

}

/*!
 * \brief T12: Gibt zurueck, ob das Network mit ungueltige Verbindung zwischen Gate und Gate erkannt
 * \return ob Network noch konsistent wuerde.
 */
bool testInvalidGate()
{
	Network test12Demux = test::make12Demux();

	//wenn Gate-Output mit einem anderen Gate-Input verbundet werden, welches schon verbunden ist
	return test12Demux.connectGates("first_AND2", 0, "second_AND2", 1);

	//wenn Gate-Output mit einem nicht existierenden Gate-Input verbindet
	return test12Demux.connectGates("first_AND2", 0, "TFF", 0);

	// Gate-Output mit nicht existierendem Gate-Pin verbindet
	return test12Demux.connectGates("NOT", 0, "first_AND2", 3);

	// non-existierende Gate-Output mit Gate-Pin verbindet
	test12Demux.addGate("third_AND2", pgl::and2);
	return test12Demux.connectGates("NOT", 1, "first_AND2", 0);
}

/*!
 * \brief T13: Gibt zurueck, ob falsche Verbindung zwischen Input und Gate erkannt wird (hier mit fehlender Anzahl von Input)
 * \return true
 */
bool testInputwithInvalidInput()
{
	Network test12Demux = test::make12Demux();
	test12Demux.addGate("third_AND2", pgl::and2);

	//wenn Input mit existierende Input verbundet werden.
	return test12Demux.connectInput("E", "third_AND2", 3);
}

/*!
 * \brief T14: Gibt zurueck, ob falsche Verbindung zwischen Output und Gate erkannt wird (hier mit fehlender Anzahl von Input)
 * \return true
 */
bool testOutputwithInvalidInput()
{
	Network test12Demux = test::make12Demux();
	test12Demux.addGate("third_AND2", pgl::and2);
	test12Demux.addOutput("Q2");

	//wenn Output mit non-existierende Input verbundet werden.
	return test12Demux.connectOutput("Q2", "third_AND2", 2);
}

/*!
 * \brief T15: Gibt zurueck, ob der Name von Input, Output oder Gate schon existiert
 * \return true
 */
bool testAssert_NameValid()
{
	Network test12Demux = test::make12Demux();

	//mit existierendem Input-Name
	return test12Demux.addInput("E");

	//mit existierendem Output-Name
	return test12Demux.addOutput("Q0");

	//mit existierendem Gate
	return test12Demux.addGate("first_AND2", pgl::and2);

}
/*!
 * \brief Definiert ein Network mit einer Gatterlaufzeit von 5 Nanosekunden
 * \return ShiftRegister
 */
Network makeShiftregister()
{
	Network ShiftRegister("4-Bit-ShiftRegister", 5);

	// Input hinzufügen
	ShiftRegister.addInput("D");
	ShiftRegister.addInput("CLK");
	// 4 Gates hinzufügen DFF
	ShiftRegister.addGate("dff0", pgl::dff);
	ShiftRegister.addGate("dff1", pgl::dff);
	ShiftRegister.addGate("dff2", pgl::dff);
	ShiftRegister.addGate("dff3", pgl::dff);

	// 4 Ausgänge für den aktuellen Ausgangszustand
	ShiftRegister.addOutput("Q0");
	ShiftRegister.addOutput("Q1");
	ShiftRegister.addOutput("Q2");
	ShiftRegister.addOutput("Q3");

	ShiftRegister.connectInput("D", "dff0", 0);
	ShiftRegister.connectInput("CLK", "dff0", 1);
	ShiftRegister.connectOutput("Q0", "dff0", 0);

	ShiftRegister.connectGates("dff0", 0, "dff1", 0);
	ShiftRegister.connectInput("CLK", "dff1", 1);
	ShiftRegister.connectOutput("Q1", "dff1", 0);

	ShiftRegister.connectGates("dff1", 0, "dff2", 0);
	ShiftRegister.connectInput("CLK", "dff2", 1);
	ShiftRegister.connectOutput("Q2", "dff2", 0);

	ShiftRegister.connectGates("dff2", 0, "dff3", 0);
	ShiftRegister.connectInput("CLK", "dff3", 1);
	ShiftRegister.connectOutput("Q3", "dff3", 0);

	return ShiftRegister;
}

/*!
 * \brief T16: Gibt zurueck, ob der Schieberegister konsistent ist oder nicht
 * \return Ob Zustandautomat konsistent ist
 */
bool testZustandautomatConsistent()
{
	return test::makeShiftregister().consistent();
}

/*!
 * \brief T17: Gibt zurueck, ob alle Eigentschaften vom Network korrekt
 * mittels Network::prettyPrint() ausgegeben werden (Struktur)
 * \return true
 */
bool testPrettyPrintZustandautomat()
{
	Network shiftRegister = test::makeShiftregister();
	shiftRegister.prettyPrint();
	return true;
}

/*!
 * \brief T18: Signalverlaeufe anzeigen, unter den Bedingungen:
 * - Simulationsdauer: 1000 Nanosekunden
 * - D Taktsignal der Periode 500 Nanosekunden
 * - CLK Taktsignal der Periode 120 Nanosekunden
 * \return true
 */
bool testPlotZustandautomaten()
{

	Network goodCaseZustandautomat = test::makeShiftregister();
	sgnl::Volt D = 0;
	sgnl::Volt CLK = 0;

	std::ofstream outFile("Plots/Zustandautomat.csv");
	outFile << "time,D,CLK,Q0,Q1,Q2,Q3" << "\n";
	for (int i = 0; i < 1000; i++)
	{
		if (0 < i % 500 && i % 500 <= 249)
		{
			D = HIGH_LEVEL_VOLT;
		}
		else
		{
			D = LOW_LEVEL_VOLT; //low
		}
		if (0 < i % 120 && i % 120 <= 59)
		{
			CLK = HIGH_LEVEL_VOLT;
		}
		else
		{
			CLK = LOW_LEVEL_VOLT;
		}
		std::map<std::string, sgnl::Volt> inputs;
		inputs["D"] = D;
		inputs["CLK"] = CLK;
		const std::map<const std::string, const sgnl::Volt> dummy(inputs.begin(),inputs.end());

		goodCaseZustandautomat.simulationStep(dummy);
		std::map<std::string, sgnl::Volt> outputs =
				goodCaseZustandautomat.outputs();
		std::map<std::string, sgnl::Volt> output;
		output = goodCaseZustandautomat.outputs();
		outFile << i << "," << D << "," << CLK << "," << output["Q0"];
		outFile << "," << output["Q1"] << "," << output["Q2"] << ","
				<< output["Q3"] << "\n";
	}
	outFile.close();
	return goodCaseZustandautomat.consistent();
}

/*!
 * \brief T19: Prueft mit verschiedenen Networks, ob 100% C0-Abdeckung
 * erreicht wuerde und ob gcov richtig funktioniert.
 * \return true
 */
bool networkConsistentC0()
{

	//Leeres Network (erst 3 Pruefungen abdecken 3/7)
	Network emptyNetwork("empty", 10);
	emptyNetwork.consistent();

	//1-2-Demux mit nicht verbundene Inputs und Outputs (5/7)
	Network test12Demux = test::make12Demux();
	test12Demux.addInput("X");
	test12Demux.addOutput("Y");

	//Gate-Input nochmal verbinden (6/7)
	test12Demux.connectInput("E", "second_AND2", 1);

	//Gate-Output ohne Verbindung (7/7)
	test12Demux.addGate("noOutput", pgl::or2);
	test12Demux.connectInput("X", "noOutput", 2);

	return !test12Demux.consistent();;
}

/*!
 * \brief T 020: Testet das Speichern eines 4-Bit-Shift-Registers.
 *
 * \return true, wenn FileOutput::save()richtig funktioniert.
 */
bool testSaveNetwork(){
	return FileOutput::save(makeShiftregister(),makeShiftregister().name());
}

/*!
 * \brief T 021: Testet das Laden eines 4-Bit-Shift-Registers vom Save-File.
 *
 * \return true, wenn FileInput::load() richtig funktioniert (consistent).
 */
bool testLoadNetwork(){
	FileInput test;
	return test.load(makeShiftregister().name()).consistent();
}

} // namespace test

#endif /* TESTS_H_ */

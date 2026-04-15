/*
 * Testbed.cpp
 *
 *  Created on: Oct 13, 2024
 *      Author: Steven Atmodjo
 */

#include "Testbed.h"
#include <algorithm>
#include<unordered_set>

Testbed::Testbed(const Network &a_Network) :
		m_Network(a_Network)
{
	if (!a_Network.consistent())
	{
		std::cerr << "Uebergebene Network ist nicht Konsistent" << std::endl
				<< std::endl;
	}
}

bool Testbed::addConstantSource(const std::string &a_inputName,
		const Volt &a_Voltage)
{

	if (m_clockSources.count(a_inputName) > 0)
	{
		std::cerr << "Eine Rechtecksignalquelle mit diesem Name existiert schon"
				<< std::endl;
		return false;
	}

	else if (m_constantSources.count(a_inputName) > 0)
	{
		std::cerr << "Eine Konstantsignalquelle mit diesem Name existiert schon"
				<< std::endl;
		return false;
	}
	m_constantSources.insert(
			std::pair<std::string, Constant>(a_inputName, Constant(a_Voltage)));
	return true;
}

bool Testbed::addClockSource(const std::string &a_inputName,
		const Nanoseconds &a_period, const Nanoseconds &a_phase)
{

	if (m_clockSources.count(a_inputName) > 0)
	{
		std::cerr << "Eine Rechtecksignalquelle mit diesem Name existiert schon"
				<< std::endl;
		return false;
	}

	else if (m_constantSources.count(a_inputName) > 0)
	{
		std::cerr << "Eine Rechtecksignalquelle mit diesem Name existiert schon"
				<< std::endl;
		return false;
	}
	m_clockSources.insert(
			std::pair<std::string, Clock>(a_inputName,
					Clock(a_period, a_phase)));
	return true;
}

void Testbed::runTest(const Nanoseconds &a_duration)
{

	constexpr Nanoseconds MAX_DURATION = 10000;

	if (a_duration > MAX_DURATION)
	{
		std::cerr << "Simulation duration exceeds the allowed limit."
				<< std::endl;
		return;
	}

	const auto inputNames = m_Network.inputNames();
	const auto outputNames = m_Network.outputNames();
	const std::unordered_set<std::string> inputNameSet(inputNames.begin(),
			inputNames.end());

// Alle Vektoren von Inputs und Outputs werden zuerst entsprechend Dauer
// der Simulation angepasst.
	for (const auto &input : m_constantSources)
	{
		m_Inputs[input.first].resize(a_duration);

	}
	for (const auto &input : m_clockSources)
	{
		m_Inputs[input.first].resize(a_duration);
	}

	for (const auto &input : m_Network.inputNames())
	{
		m_Inputs[input].resize(a_duration);
	}

	for (const auto &output : m_Network.outputNames())
	{
		m_Outputs[output].resize(a_duration);
	}

	std::map<std::string, sgnl::Volt> inputDummy;

	for (sgnl::Nanoseconds t = 0; t < a_duration; t++)
	{
		inputDummy.clear();

		for (auto &constSource : m_constantSources)
		{
			if (inputNameSet.count(constSource.first))
			{
				constSource.second.simulationStep();
				m_Inputs[constSource.first][t] = constSource.second.output();
				inputDummy[constSource.first] = constSource.second.output();
			}
		}

		for (auto &clockSource : m_clockSources)
		{
			if (inputNameSet.count(clockSource.first))
			{
				clockSource.second.simulationStep();
				m_Inputs[clockSource.first][t] = clockSource.second.output();
				inputDummy[clockSource.first] = clockSource.second.output();
			}
		}


		const std::map<const std::string, const sgnl::Volt> dummy(
				inputDummy.begin(), inputDummy.end());

		// Update the network with the new inputs and simulate the step
		m_Network.simulationStep(dummy);

		std::map<std::string, Volt> currentOutputs = m_Network.outputs();
		for (const auto &output : currentOutputs)
		{
			if (m_Outputs.count(output.first) > 0)
			{
				m_Outputs[output.first].at(t) = output.second;
			}
		}
	}
	BMPPlot plot(m_Network.name());
	plot.setTimeTicks(a_duration / 10);

	for (auto &inputs : m_Inputs)
	{
		plot.add(inputs.first, inputs.second);
	}

	for (auto &outputs : m_Outputs)
	{
		plot.add(outputs.first, outputs.second);
	}

	plot.save();
}

/*! \file */

#include "FileOutput.h"

#include <iostream>
#include <fstream>
#include <ios>
#include<cmath>

bool FileOutput::save(const Network& a_network, const std::string& a_fileName)
{
    std::string path("Saves/");
    path += a_fileName + ".nw";
    std::ofstream file;
    file.open(path);
    if(!file.is_open())
    {
    	std::cerr << "Cannot open save file at \"" << path << "\"." << std::endl;
        return false;
    }

    file << "{\n";

    file << "    name:\n";
    file << makeNameBlock(a_network.name());

    file << "    propagationDelay:\n";
    file << makePropagationDelayBlock(a_network.propagationDelay_);

    file << "    inputs:\n";
    file << makeInputsBlock( a_network.inputNames());

    file << "    outputs:\n";
    file << makeOutputsBlock(a_network.outputNames());

    file << "    gates:\n";
    file << makeGatesBlock(a_network.gates_);

    file << "    connections:\n    {\n";
    int index = 0;
    for(std::map<Pin, std::vector<Pin> >::const_iterator it=a_network.gate2GateConnections_.begin(); it!=a_network.gate2GateConnections_.end();it++){
    	file << "        [" << std::to_string(index) << "]: \n";
    	file << makeGate2GateConnectionBlock(
    		it->first,it->second);
    	index++;
    }
    for(std::map<std::string,std::vector<Pin> >::const_iterator it=a_network.inputConnections_.begin(); it!=a_network.inputConnections_.end();it++){
    	file << "        [" << std::to_string(index) << "]: \n";
    	file << makeInputConnectionBlock(
			it->first,it->second);
    	index++;
    }
    for(std::map<std::string,Pin>::const_iterator it=a_network.outputConnections_.begin(); it!=a_network.outputConnections_.end();it++){
    	file << "        [" << std::to_string(index) << "]: \n";
    	file << makeOutputConnectionBlock(
    		it->first,it->second);
    	index++;
    }

	file << "    }\n";
    file << "}\n";

    file.close();
    return true;
}

std::string FileOutput::makeNameBlock(const std::string& a_name)
{
	std::string ret;
    ret += "    {\n";
    ret += "        " + a_name + "\n";
    ret += "    }\n";
    return ret;
}

std::string FileOutput::makePropagationDelayBlock(int a_propagationDelay)
{
	std::string ret;
    ret += "    {\n";
    ret += "        " + std::to_string(a_propagationDelay) + "\n";
    ret += "    }\n";
    return ret;
}

std::string FileOutput::makeInputsBlock(
    const std::vector<std::string>& a_inputNames)
{
	std::string ret;
    ret += "    {\n";
    for(int i=0; i<static_cast<int>(a_inputNames.size()); i++)
    {
        ret += "        " + a_inputNames[i] + "\n";
    }
    ret += "    }\n";
    return ret;
}

std::string FileOutput::makeOutputsBlock(
    const std::vector<std::string>& a_outputNames)
{
	std::string ret;
    ret += "    {\n";
    for(int i=0; i<static_cast<int>(a_outputNames.size()); i++)
    {
        ret += "        " + a_outputNames[i] + "\n";
    }
    ret += "    }\n";
    return ret;
}

std::string FileOutput::makeGatesBlock(
    const std::map<std::string, Gate>& a_gates)
{
	std::string ret;
    ret += "    {\n";
    int g = 0;
    for(std::map<std::string, Gate>::const_iterator
        it  = a_gates.begin();
        it != a_gates.end();
        it++)
    {
        ret += "        [" + std::to_string(g) + "]:\n";
        ret += "        {\n";
        ret += "            " + it->first + "\n";
        ret += "            " + it->second.logicName() + "\n";
        ret += "        }\n";
        g++;
    }
    ret += "    }\n";
    return ret;
}

std::string FileOutput::makeGate2GateConnectionBlock(
    const Pin& a_gateOutputPin,
    const std::vector<Pin>& a_gateInputPins)
{
	std::string ret;
    ret += "        {\n";
    ret += "            from:\n";
    ret += "            {\n";
    ret += "                gate\n";
    ret += "                " + a_gateOutputPin.gateName() + "\n";
    ret += "                " + std::to_string(a_gateOutputPin.idx()) + "\n";
    ret += "            }\n";
    ret += "            to:\n";
    ret += "            {\n";
    for(int i=0; i<static_cast<int>(a_gateInputPins.size()); i++)
    {
        ret += "                [" + std::to_string(i) + "]:\n";
        ret += "                {\n";
        ret += "                    gate\n";
        ret += "                    " + a_gateInputPins[i].gateName() + "\n";
        ret += "                    " + std::to_string(a_gateInputPins[i].idx()) + "\n";
        ret += "                }\n";
    }
    ret += "            }\n";
    ret += "        }\n";
    return ret;
}

std::string FileOutput::makeOutputConnectionBlock(
    const std::string& a_outputName,
    const Pin& a_gateOutputPin)
{
	std::string ret;
    ret += "        {\n";
    ret += "            from:\n";
    ret += "            {\n";
    ret += "                gate\n";
    ret += "                " + a_gateOutputPin.gateName() + "\n";
    ret += "                " + std::to_string(a_gateOutputPin.idx()) + "\n";
    ret += "            }\n";
    ret += "            to:\n";
    ret += "            {\n";
    ret += "                [0]:\n";
    ret += "                {\n";
    ret += "                    network-output\n";
    ret += "                    " + a_outputName + "\n";
    ret += "                }\n";
    ret += "            }\n";
    ret += "        }\n";
    return ret;
}

std::string FileOutput::makeInputConnectionBlock(
		const std::string& a_inputName,
		const std::vector<Pin>& a_gateInputPins)
{
	std::string ret;
	ret += "        {\n";
	ret += "            from:\n";
	ret += "            {\n";
	ret += "                network-input\n";
	ret += "                " + a_inputName + "\n";
	ret += "            }\n";
	ret += "            to:\n";
	ret += "            {\n";
	for(int i=0; i<static_cast<int>(a_gateInputPins.size()); i++)
	{
		ret += "                [" + std::to_string(i) + "]:\n";
		ret += "                {\n";
		ret += "                    gate\n";
		ret += "                    " + a_gateInputPins[i].gateName() + "\n";
		ret += "                    " + std::to_string(a_gateInputPins[i].idx()) + "\n";
		ret += "                }\n";
	}
	ret += "            }\n";
	ret += "        }\n";
	return ret;
}

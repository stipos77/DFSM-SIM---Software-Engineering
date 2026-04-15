/*! \file */

#ifndef GATELOGICS_H_
#define GATELOGICS_H_

#include "GateLogic.h"

//! Vordefinierte Gatelogiken (predefined gate logics)
/*! 
 * Definitionen und Implementierungen der vordefinierten
 * Gatelogiken. Diese legen Anzahl der Inputs und Outputs, Name sowie
 * boole'sche Übertragungsfunktion (outputsFor(...)) fest
 */
namespace pgl
{

/*! \class AND2
 *  \brief OUT0 = IN0 ^ IN1
 */
class AND2: public GateLogic
{
public:
	AND2() :
			GateLogic(2, 1, "AND2")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs, std::vector<bool> a_prevOutputs) const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		out[0] = a_inputs[0] && a_inputs[1];
		return out;
	}
};
extern AND2 and2; /*!< Vordefinierte Gatelogik */

/*! \class TFF
 *  \brief OUT0 = (!prevIN1^IN1) XOR prevOUT0
 */
class TFF: public GateLogic
{
public:
	TFF() :
			GateLogic(1, 1, "TFF")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs, std::vector<bool> a_prevOutputs) const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		if (!a_prevInputs[0] && a_inputs[0]) // Positive Flanke!
		{
			out[0] = !a_prevOutputs[0];  // Output toggelt
		}
		else
		{
			out[0] = a_prevOutputs[0];  // Vorherigen Output halten
		}
		return out;
	}
};
extern TFF tff; /*!< Vordefinierte Gatelogik */

/*! \class BUF1
 *  \brief OUT0 = IN0
 */
class BUF1: public GateLogic
{
public:
	BUF1() :
			GateLogic(1, 1, "BUF1")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs, std::vector<bool> a_prevOutputs) const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		out[0] = a_inputs[0];
		return out;
	}
};
extern BUF1 buf1; /*!< Vordefinierte Gatelogik */

/*! \class NOT1
 *  \brief OUT0 = ~IN0
 */
class NOT1: public GateLogic
{
public:
	NOT1() :
			GateLogic(1, 1, "NOT1")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs,
			std::vector<bool> a_prevOutputs)const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		out[0] = !a_inputs[0];
		return out;
	}
};
extern NOT1 not1; /**< Vordefinierte Gatelogik */

/*! \class OR2
 *  \brief OUT0 = IN0 v IN1
 */
class OR2: public GateLogic
{
public:
	OR2() :
			GateLogic(2, 1, "OR2")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs,
			std::vector<bool> a_prevOutputs)const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		out[0] = a_inputs[0] || a_inputs[1];
		return out;
	}
};
extern OR2 or2; /**< Vordefinierte Gatelogik */

/*! \class DFF
 *  \brief OUT0 = IN0 (bei pos.-Flanke Output setzen, sonst Output halten bis
 *  naechste pos.-Flanke)
 */
class DFF: public GateLogic
{
public:
	DFF() :
			GateLogic(2, 1, "DFF")
	{
	}

	std::vector<bool> const outputsFor(std::vector<bool> a_inputs,
			std::vector<bool> a_prevInputs,
			std::vector<bool> a_prevOutputs) const
	{
		assertDimensionsMatch(a_inputs, a_prevInputs, a_prevOutputs);
		std::vector<bool> out;
		out.resize(nOutputs_);
		if (!a_prevInputs[1] && a_inputs[1]) // Positive Flanke!
		{
			out[0] = a_inputs[0];
		}
		else
		{
			out[0] = a_prevOutputs[0];  // Vorherigen Output halten
		}
		return out;
	}
};
extern DFF dff; /**< Vordefinierte Gatelogik */

}  // namespace pgl

#endif /* GATELOGICS_H_ */

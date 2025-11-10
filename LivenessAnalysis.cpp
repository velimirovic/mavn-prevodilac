/* Autor: Marko Velimirović Datum: 4.6.2024. */
#include "LivenessAnalysis.h"
#include "IR.h"

/*Provera je l' ima varijabla*/
bool variableExists(Variable* variable, Variables variables) {
	for (Variables::iterator it = variables.begin(); it != variables.end(); it++)
	{
		if (variable->getName() == (*it)->getName() && (*it)->getType() == variable->getType())
		{
			return true;
		}
	}

	return false;
}

/*Analiza zivotnog veka*/
void livenessAnalysis(Instructions instructions)
{
	bool condition = true;
	int iteration = 0;

	while (condition) {
		condition = false;
		std::cout << "Iteration: " << iteration++ << std::endl;

		for (Instructions::reverse_iterator rit = instructions.rbegin(); rit != instructions.rend(); rit++)
		{

			Variables& out = (*rit)->getOut();
			Variables& in = (*rit)->getIn();
			Variables out2;
			Variables in2;

			/* out[n] ← U sUsucc[n]in[s]*/
			Instructions& successors = (*rit)->getSucc();
			for (Instructions::iterator s_it = successors.begin(); s_it != successors.end(); s_it++)
			{
				Variables& succIn = (*s_it)->getIn();
				out2.insert(out2.end(), succIn.begin(), succIn.end());
			}
			/*Sortiranje*/
			out2.sort();
			/*Brisanje duplikata*/
			out2.unique();

			/*in[n] ← use[n] U (out[n]-def[n])*/
			Variables& use = (*rit)->getUse();
			Variables& def = (*rit)->getDef();

			/*(out[n]-def[n])*/
			Variables outMinusDef;
			for (Variables::iterator varIt = out.begin(); varIt != out.end(); varIt++)
			{
				if (!variableExists(*varIt, def))
				{
					outMinusDef.push_back(*varIt);
				}
			}

			in2 = use;
			for (Variables::iterator oud_it = outMinusDef.begin(); oud_it != outMinusDef.end(); oud_it++)
			{
				in2.push_back((*oud_it));
			}
			in2.sort();
			in2.unique(); //aac => ac

			if (in2 != in || out2 != out) {
				condition = true;
			}
			/*Sortiranje liste*/
			in = in2;
			/*Brise duplikate elemenata*/
			out = out2;
		}
	}
}
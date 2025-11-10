/* Autor: Marko Velimirović Datum: 4.6.2024. */
#include "IR.h"

typedef vector<std::vector<int>> InterferenceMatrix;
typedef stack<Variable*> VariableStack;


/* Pravljenje grafika interferencije i vrsenje alokacije resursa*/
class InterferenceGraph
{
public:
	InterferenceGraph(Variables& vars);

	/* Pravi grafik od instrukcija */
	void buildInterferenceGraph(Instructions& instructions);

	/* Pravi stack od listi reg varijabli*/
	void buildVariableStack();

	/* Alocira prave resurse u varijable */
	bool resourceAllocation();

	/* Ispis */
	void printInterferenceMatrix();

	InterferenceMatrix im;
	VariableStack varStack;

private:

	/* Postavlja reg za varijablu koja odgovara uslovima */
	void applyRegToVariable(int varPos, Regs reg);

	/* registar varijabli */
	Variables& regVariables;
};

/* Autor: Marko Velimirović Datum: 4.6.2024. */
#include "InterferenceGraph.h"

#include "Constants.h"

using namespace std;

InterferenceGraph::InterferenceGraph(Variables& vars) : regVariables(vars) {}


/*Pravimo graf intergerencije*/
void InterferenceGraph::buildInterferenceGraph(Instructions& instructions)
{
	/*Matrica intergerencije (n x n registri varijabli)*/
	im.resize(regVariables.size());
	for (int i = 0; i < im.size(); ++i)
		im[i].resize(regVariables.size());

	// Pravljenje interferencije
	for (Instructions::iterator it = instructions.begin(); it != instructions.end(); it++)
	{
		// Lokalne varijable
		auto& defVars = (*it)->getDef(); 
		auto& outVars = (*it)->getOut();  

		for (Variables::iterator def_it = defVars.begin(); def_it != defVars.end(); def_it++)
		{
			for (Variables::iterator out_it = outVars.begin(); out_it != outVars.end(); out_it++)
			{
				//Provera da li je validan objekat, ako nema warninga
				int defPos = (*def_it)->getPosition();
				int outPos = (*out_it)->getPosition();

				// Ne mogu biti u interferenciji same sa sobom
				if (defPos != outPos)
				{
					im[defPos][outPos] = __INTERFERENCE__;
					im[outPos][defPos] = __INTERFERENCE__;
				}
				else
				{
					im[defPos][outPos] = __EMPTY__;
					im[outPos][defPos] = __EMPTY__;
				}
			}
		}
	}
}



/* Lista -> Stack registarskih varijabli*/
void InterferenceGraph::buildVariableStack()
{
	for (Variables::iterator it = regVariables.begin();
		it != regVariables.end();
		it++)
	{
		varStack.push(*it);
	}
}

/*Postavlja reg za varijablu koja odgovara uslovima*/
void InterferenceGraph::applyRegToVariable(int varPos, Regs reg)
{
	for (Variables::iterator it = regVariables.begin();
		it != regVariables.end();
		it++)
	{
		if ((*it)->getPosition() == varPos)
			(*it)->setAssigment(reg);
	}

}

/*Alocira prave registre u varijable naspram interferencije*/
bool InterferenceGraph::resourceAllocation()
{
	list<Regs> registers;      // Lista registera
	list<Variable*> colored;  // Obojeni registri

	/*Lista svih registara*/
	for (int i = 1; i <= __REG_NUMBER__; i++)
		registers.push_back((Regs)i);

	while (!varStack.empty())
	{
		Variable* pom = varStack.top();
		bool interference = false;

		//Provera interferencije
		for (auto it = colored.begin(); it != colored.end(); it++)
		{
			if (im[pom->getPosition()][(*it)->getPosition()] == __INTERFERENCE__)
				interference = true;
		}

		//Ako nema interferencije daje vrednost registra pom
		if (!interference)
		{
			if (registers.empty())
				return false;

			pom->setAssigment(registers.front());
		}
		else
		{
			//Ako ima interferencije uzmi novi registar i stavi u pom
			if (!registers.empty())
			{
				registers.pop_front();

				/*Ako nije dovoljno registara nemoguce je alocirati resurse*/
				if (registers.empty())
				{
					return false;
				}

				pom->setAssigment(registers.front());
			}
			else
			{
				return false;
			}
		}

		colored.push_back(pom);
		varStack.pop();
	}
	for (Variables::iterator it = colored.begin(); it != colored.end(); it++)
	{
		cout << (*it)->getName() << ": t" << (*it)->getAssignment() - 1 << endl;
	}

	return true;
}

/*Ispis*/
void InterferenceGraph::printInterferenceMatrix()
{
	cout << "  ";
	for (int i = 0; i < im.size(); ++i)
		cout << "r" << i << "  ";
	cout << endl;

	for (int i = 0; i < im.size(); ++i)
	{
		cout << "r" << i << " ";

		for (int j = 0; j < im[i].size(); ++j)
			cout << im[i][j] << "   ";

		cout << endl;
	}
}
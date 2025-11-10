
#include <iostream>
#include <exception>

#include "LexicalAnalysis.h"
#include "SyntaxAnalysis.h"
#include "LivenessAnalysis.h"
#include "InterferenceGraph.h"

using namespace std;


int main()
{
	try
	{
		string fileName = "C:/Users/velim/OneDrive/Desktop/MarkoVelimirovicRA63-2022/examples/simple.mavn";

		//**************** LEXICAL ANALYSIS *******************

		LexicalAnalysis lex;

		if (!lex.readInputFile(fileName))
			throw runtime_error("\nException! Failed to open input file!\n");

		lex.initialize();

		if (lex.Do())
		{
			cout << "Lexical analysis finished successfully!\n" << endl;
			lex.printTokens();
		}
		else
		{
			lex.printLexError();
			throw runtime_error("\nException! Lexical analysis failed!\n");
			return 1;
		}


		//************* SYNTAX ANALYSIS *******************
		cout << "--------------------------------------------------" << endl;
		cout << "Syntax analysis start:" << endl;


		Instructions instructions;

		SyntaxAnalysis syntax(lex, instructions);

		if (syntax.Do())
		{
			cout << "Syntax analysis finished successfully!\n" << endl;
		}
		else
		{
			throw runtime_error("Syntax analysis failed!\n");
			cout << "Syntax analysis failed!\n" << endl;
		}

		// ************* LIVENESS ANALYSIS *************


		livenessAnalysis(instructions);


		// *********** CREATE INTERFERENCE GRAPH *********

		InterferenceGraph ig(syntax.getRegVariables());
		ig.buildInterferenceGraph(instructions);
		ig.buildVariableStack();

		cout << "\nInterference matrix:" << endl;
		ig.printInterferenceMatrix();


		// ************ RESOURCE ALLOCATION ****************


		if (ig.resourceAllocation())
			cout << "Resource allocation successful!\n" << endl;
		else
			throw runtime_error("\nResource allocation failed!!\n");


		syntax.createMIPS();


	} catch (runtime_error e)
	{
		cout << e.what() << endl;
		return 1;
	}

	return 0;
}

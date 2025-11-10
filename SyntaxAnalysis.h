/* Autor: Marko Velimirović Datum: 4.6.2024. */
#include "LexicalAnalysis.h"
#include "Token.h"
#include "IR.h"
#include <vector>
#include <fstream>

/*Struktura za labele*/
struct Labels
{
	string name;
	int position;

	Labels(string& n, int pos) : name(n), position(pos) {}
};

class SyntaxAnalysis
{
public:
	SyntaxAnalysis(LexicalAnalysis& lex, Instructions& instruction);

	/*Metod koji vrsi sintaksnu analizu*/
	bool Do();

	/*pravi MIPS fajl*/
	void createMIPS();

	/*Vraca listu reg varijabli*/
	Variables& getRegVariables();


	void printAlocated();

private:
	/*Ispisuje gresku*/
	void printSyntaxError(Token token);

	/*Ispisuje token*/
	void printTokenInfo(Token token);

	/*Jede trenutni token, inace vraca error*/
	void eat(TokenType t);

	/*Vraca sledeci token iz liste*/
	Token getNextToken();

	/*Neterminalni simbol Q*/
	void Q();

	/*Neterminalni simbol S*/
	void S();

	/*Neterminalni simbol L*/
	void L();

	/*Neterminalni simbol E*/
	void E();

	/*Instance*/
	LexicalAnalysis& lexicalAnalysis;
	bool errorFound;
	TokenList::iterator tokenIterator;
	Token currentToken;

	/*Liste*/
	Instructions& instructions;
	Variables memoryVariables;
	Variables registerVariables;
	list<string> functionList;
	list<Labels> labelList;


	/*Pozicija instrukcija*/
	int findInstructionPosition(Variables vars);

	/*Popunjava memorijske varijable*/
	void fillMemoryVarList(Token& t1, Token& t2);

	/*Popunjava registarske varijable*/
	void fillRegisterVarList(Token& t);

	/*Popunjava instrukcije*/
	void fillFunctionList(string& name, int pos);

	/*Popunjava labele*/
	void fillLabelList(string& label, int pos);

	/*Brojac registara*/
	int registerCounter;

	/*Pozicija instrukcije*/
	int instructionPosition;

	/*Pravi instrukciju potrebnim parametrima*/
	void createInstruction(InstructionType type, vector<Token>& dst, vector<Token>& src);

	/*Popunjava listu sukcesora*/
	void fillSuccesors();

	/*Popunjava listu predecesora*/
	void fillPredecessor();

	/*Vraca poziciju registra*/
	int getRegPosition(const std::string& regName);

	/*Vraca ime registra*/
	string returnAssignedReg(string r);

	/*Da li je mem varijabla definisana*/
	bool isMemDefined(Token t);

	/*Da li je reg varijabla definisana*/
	bool isRegDefined(Token t);

};
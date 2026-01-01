#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "input.h"
#include "structure.h"
#include "class.h"

using namespace std;

// strucutre functions
void displayPeriodicTableS();
void displayPeriodicTableNumS();
void displayLowerNumS();
void findElementBYSymbolS();
void findeElementByNumberS();
void displayLowerS();
void displaySMenu();

// class functions 
void displayPeriodicTableC();
void displayPeriodicTableNumC();
void displayLowerNumC();
void findElementBYSymbolC();
void findElementByNumberC();
void displayLowerC();
void displayCMenu();


int main()
{
	system("cls"); 
	do
	{
		cout << "\n\tExam 2 CMPR 121 by Roberto Manra 11/5/2022";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\tA. Periodic Table of Elements(Class Implementation)";
		cout << "\n\tB. Periodic Table of Elements(Strucutre Implementation)";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\tX. Exit";
		cout << "\n\t" << string((60), char(205));

		switch (toupper(inputChar("\n\tChoice: ")))
		{
		case 'X': return 0;
		case 'A': displayCMenu(); break;
		case 'B': displaySMenu(); break;
		default: cout << "\t\tERROR - Invalid option. Please re-enter."; break;
		}
	} while (true);
}
// this function display the top part of the periodic table 
// using the symbols of the elements. 
void displayPeriodicTableC()
{
	system("cls");
	fstream inFile("CLASS.DAT", ios::in | ios::binary);

	for (int i = 0; i < 118; i++)
	{
		elementC e;

		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "";
		else if (i > 88 && i < 103)
			cout << "";
		else
			cout << "[" << setw(3) << right << e.getSymbol() << " ]";

		if (i == 57)
			cout << "  *   ";
		if (i == 88)
			cout << "  **  ";

		if (i == 0)
			cout << string(102, ' ');

		if (i == 3 || i == 11)
			cout << string(66, ' ');

		if (i == 20 || i == 38)
			cout << string(6, ' ');

		if (i == 1 || i == 9 || i == 17 || i == 35 || i == 53 || i == 85)
			cout << '\n';
	}
	cout << '\n';
	inFile.close();

	displayLowerC();
}
// this function display the top part of the periodic table 
// using the atomic numbers of the elements. 
void displayPeriodicTableNumC()
{
	system("cls");
	fstream inFile("CLASS.DAT", ios::in | ios::binary);

	for (int i = 0; i < 118; i++)
	{
		elementC e;

		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "";
		else if (i > 88 && i < 103)
			cout << "";
		else
			cout << "[" << setw(3) << right << e.getAtomicNumber() << " ]";

		if (i == 57)
			cout << "  *   ";
		if (i == 88)
			cout << "  **  ";

		if (i == 0)
			cout << string(102, ' ');

		if (i == 3 || i == 11)
			cout << string(66, ' ');

		if (i == 20 || i == 38)
			cout << string(6, ' ');

		if (i == 1 || i == 9 || i == 17 || i == 35 || i == 53 || i == 85)
			cout << '\n';
	}
	cout << '\n';
	inFile.close();

	displayLowerNumC();
}
// this function will display the lower part of the 
// periodic table using the atomic numbers 
void displayLowerNumC()
{
	fstream inFile("CLASS.DAT", ios::in | ios::binary);
	cout << "\n\t\t        ";

	for (int i = 0; i < 118; i++)
	{
		elementC e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "[" << setw(3) << right << e.getAtomicNumber() << " ]";
		else if (i > 88 && i < 103)
			cout << "[" << setw(3) << right << e.getAtomicNumber() << " ]";
		else
			cout << "";

		if (i == 70 || i == 102)
		{
			cout << "\n\t\t        ";
		}

	}
	inFile.close();
}
// this function will display the table of elements with
// symbols.
// It will also ask the user for a symbol and 
// display the elements information.
void findElementBYSymbolC()
{
	displayPeriodicTableC();
	char symbol[3];
	cout << "\n\tEnter the symbol: ";
	cin.getline(symbol, '\n');

	symbol[0] = toupper(symbol[0]);
	if (strlen(symbol) > 1)
		symbol[1] = tolower(symbol[1]);
	fstream inFile("ClASS.DAT", ios::in | ios::binary);

	bool found = false;

	for (int i = 0; i < 118; i++)
	{
		elementC e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));
		if (strcmp(e.getSymbol(), symbol) == 0)
		{
			cout << "\n\tSelected Element Information";
			cout << "\n\tSymbol: " << e.getSymbol();
			cout << "\n\tAtomic Number: " << e.getAtomicNumber();
			cout << "\n\tName: " << e.getName();
			cout << "\n\tAtomic Mass: " << e.getAtomicMass() << " u";
			cout << "\n\tState: " << Cstates[e.getState()];
			cout << "\n\tType: " << Ctypes[e.getType()];
			cout << "\n\tDiscoverers: " << e.getDiscoverers();
			cout << "\n\tYear Discovered: " << e.getDiscoveredYear();
			cout << "\n\n";

			found = true;
			break;
		}
	}
	if (!found)
		cout << "The symbol " << symbol << ", is not found.\n";

}
// this function will display the table of elements with
// atomic numbers in place for symbols.
// It will also ask the user for an atomic number and 
// display the elements information and ask if they want 
// to change any information. 
void findElementByNumberC()
{
	displayPeriodicTableNumC();
	fstream inFile("CLASS.DAT", ios::in | ios::out | ios::binary);
	PeriodTable p1;
	elementC e;
	inFile.read(reinterpret_cast<char*>(&p1), sizeof(p1));
	int num;
	bool found = false;
	num = inputInteger("\n\tEnter the Atomic Number that you are looking for: ", 0, 118);

	e = p1.getElement(num - 1);

	cout << "\n\tSelected Element Information";
	cout << "\n\tSymbol: " << e.getSymbol();
	cout << "\n\tAtomic Number: " << e.getAtomicNumber();
	cout << "\n\tName: " << e.getName();
	cout << "\n\tAtomic Mass: " << e.getAtomicMass() << " u";
	cout << "\n\tState: " << Cstates[e.getState()];
	cout << "\n\tType: " << Ctypes[e.getType()];
	cout << "\n\tDiscoverers: " << e.getDiscoverers();
	cout << "\n\tYear Discovered: " << e.getDiscoveredYear();
	cout << "\n\n";

	do
	{
		cout << "\n\t What information would you like to Change?";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\t\t1. Symbol";
		cout << "\n\t\t2. Atomic Number";
		cout << "\n\t\t3. Name";
		cout << "\n\t\t4. Atomic Mass";
		cout << "\n\t\t5. State";
		cout << "\n\t\t6. Type";
		cout << "\n\t\t7. Discoverers";
		cout << "\n\t\t8. Year Discovered";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\t\t9. Everything";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\t\t0. Return";
	    cout << "\n\t" << string((60), char(205));

		switch (inputInteger("\n\tChoice: ", 0, 9))
		{
		case 0: return; // return 
		case 1:// modify the symbol of the element 
		{
			char newSymbol[3];
			string newS;

			newS = inputString("\n\tEnter the New Symbol: ", true);
			strcpy_s(newSymbol, newS.c_str());
			newSymbol[0] = toupper(newSymbol[0]);
			if (strlen(newSymbol) > 1)
				newSymbol[1] = tolower(newSymbol[1]);
			e.setSymbol(newSymbol);
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Symbol Has been Saved!\n";
			return;
		}
		case 2: // modify the atomic number 
		{
			e.setAtomicNumber(inputInteger("\n\tEnter the new Atomic Number: ", true));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Atomic Number has been SAVED!\n";
			return;
		}
		case 3:// modify the name of the element 
		{
			char newName[25];
			string newN;
			newN = inputString("\tEnter the New Name: ", true);
			strcpy_s(newName, newN.c_str());
			e.setName(newName);
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Name Has been Saved!\n";
			return;
		}
		case 4: // modify the atomic mass
		{
			e.setAtomicMass(inputDouble("\n\tEnter the new Atomic Mass: ", true));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Atomic Mass has been SAVED!\n";
			return;
		}
		case 5:// modify the element state 
		{
			e.setState(inputInteger("\n\tEnter the new State (0 - 3): ", 0,3));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Atomic Mass has been SAVED!\n";
			return;
		}
		case 6: // modify the element type 
		{
			e.setType(inputInteger("\n\tEnter the new Type (0 - 10): ", true));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Type  has been SAVED!\n";
			return;
		}
		case 7: // modify the discoverers
		{
			char newDiscoverers[100];
			string newD;

			newD = inputString("\n\tEnter the New Discoverers: ", true);
			strcpy_s(newDiscoverers, newD.c_str());
			e.setDiscoverers(newDiscoverers);
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Discoverers Has been Saved!\n";
			return;
		}
		case 8: // modify the year discovered 
		{
			e.setDiscoveredYear(inputInteger("\n\tEnter the new Year Discovered: ", true));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Discovered Year has been SAVED!\n";
			return;
		}
		case 9: // modify all element information 
		{
			char newSymbol[3];
			string newS;
			char newName[25];
			string newN;
			char newDiscoverers[100];
			string newD;

			newS = inputString("\n\tEnter the New Symbol: ", true);
			strcpy_s(newSymbol, newS.c_str());
			newSymbol[0] = toupper(newSymbol[0]);
			if (strlen(newSymbol) > 1)
				newSymbol[1] = tolower(newSymbol[1]);
			e.setSymbol(newSymbol);
			e.setAtomicNumber(inputInteger("\tEnter the new Atomic Number: ", true));
			newN = inputString("\tEnter the New Name: ", true);
			strcpy_s(newName, newN.c_str());
			e.setName(newName);
			e.setAtomicMass(inputDouble("\tEnter the new Atomic Mass: ", true));
			e.setState(inputInteger("\tEnter the new State (0 - 3): ", 0, 3));
			e.setType(inputInteger("\tEnter the new Type (0 - 11): ", 0, 10));
			newD = inputString("\tEnter the New Discoverers: ", true);
			strcpy_s(newDiscoverers, newD.c_str());
			e.setDiscoverers(newDiscoverers);
			e.setDiscoveredYear(inputInteger("\tEnter the new Year Discovered: ", true));
			p1.setElement(e, (num - 1));
			inFile.clear();
			inFile.seekp((num - 1) * sizeof(e), ios::beg);
			inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
			inFile.close();
			cout << "\n\tThe New Information has been SAVED!\n";
			return;
			}
		default: cout << "\t\tERROR - Invalid option. Please re-enter."; break;
		}
	
	}while (true);
	
	if (!found)
		cout << "There is no element with the atomic number " << num << ". ";

	inFile.close();
	
} 
// this function will display the lower part of the 
// periodic table using symbols 
void displayLowerC()
{
	fstream inFile("CLASS.DAT", ios::in | ios::binary);
	cout << "\n\t\t        ";

	for (int i = 0; i < 118; i++)
	{
		elementC e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "[" << setw(3) << right << e.getSymbol() << " ]";
		else if (i > 88 && i < 103)
			cout << "[" << setw(3) << right << e.getSymbol() << " ]";
		else
			cout << "";

		if (i == 70 || i == 102)
		{
			cout << "\n\t\t        ";
		}

	}
	inFile.close();
}
// this function will display a menu with a number of options 
void displayCMenu()
{
	do
	{
		cout << "\n\tPeriodic Table of Elements(Classs Implementation)";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\t1. Read CLASS.DAT and display the Periodic Table of Elements";
		cout << "\n\t2. Search for an element by its symbol";
		cout << "\n\t3. Search for an element but is atomic number and modify its information ";
		cout << "\n\t0. Return to main menu";
		cout << "\n\t" << string((60), char(205));

		switch (inputInteger("\n\tOption:", 0, 3))
		{
		case 0: return;
		case 1: displayPeriodicTableC(); break;
		case 2: findElementBYSymbolC(); break;
		case 3: findElementByNumberC(); break;
		default: cout << "\t\tERROR - Invalid option. Please re-enter."; break;
		}
	} while (true);
}


// Structure fucntions
void displaySMenu()
{
	do
	{
		cout << "\n\tPeriodic Table of Elements(Strucutre Implementation)";
		cout << "\n\t" << string((60), char(205));
		cout << "\n\t1. Read STRUCT.DAT and display the Periodic Table of Elements.";
		cout << "\n\t2. Search for an element by its symbol.";
		cout << "\n\t3. Search for an element by its atomic number and modify its information";
		cout << "\n\t0. Return to main menu";
		cout << "\n\t" << string((60), char(205));

		switch (inputInteger("\n\tOption:", 0, 3))
		{
		case 0: return;
		case 1: displayPeriodicTableS(); break;
		case 2: findElementBYSymbolS(); break;
		case 3: findeElementByNumberS(); break;
		default: cout << "\t\tERROR - Invalid option. Please re-enter."; break;
		}
	} while (true);

}

void displayPeriodicTableS()
{
	system("cls");
	fstream inFile("STRUCT.DAT", ios::in | ios::binary);

	for (int i = 0; i < 118; i++)
	{
		elementS e;

		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "";
		else if (i > 88 && i < 103)
			cout << "";
		else
			cout << "[" << setw(3) << right << e.symbol << " ]";

		if (i == 57)
			cout << "  *   ";
		if (i == 88)
			cout << "  **  ";

		if (i == 0)
			cout << string(102, ' ');

		if (i == 3 || i == 11)
			cout << string(66, ' ');

		if (i == 20 || i == 38)
			cout << string(6, ' ');

		if (i == 1 || i == 9 || i == 17 || i == 35 || i == 53 || i == 85)
			cout << '\n';
	}
	cout << '\n';

	inFile.close();

	displayLowerS();
}
// this function will display the lower part of the
// periodic table using symbols 
void displayLowerS()
{
	fstream inFile("STRUCT.DAT", ios::in | ios::binary);
	cout << "\n\t\t        ";

	for (int i = 0; i < 118; i++)
	{
		elementS e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "[" << setw(3) << right << e.symbol << " ]";
		else if (i > 88 && i < 103)
			cout << "[" << setw(3) << right << e.symbol << " ]";
		else
			cout << "";

		if (i == 70 || i == 102)
		{
			cout << "\n\t\t        ";
		}

	}
	inFile.close();
}
// this function will display the table of elements with
// symbols.
// It will also ask the user for a symbol and 
// display the elements information.
void findElementBYSymbolS()
{
	system("cls");

	displayPeriodicTableS();

	char symbol[3];
	cout << "\n\tEnter the symbol: "; 
	cin.getline(symbol, '\n');

	symbol[0] = toupper(symbol[0]);
	if (strlen(symbol) > 1)
		symbol[1] = tolower(symbol[1]);
	fstream inFile("STRUCT.DAT", ios::in | ios::binary);

	bool found = false;
	
	for (int i = 0; i < 118; i++)
	{
		elementS e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));
		if (strcmp(e.symbol, symbol) == 0)
		{
			cout << "\n\tSelected Element Information";
			cout << "\n\tSymbol: " << e.symbol;
			cout << "\n\tAtomic Number: " << e.atomicNumber;
			cout << "\n\tName: " << e.name;
			cout << "\n\tAtomic Mass: " << e.atomicMass << " u";
			cout << "\n\tState: " << states[e.state];
			cout << "\n\tType: " << types[e.type];
			cout << "\n\tDiscoverers: " << e.discoverers;
			cout << "\n\tYear Discovered: " << e.discoveredYear;
			cout << "\n\n";

			found = true;
			break;
		}
	}
	if (!found)
		cout << "The symbol " << symbol << ", is not found.\n";
}
// this function display the top part of the periodic table 
// using the atomic numbers of the elements. 
void displayPeriodicTableNumS()
{
	system("cls");
	fstream inFile("STRUCT.DAT", ios::in | ios::binary);

	for (int i = 0; i < 118; i++)
	{
		elementS e;

		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "";
		else if (i > 88 && i < 103)
			cout << "";
		else
			cout << "[" << setw(3) << right << e.atomicNumber << " ]";

		if (i == 57)
			cout << "  *   ";
		if (i == 88)
			cout << "  **  ";

		if (i == 0)
			cout << string(102, ' ');

		if (i == 3 || i == 11)
			cout << string(66, ' ');

		if (i == 20 || i == 38)
			cout << string(6, ' ');

		if (i == 1 || i == 9 || i == 17 || i == 35 || i == 53 || i == 85)
			cout << '\n';
	}
	cout << '\n';

	inFile.close();

	displayLowerNumS();
}
// this function will display the lower part of the 
// periodic table using the atomic numbers 
void displayLowerNumS()
{
	fstream inFile("STRUCT.DAT", ios::in | ios::binary);
	cout << "\n\t\t  ";

	for (int i = 0; i < 118; i++)
	{
		elementS e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));

		if (i > 56 && i < 71)
			cout << "[" << setw(3) << right << e.atomicNumber << " ]";
		else if (i > 88 && i < 103)
			cout << "[" << setw(3) << right << e.atomicNumber << " ]";
		else
			cout << "";

		if (i == 70 || i == 102)
		{
			cout << "\n\t\t  ";
		}

	}
	inFile.close();
}
// this function will display the table of elements with
// atomic numbers in place for symbols.
// It will also ask the user for an atomic number and 
// display the elements information and ask if they want 
// to change any information. 
void findeElementByNumberS()
{
	system("cls");
	displayPeriodicTableNumS();
	fstream inFile("STRUCT.DAT", ios::in | ios::out | ios::binary);

	int num;
	bool found = false;
	num = inputInteger("\n\tEnter the Atomic Number that you are looking for: ", 0, 118);

	for (int i = 0; i < 118; i++)
	{
		elementS e;
		inFile.read(reinterpret_cast<char*>(&e), sizeof(e));
		if (num == e.atomicNumber)
		{
			cout << "\n\tSelected Element Information";
			cout << "\n\tSymbol: " << e.symbol;
			cout << "\n\tAtomic Number: " << e.atomicNumber;
			cout << "\n\tName: " << e.name;
			cout << "\n\tAtomic Mass: " << e.atomicMass << " u";
			cout << "\n\tState: " << states[e.state];
			cout << "\n\tType: " << types[e.type];
			cout << "\n\tDiscoverers: " << e.discoverers;
			cout << "\n\tYear Discovered: " << e.discoveredYear;

			do
			{
				cout << "\n\t What information would you like to Change?";
				cout << "\n\t" << string((60), char(205));
				cout << "\n\t\t1. Symbol";
				cout << "\n\t\t2. Atomic Number";
				cout << "\n\t\t3. Name";
				cout << "\n\t\t4. Atomic Mass";
				cout << "\n\t\t5. State";
				cout << "\n\t\t6. Type";
				cout << "\n\t\t7. Discoverers";
				cout << "\n\t\t8. Year Discovered";
				cout << "\n\t" << string((60), char(205));
				cout << "\n\t\t9. Everything";
				cout << "\n\t" << string((60), char(205));
				cout << "\n\t\t0. Return";
				cout << "\n\t" << string((60), char(205));


				switch (inputInteger("\n\tOption:", 0, 9))
				{
				case 0: return; // return 
				case 1: // modify the symbol of the element 
				{
					cout << "\n\tEnter the New Symbol: ";
					cin.getline(e.symbol, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Symbol Has been Saved!\n";
					return;
				}
				case 2: // modify the atomic number 
				{
					e.atomicNumber = inputInteger("\n\tEnter the New Atomic Number: ", true);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Atomic Number has been SAVED!\n";
					return;
				}
				case 3: // modify the name of the element 
				{
					cout << "\n\tEnter the New Name:";
					cin.getline(e.name, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Name has been SAVED!\n";
					return;
				}
				case 4: // modify the atomic mass
				{
					e.atomicMass = inputDouble("\n\tEnter the New Atomic Mass: ", true);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Atomic Mass has been SAVED!\n";
					return;
				}
				case 5: // modify the element state 
				{
					e.state = inputInteger("\n\tEnter the New State (0 - 3): ", 0,3);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New State has been SAVED!\n";
					return;
				}
				case 6: // modify the element type 
				{
					e.type = inputInteger("\n\tEnter the New Type (0 - 10): ", 0, 10);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Type has been SAVED!\n";
					return;
				}
				case 7: // modify the discoverers
				{
					cout << "\n\tEnter the New Discoverers: ";
					cin.getline(e.discoverers, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Discoverers Has been Saved!\n";
					return;
				}
				case 8: // modify the year discovered 
				{
					e.discoveredYear = inputInteger("\n\tEnter the New Discovered Year: ", true);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Discovered Year has been SAVED!\n";
					return;
				}
				case 9: // modify all element information 
				{
					cout << "\n\tEnter the New Symbol: ";
					cin.getline(e.symbol, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					e.atomicNumber = inputInteger("\n\tEnter the New Atomic Number: ", true);
					cout << "\n\tEnter the New Name:";
					cin.getline(e.name, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					e.atomicMass = inputDouble("\n\tEnter the New Atomic Mass: ", true);
					e.state = inputInteger("\n\tEnter the New State (0 - 3): ", 0, 3);
					e.type = inputInteger("\n\tEnter the New Type (0 - 10): ", 0, 10);
					cout << "\n\tEnter the New Discoverers: ";
					cin.getline(e.discoverers, '\n');
					cin.clear();
					cin.ignore(999, '\n');
					e.discoveredYear = inputInteger("\n\tEnter the New Discovered Year: ", true);
					inFile.clear();
					inFile.seekp((num - 1) * sizeof(e), ios::beg);
					inFile.write(reinterpret_cast<char*>(&e), sizeof(e));
					inFile.close();
					cout << "\n\tThe New Information has been SAVED!\n";
					return;
				}
				default: cout << "\t\tERROR - Invalid option. Please re-enter."; break;
				}
			} while (true);
		}
	}
	if (!found)
		cout << "There is no element with the atomic number " << num << ". ";
	inFile.close();
}
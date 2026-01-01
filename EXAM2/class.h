#pragma once
#include <iostream>
#include <fstream>
using namespace std;

const string Cstates[4] = { "unknown", "solid" , "liquid", "gas" };
const string Ctypes[11] = { "unknown", "Actinide", "Alkali Metal", "Alkaline Earth Metal", "Halogen", "Lanthanide", "Metalloid", "Noble Gas", "Reactive Nonmetal", "Post-Transition Metal",  "Transition Metal" };

class elementC
{
private:

	int atomicNumber;
	char name[25];
	char symbol[3];
	double atomicMass;
	int state;
	int type;
	char discoverers[100];
	int discoveredYear;
public:
	//implement constructor(s), mutators, and accessors
	elementC()
	{
		atomicNumber = 0;
		strcpy_s(name, "Unknown");
		strcpy_s(symbol, "??");
		atomicMass = 0.0;
		state = 0;
		type = 0;
		strcpy_s(discoverers, "Unknown");
		discoveredYear = 0;
	}
	int getAtomicNumber() const
	{
		return atomicNumber;
	}
	void setAtomicNumber(int newAtomicNumber)
	{
		atomicNumber = newAtomicNumber;
	}
	const char* getName() const
	{
		return name;
	}
	void setName(char* newName)
	{
		strcpy_s(name, newName);
	}
	const char* getSymbol() const
	{
		return symbol;
	}
	void setSymbol(char* newSymbol)
	{
		strcpy_s(symbol, newSymbol);
	}
	const char* getDiscoverers() const
	{
		return discoverers;
	}
	void setDiscoverers(char* newDiscoverers)
	{
		strcpy_s(discoverers, newDiscoverers);
	}
	double getAtomicMass() const
	{
		return atomicMass;
	}
	void setAtomicMass(double newAtomicMass)
	{
		atomicMass = newAtomicMass;
	}
	int getState() const
	{
		return state;
	}
	void setState(int newState)
	{
		state = newState;
	}
	int getType() const
	{
		return type;
	}
	void setType(int newType)
	{
		type = newType;
	}
	int getDiscoveredYear() const
	{
		return discoveredYear;
	}
	void setDiscoveredYear(int newDiscoveredYear)
	{
		discoveredYear = newDiscoveredYear;
	}
	
	const elementC operator=(const elementC& right)
	{
		atomicNumber = right.getAtomicNumber();
		strcpy_s(name, right.getName());
		strcpy_s(symbol, right.getSymbol());
		strcpy_s(discoverers, right.getDiscoverers());
		atomicMass = right.getAtomicMass();
		state = right.getState();
		type = right.getType();
		discoveredYear = right.getDiscoveredYear();
		return *this;
	}

};


class PeriodTable
{
private:
	elementC list[118];
public:
	//implement constructor(s), mutators, and accessors
	PeriodTable()
	{
		for (int i = 0; i < 118; i++)
			list[i].setAtomicNumber(i + 1);
	}
	elementC getElement(int i)
	{	
		return list[i];
	}
	void setElement(elementC e, int i)
	{
		list[i] = e;
	}
};


void initializeClassFile()
{
	string fileName = "CLASS.DAT";

	fstream file;
	file.open(fileName, ios::out | ios::binary);

	PeriodTable pt;

	//write the item to binary file
	file.write(reinterpret_cast<char*>(&pt), sizeof(pt));

	file.close();

	cout << "\n CLASS.DAT has been created.\n";
}
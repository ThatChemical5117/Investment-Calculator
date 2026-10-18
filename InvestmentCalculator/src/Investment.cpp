#include "Investment.h"
#include "Display.h"
#include "Inputs.h"

#include <iostream>

// Construct the object by prompting the user for 
// inputs
Investment::Investment(){
	fillData();
}

// fill the tables with data from the user 
void Investment::fillData()
{
	// print the opening header
	Display::printHeader(44, "Data Input");
	std::cout << "\n";
	
	// Use the Inputs class to get the required information from the user,
	// prompts are included with the function call
	double initialInvestment = Inputs::getUserInput<double>("Initial Investment Amount: ");
	double monthlyDeposit = Inputs::getUserInput<double>("Monthly Deposit: ");
	int interest = Inputs::getUserInput<int>("Annual Interest: ");
	int years = Inputs::getUserInput<int>("Number of Years: ");

	// we wait for the key press and do nothing with it
	Inputs::awaitKeyPress("Press Any Key to Continue . . . ");
	std::cout << std::endl;

	// fill the tables with the data
 	initializeTables(initialInvestment, monthlyDeposit, interest, years);
};

// fill the tables with provided values
void Investment::initializeTables(double initialInvestment, double monthlyDeposit, int interest, int years)
{
	// When the table is constructed the investments are calculated
	m_withOutDeposit = InterestTable(initialInvestment, 0, interest, years);
	m_withDeposit = InterestTable(initialInvestment, monthlyDeposit, interest, years);
};

// Display tables for year over year growth
void Investment::displayTables()
{
	// Print out the tables, formatted with headers, and titles
	Display::printTable(m_withOutDeposit, "Balance and Interest Without Additional Monthly Deposits");
	std::cout << std::endl;
	Display::printTable(m_withDeposit, "Balance and Interest With Additional Monthly Deposits");
	std::cout << std::endl;
};

// prompt for user input and validate it
// resulting value is handled outside the function
bool Investment::makeChanges()
{
	std::string userChoice = Inputs::getUserInput<std::string>("Would you like to make changes to your investment (y/n): ");
	std::cout << std::endl;
	return ( userChoice == "y" || userChoice == "Y" );
};

// make changes to the data within the Interest Tables
void Investment::changeData()
{
	// Variables to hold user inputs for data changes
	int userInt;
	double userDouble;

	// Prompt for a user choice from the list provided
	Display::userChoiceMenu({"Change Initial Investment Amount", "Change Monthly Deposit", "Change Annual Interest", "Change Number of Years", "Change All"});
	std::cout << std::endl;

	// Prompt for user input
	int userOption = Inputs::getUserInput<unsigned int>("Enter Option ( 1 - 5): ");

	// we make sure that the input is within range,
	// re-prompt user if not
	while ( userOption < 1 || userOption > 5)
	{
		std::cout << "Invalid Input\n"<< "Please enter a number from 1 to 5" << std::endl;
		userOption = Inputs::getUserInput<int>("Enter Option (1 - 5): " ); 
	}

	// Main decision tree
	// Makes a choice based on the user option
	switch (userOption)
	{
		case 1: // Get new initial investment
			userDouble = Inputs::getUserInput<double>("Enter new Initial Investment Amount: ");
			m_withDeposit.setInitalInvestment(userDouble);
			m_withOutDeposit.setInitalInvestment(userDouble);
			
			break;
		case 2: // Get new monthly deposit
			userDouble = Inputs::getUserInput<double>("Enter new Monthly Deposit: ");
			m_withDeposit.setMonthlyDeposit(userDouble);
			// Note that the table without deposits doesn't need to be reset

			break;
		case 3: // get new annual interest
			userInt = static_cast<unsigned int>(Inputs::getUserInput<double>("Enter new Annual Interest: "));
			m_withDeposit.setAnnualInterest(userInt);
			m_withOutDeposit.setAnnualInterest(userInt);
			break;
		case 4: // get new number of years
			userInt = static_cast<unsigned int>(Inputs::getUserInput<double>("Enter new Number of Years: "));
			m_withOutDeposit.setNumYears(userInt);
			m_withDeposit.setNumYears(userInt);
			break;
		case 5: // Just re-prompt for every thing
			fillData();	
			break;
	}

	// We don't need to handle any cases when the data has not changed
	// The Interest table class does this on it's own
	m_withOutDeposit.calculateInvestment();
	m_withDeposit.calculateInvestment();
};

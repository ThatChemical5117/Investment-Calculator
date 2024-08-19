#include "Investment.h"
#include "Display.h"
#include "Inputs.h"

#include <iostream>

// Default constructor
Investment::Investment(){}

// fill the tables with data from the user 
void Investment::fillData()
{
	// print the opening header
	Display::printHeader(44, "Data Input");
	std::cout << "\n";
	
	// Use the Inputs class to get the required information from the user,
	// prompts are included with the function call
	double amount = Inputs::getUserNum("Initial Investment Amount: ");
	double deposit = Inputs::getUserNum("Monthly Deposit: ");
	int interest = static_cast<int>(Inputs::getUserNum("Annual Interest: "));
	int years = static_cast<int>(Inputs::getUserNum("Number of Years: "));

	// we wait for the key press and do nothing with it
	Inputs::awaitKeyPres("Press Any Key to Continue . . . ");
	std::cout << std::endl;

	// fill the tables with the data
 	initializeTables(amount, deposit, interest, years);
};

// fill the tables with provided values
void Investment::initializeTables(double t_amount, double t_deposit, int t_interest, int t_years)
{
	// fill tables in with data
	m_withOutDeposit.setInitalInvestment(t_amount);
	m_withOutDeposit.setAnnualInterest(t_interest);
	m_withOutDeposit.setNumYears(t_years);

	m_withDeposit.setInitalInvestment(t_amount);
	m_withDeposit.setMonthlyDeposit(t_deposit);
	m_withDeposit.setAnnualInterest(t_interest);
	m_withDeposit.setNumYears(t_years);

	// calculate investment
	m_withDeposit.reCalculateInvestment();
	m_withOutDeposit.reCalculateInvestment();
};

// Display tables for year over year growth
void Investment::displayTables()
{
	// Generate the Balance table with Interest Table objects
	std::vector<BalanceTableRow> balanceTableDeposit = m_withDeposit.generateBalanceTable();	
	std::vector<BalanceTableRow> balanceTable = m_withOutDeposit.generateBalanceTable();

	// Print out the tables, formatted with headers, and titles
	Display::printTable(balanceTable, m_withOutDeposit, "Balance and Interest Without Additional Monthly Deposits");
	std::cout << std::endl;
	Display::printTable(balanceTableDeposit, m_withDeposit, "Balance and Interest With Additional Monthly Deposits");
	std::cout << std::endl;
};

// prompt for user input and validate it
// resulting value is handled outside the function
bool Investment::makeChanges()
{
	std::string userChoice = Inputs::getUserInput("Would you like to make changes to your investment (y/n): ");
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
	int userOption = static_cast<int>(Inputs::getUserNum("Enter Option ( 1 - 5): "));

	// we make sure that the input is within range,
	// re-prompt user if not
	while ( userOption < 1 || userOption > 5)
	{
		std::cout << "Invalid Input\n"<< "Please enter a number from 1 to 5" << std::endl;
		userOption = static_cast<int>(Inputs::getUserNum("Enter Option (1 -5): "));
	}

	// Main decision tree
	// Makes a choice based on the user option
	switch (userOption)
	{
		case 1: // Get new initial investment
			userDouble = Inputs::getUserNum("Enter new Initial Investment Amount: ");
			m_withDeposit.setInitalInvestment(userDouble);
			m_withOutDeposit.setInitalInvestment(userDouble);
			
			break;
		case 2: // Get new monthly deposit
			userDouble = Inputs::getUserNum("Enter new Monthly Deposit: ");
			m_withDeposit.setMonthlyDeposit(userDouble);

			break;
		case 3: // get new annual interest
			userInt = static_cast<int>(Inputs::getUserNum("Enter new Annual Interest: "));
			m_withDeposit.setAnnualInterest(userInt);
			m_withOutDeposit.setAnnualInterest(userInt);
			break;
		case 4: // get new number of years
			userInt = static_cast<int>(Inputs::getUserNum("Enter new Number of Years: "));
			m_withOutDeposit.setNumYears(userInt);
			m_withDeposit.setNumYears(userInt);
			break;
		case 5: // Just re-prompt for every thing
			fillData();	
			break;
	}

	// We don't need to handle any cases when the data has not changed
	// The Interest table class does this on it's own
	m_withOutDeposit.reCalculateInvestment();
	m_withDeposit.reCalculateInvestment();
};

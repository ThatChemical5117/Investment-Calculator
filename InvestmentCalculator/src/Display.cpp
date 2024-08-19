#include "Display.h"
#include "cmath"
#include <iomanip>
#include <iostream>

// Prints a character n amount of times
void Display::printRepeatingChar(const std::string t_character, int t_repeat)
{
	for (int i = 0; i < t_repeat; ++i)
	{
		std::cout << t_character;
	}
};

// prints the header with a specified width and text
void Display::printHeader(int t_headerWidth, std::string t_text)
{
	int padding = (t_headerWidth - t_text.length()) / 2;
	printRepeatingChar("*", t_headerWidth);	
	std::cout << "\n";

	printRepeatingChar("*", padding);
	std::cout << t_text;
	printRepeatingChar("*", padding);
};


// Prints out a menu based on a vector with strings
// Prints a new option out on every line
void Display::userChoiceMenu(const std::vector<std::string>& t_menuChoices)
{
	for ( unsigned int i = 0; i < t_menuChoices.size(); ++i)
	{
		std::cout << ( i + 1) << ") " << t_menuChoices.at(i) << std::endl;
	}
}

// print out a formatted table
void Display::printTable(std::vector<BalanceTableRow>& t_tableToPrint, const InterestTable& t_tableInfo, std::string t_tableTitle)
{
	// Table title
	const int TABLE_WIDTH = 74;
	printRepeatingChar(" ", (TABLE_WIDTH - t_tableTitle.length()) / 2);
	std::cout << t_tableTitle;
	printRepeatingChar(" ", (TABLE_WIDTH - t_tableTitle.length()) / 2);
	std::cout << std::endl;

	printRepeatingChar("=", TABLE_WIDTH);
	std::cout << std::endl;

	// Table info
	printCell((TABLE_WIDTH ) / 3, t_tableInfo.getInitalInvestment(), "Investment: $");
	printCell((TABLE_WIDTH ) / 3, t_tableInfo.getMonthlyDeposit(), "Deposit: $");
	printCell((TABLE_WIDTH ) / 3, t_tableInfo.getAnnualInterest(), "Interest: %");

	std::cout << std::endl;

	printRepeatingChar("=", TABLE_WIDTH);
	std::cout << std::endl;

	// Table header
	printCell(5,"Year");
	printCell(34, "Year End Balance");
	printCell(35, "Year End Earned Interest");
	std::cout << std::endl;
	printRepeatingChar("-", TABLE_WIDTH);
	std::cout << std::endl;

	// Table rows
	for (unsigned int i = 0; i < t_tableToPrint.size(); ++i)
	{
		// print each individual cell with the proper data
		// Data is from the Interest table class
		printCell(5, i + 1);
		printCell(34, t_tableToPrint.at(i).yearEndBalance, "$");
		printCell(35, t_tableToPrint.at(i).yearEndInterest, "$");

		std::cout << std::endl;
	}
		
};

// These are the printCell functions and each overload for different data type options
void Display::printCell(int t_maxWidth, const std::string& t_cellData)
{
	printRepeatingChar(" ", t_maxWidth - t_cellData.length());
	std::cout << t_cellData;
}

void Display::printCell(int t_maxWidth, int t_cellData, std::string t_prefix)
{
	std::string cellDataString = std::to_string(t_cellData);
	printRepeatingChar(" ", t_maxWidth - (cellDataString.length() + t_prefix.length()));
	std::cout << t_prefix << t_cellData;
}

void Display::printCell(int t_maxWidth, double t_cellData, std::string t_prefix)
{
	std::string cellDataString = std::to_string(static_cast<int>(t_cellData));
	printRepeatingChar(" ", t_maxWidth - ( cellDataString.length() + (3 + t_prefix.length())));
	std::cout << t_prefix << std::setprecision(2) << std::fixed << t_cellData;
}

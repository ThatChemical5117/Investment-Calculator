#include "Inputs.h"
#include <iostream>

// A template function used to retrieve doubles and integers
// from the user
double Inputs::getUserNum(std::string message)
{
	// Temp storing var
	std::string userString;

	// print provided message
	std::cout << message;

	// get value from user
	std::cin >> userString;


	// remove first char if not a number
	// this is used if the user enters values like $100.00
	if (!std::isdigit(userString.at(0)))
		userString.erase(0, 1);
	
	// return string as a double
	// if we want an integer, it will be cast as one
	// outside the function
	return std::stod(userString);
}

// A string version of the function above
std::string Inputs::getUserInput(std::string message)
{
	std::string userInput;

	std::cout << message;
	std::cin >> userInput;
	return userInput;
}

// ignores the user input
void Inputs::awaitKeyPres(std::string message)
{
	std::cout << message;

	std::string keypress;
	std::cin >> keypress;
};



#include "Inputs.h"
#include <iostream>


// Custom error type
IncorrectTemplateUsage::IncorrectTemplateUsage(const char* message)
	:message { message }
{}

// Custom what implementation 
const char* IncorrectTemplateUsage::what() const noexcept
{
	return message;
}

// Template
template <typename T>
T Inputs::getUserInput(const char* message)
{
	throw IncorrectTemplateUsage("Only use for double, int, and strings");
};


template <>
double Inputs::getUserInput(const char* message)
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
template <>
std::string Inputs::getUserInput(const char* message)
{
	std::string userInput;

	std::cout << message;
	std::cin >> userInput;
	return userInput;
}

// ignores the user input
void Inputs::awaitKeyPress(const char* message)
{
	std::cin.get();
};

template <>
int Inputs::getUserInput(const char* message)
{
	return static_cast<int>(Inputs::getUserInput<double>(message));
}

template <>
unsigned int Inputs::getUserInput(const char* message)
{
	return static_cast<unsigned int>(Inputs::getUserInput<double>(message));	
}


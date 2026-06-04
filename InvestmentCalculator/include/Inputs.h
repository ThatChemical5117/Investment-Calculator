#ifndef INVESTMENTCALCULATOR_INPUTS_H_
#define INVESTMENTCALCULATOR_INPUTS_H_

#include <exception>


class IncorrectTemplateUsage: public std::exception
{
private:
	const char* message;

public:
	IncorrectTemplateUsage(const char* message);
	const char* what() const noexcept override;
};

// Provides methods for validating user input
// and obtaining different types
class Inputs
{
public:

	// Template function get user input
	template <typename T>
	static T getUserInput(const char* message);

	std::exception e;
	// wait for key press
	static void awaitKeyPress(const char* message);

};
#endif

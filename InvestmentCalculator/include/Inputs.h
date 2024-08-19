#ifndef INVESTMENTCALCULATOR_INPUTS_H_
#define INVESTMENTCALCULATOR_INPUTS_H_

#include <string>

// Provides methods for validating user input
// and obtaining different types
class Inputs
{
	private:

	public:

		static double getUserNum(std::string message);

		static std::string getUserInput(std::string message);

		static void awaitKeyPres(std::string message);

};
#endif

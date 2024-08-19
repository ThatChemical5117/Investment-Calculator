/* main.cpp
* 
* This program calculates the interest earned over a period of time
* based on values a user inputs
* It then prints out the balance and earned interest as tables
* One with monthly deposits and one without
* Then prompt the user to change the values to see how their investment changes with different values
*
* Date: 7-29-2024
* Author: Michael Kik
*/

#include "Investment.h"

int main()
{
	// Create new investment object
	// This object handles all other calls to underlying objects
	// and investment data
	Investment investment;
	
	// grabs the investment data from the user
	investment.fillData();

	// Display the tables ( year over year )
	investment.displayTables();

	// Ask the user if they want to make changes
	while(investment.makeChanges())
	{
		// prompt the user to make changes
		investment.changeData();

		// display new tables
		investment.displayTables();
	}
}

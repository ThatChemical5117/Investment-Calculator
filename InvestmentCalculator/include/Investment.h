#ifndef INVESTMENTCALCULATOR_INVESTMENT_H_
#define INVESTMENTCALCULATOR_INVESTMENT_H_

#include "InterestTable.h"

// Controls all important information about the investment
// Provides wrapper to the Interest table class
class Investment
{
	private:
		InterestTable m_withDeposit;
		InterestTable m_withOutDeposit;

		void initializeTables(double t_amount, double t_deposit, int t_interest, int t_years);

	public:

		Investment();

		void fillData();

		void displayTables();

		bool makeChanges();

		void changeData();
};


#endif

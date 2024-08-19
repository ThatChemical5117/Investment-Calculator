#ifndef INVESTMENTCALCULATOR_INTERESTTABLEHELPER_H_
#define INVESTMENTCALCULATOR_INTERESTTABLEHELPER_H_

// Supporting structure for the Investment Table class
struct InterestTableRow
{
	double openingAmount, total, interest, closingBalance;
};

// An addition structure to support the Investment table class
struct BalanceTableRow
{
	double yearEndBalance, yearEndInterest;

	BalanceTableRow(double t_yearEndBalance, double t_yearEndInterest);
};

#endif

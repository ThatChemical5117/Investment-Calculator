#include "InterestTable.h"
#include <cmath>
#include <iostream>

// Constructor
InterestTable::InterestTable()
	:m_initalInvestment(0), m_monthlyDeposit(0), m_annualInterest(0), m_numYears(0), m_isDataChanged(false)
{
};

// Constructor with parameters
InterestTable::InterestTable(double t_initialInvestment, double t_monthlyDeposit, int t_annualInterest, int t_numYears)
	: m_initalInvestment(t_initialInvestment), m_monthlyDeposit(t_monthlyDeposit),m_numYears(t_numYears), m_isDataChanged(true)
{
	setAnnualInterest(t_annualInterest);
	// Calculate the investment with provided values
	calculateInvestment();
};

// Calculate the investment table values
void InterestTable::calculateInvestment()
{
	// Quick outlet to prevent rerunning the calculations
	if (!m_isDataChanged)
		return;

	// Pre-calculate both the interest term and compound term (prevents multiple recalculations)
	double interestTerm = m_annualInterest / 12;
	double compoundTerm = std::pow(1 + interestTerm, 12);

	m_isDataChanged = false;
	m_investmentTable.clear(); // empty old investments (if any)

	// For each year ( O(n) )
	for  (int i = 0; i < m_numYears; i++)
	{
		YearOverYearRow row;

		if (i == 0)
			row.openingAmount = m_initalInvestment;
		else
			row.openingAmount = m_investmentTable.at(i - 1).closingBalance;


		// One shot the yearly interest ( O(1) )
		row.closingBalance = (row.openingAmount * compoundTerm) + (m_monthlyDeposit * ((compoundTerm - 1)/ interestTerm));
		// One shot the interest calculations ( O(1) )
		row.interest = row.closingBalance - (row.openingAmount + ( 12 * m_monthlyDeposit ));

		// add the row to the results
		m_investmentTable.push_back(row);
	}
};

// return a reference to the internal table
std::vector<YearOverYearRow>& InterestTable::getInvestment()
{
	return m_investmentTable;
}

// Accessors and Mutators 
// NOTE: All Mutators detect if the value inserted is the same
// and tells the object about it, this is used to prevent unnecessary calculations
void InterestTable::setInitalInvestment(double t_initialInvestment)
{
	m_isDataChanged = ( t_initialInvestment != m_initalInvestment);
	m_initalInvestment = t_initialInvestment;
};

double InterestTable::getInitalInvestment() const
{
	return m_initalInvestment;
}

void InterestTable::setMonthlyDeposit(double t_monthlyDeposit)
{
	m_isDataChanged = (t_monthlyDeposit != m_monthlyDeposit);
	m_monthlyDeposit = t_monthlyDeposit;
}

double InterestTable::getMonthlyDeposit() const
{
	return m_monthlyDeposit;
}

void InterestTable::setAnnualInterest(int t_annualInterest)
{
	double newInterst = (t_annualInterest / 100.0);
	m_isDataChanged = (t_annualInterest != newInterst);
	m_annualInterest = newInterst;
};

double InterestTable::getAnnualInterest() const
{
	return m_annualInterest;
}

// Also sets m_numMonths
void InterestTable::setNumYears(int t_numYears)
{
	m_isDataChanged = (t_numYears != m_numYears);
	m_numYears = t_numYears;
};

int InterestTable::getNumYears() const
{
	return m_numYears;
}

#include "InterestTable.h"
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

	m_isDataChanged = false;
	m_investmentTable.clear(); // empty old investments 

	for  (int i = 0; i < m_numYears; i++)
	{
		YearOverYearRow row;
		if (i == 0)
			row.openingAmount = m_initalInvestment;
		else
			row.openingAmount = m_investmentTable.at(i - 1).closingBalance;


		row.closingBalance = row.openingAmount;

		for (int j = 0; j < 12; j++)
		{
			row.closingBalance += m_monthlyDeposit;
			row.closingBalance *= 1 + (m_annualInterest / 12);

			std::cout << "Closing Balance (" << i << "): " << row.closingBalance << std::endl;
			std::cout << "Opening Balance" << row.openingAmount << std::endl;
		}

		row.interest = row.closingBalance - (row.openingAmount + ( 12 * m_monthlyDeposit ));

		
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

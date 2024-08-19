#include "InterestTable.h"

// Constructor
InterestTable::InterestTable()
	:m_initalInvestment(0), m_monthlyDeposit(0), m_annualInterest(0), m_numYears(0), m_numMonths(m_numYears * 12), m_isDataChanged(false)
{};

/* NOTE: This function was used for development, but is unnecessary in the final program
// Constructor with parameters
InterestTable::InterestTable(double t_initialInvestment, double t_monthlyDeposit, int t_annualInterest, int t_numYears)
	: m_initalInvestment(t_initialInvestment), m_monthlyDeposit(t_monthlyDeposit), m_annualInterest(t_annualInterest), m_numYears(t_numYears), m_numMonths(t_numYears * 12), m_isDataChanged(false)
{
	// Calculate the investment with provided values
	calculateInvestment();

	// Calculate the year over year interest with the investment table vector
	calculateYearOverYearInterest();
};
*/

// Used to recalculate the investment
void InterestTable::reCalculateInvestment()
{
	// Detect is the data has new or changed values
	// If the data has changed we calculate the new tables
	// otherwise do nothing
	if (m_isDataChanged)
	{
		m_isDataChanged = false;

		// generate new investment table vector
		m_investmentTable = std::vector<InterestTableRow>();
		m_annualInterestAmounts = std::vector<double>();

		// Do required calculations for investments and interest
		calculateInvestment();
		calculateYearOverYearInterest();

	}
}

// Calculate the investment table values
void InterestTable::calculateInvestment()
{
	// repeat for n months
	for ( int i = 0; i < m_numMonths; ++i)
	{
		// create new row
		InterestTableRow row;
		
		// Calculate the opening amount either from previous row or initial investment at the beginning of the loop
		row.openingAmount = ( i != 0)?  m_investmentTable.at(i -1).closingBalance: m_initalInvestment;
		
		// calculate the total with the monthly deposit
		row.total = row.openingAmount + m_monthlyDeposit;
		
		// calculate the interest
		row.interest = ( row.total ) * (( m_annualInterest / 100.0 ) / 12);

		// calculate the closing balance
		row.closingBalance = row.total + row.interest;

		// add the row
		m_investmentTable.push_back(row);
	}

	// NOTE: this function is only called within the re-calculate investment function
	// and the constructor, preventing weird behavior when the function is called twice
};

//  return a vector with the year over year Balance
std::vector<BalanceTableRow> InterestTable::generateBalanceTable()
{
	std::vector<BalanceTableRow> balanceTable;
	// Loop for each year
	for (int i = 0; i < m_numYears; ++i)
	{
		// We need this number to get the final month for the year
		int investmentTableIndex = (( i + 1) * 12 ) -1;

		// Push the new row into the vector
		balanceTable.push_back(BalanceTableRow(m_investmentTable.at(investmentTableIndex).closingBalance, m_annualInterestAmounts.at(i)));
	};

	// return a copy of the table
	return balanceTable;
};

// calculate the year over year interest
void InterestTable::calculateYearOverYearInterest()
{
	// running total
	double yearlyInterestTotal = 0;

	// go over every index in the table
	for ( int i = 0 ; i < m_numMonths; ++i)
	{
		// add the interest
		yearlyInterestTotal += m_investmentTable.at(i).interest;	

		// after we get to the 12th month
		if ( ( i % 12 ) == 11 )
		{
			// add the new total to the vector
			m_annualInterestAmounts.push_back(yearlyInterestTotal);

			// reset the running total for the next year
			yearlyInterestTotal = 0;
		}
	}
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
	m_isDataChanged = (t_annualInterest != m_annualInterest);
	m_annualInterest = t_annualInterest;
};

int InterestTable::getAnnualInterest() const
{
	return m_annualInterest;
}

// Also sets m_numMonths
void InterestTable::setNumYears(int t_numYears)
{
	m_isDataChanged = (t_numYears != m_numYears);
	m_numYears = t_numYears;
	m_numMonths = m_numYears * 12;
};

int InterestTable::getNumYears() const
{
	return m_numYears;
}

int InterestTable::getNumMonths() const
{
	return m_numMonths;
}

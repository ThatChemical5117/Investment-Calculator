#ifndef INVESTMENTCALCULATOR_INTERESTTABLE_H_
#define INVESTMENTCALCULATOR_INTERESTTABLE_H_

#include <vector>

struct YearOverYearRow
{
	double openingAmount = 0; 
	double interest = 0;
	double closingBalance = 0;
};

class InterestTable
{
	private: 
		// Investment data ( user input )
		double m_initalInvestment;
		double m_monthlyDeposit;
		double m_annualInterest;
		int m_numYears;

		// Check to save on re-calculating
		bool m_isDataChanged;

		// creates a vector that acts like a table with investment amounts by month
		// All other calculations can be done through this table
		std::vector<YearOverYearRow> m_investmentTable;

		// Helper functions
	public:
		// Default constructor
		InterestTable();
		
		// Constructor
		InterestTable(double t_initialInvestment, double t_monthlyDeposit, int t_annualInterest, int t_numYears);

		void calculateInvestment();
		std::vector<YearOverYearRow>& getInvestment();

		// generate a Balance table

		// Mutators 
		void setInitalInvestment(double t_initialInvestment);
		void setMonthlyDeposit(double t_monthlyDeposit);
		void setAnnualInterest(int t_annualInterest);
		void setNumYears(int numYears);

		// Accessors
		double getInitalInvestment() const;
		double getMonthlyDeposit() const;
		double getAnnualInterest() const;
		int getNumYears() const;
};

#endif

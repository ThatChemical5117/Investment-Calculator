#ifndef INVESTMENTCALCULATOR_INTERESTTABLE_H_
#define INVESTMENTCALCULATOR_INTERESTTABLE_H_

#include "InterestTableHelper.h"
#include <vector>

class InterestTable
{
	private: 
		// Investment data ( user input )
		double m_initalInvestment;
		double m_monthlyDeposit;
		int m_annualInterest;
		int m_numYears;

		// Based on numYears
		int m_numMonths;

		// Check to save on re-calculating
		bool m_isDataChanged;

		std::vector<double> m_annualInterestAmounts;

		// creates a vector that acts like a table with investment amounts by month
		// All other calculations can be done through this table
		std::vector<InterestTableRow> m_investmentTable;

		// Helper functions
		void calculateInvestment();
		void calculateYearOverYearInterest();

	public:
		// Default constructor
		InterestTable();
		
		// Constructor
		//InterestTable(double t_initialInvestment, double t_monthlyDeposit, int t_annualInterest, int t_numYears);

		// Calculate the investment by months
		void reCalculateInvestment();

		// generate a Balance table
		std::vector<BalanceTableRow> generateBalanceTable();

		// Mutators 
		void setInitalInvestment(double t_initialInvestment);
		void setMonthlyDeposit(double t_monthlyDeposit);
		void setAnnualInterest(int t_annualInterest);
		void setNumYears(int numYears);

		// Accessors
		double getInitalInvestment() const;
		double getMonthlyDeposit() const;
		int getAnnualInterest() const;
		int getNumYears() const;

		int getNumMonths() const;
};

#endif

#ifndef INVESTMENTCALCULATOR_DISPLAY_H_
#define INVESTMENTCALCULATOR_DISPLAY_H_

#include "InterestTableHelper.h"
#include "InterestTable.h"

#include <string>
#include <vector>

// Provides formatted outputs for values in the Interest Table
// and for some user prompts
class Display
{
	private:
		static void printCell(int t_maxWidth, int t_cellData, std::string t_prefix = "");
		static void printCell(int t_maxWidth, const std::string& t_cellData); 
		static void printCell(int t_maxWidth, double t_cellData, std::string t_prefix);

		static void printRepeatingChar(const std::string t_character, int t_repeat);
	public:
		static void printHeader(int t_headerWidth, std::string t_text);
		static void printTable(std::vector<BalanceTableRow>& t_tableToPrint, const InterestTable& t_tableInfo, std::string t_tableTitle);

		static void userChoiceMenu(const std::vector<std::string>& t_menuChoices);
 };

#endif

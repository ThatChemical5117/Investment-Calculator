# Project 2, Investment Calculator

This project aims to create and show how investment returns can change over time and with different investments, deposit amounts, and interest rates. The project provides a way for the investment to be changed for easy comparison

### Strengths

I feel as though I did a good job with separating out the logic of different parts of the program. By separating out the investment calculations from user input and display that information, lead to an easier development experience as I could test the functionality of each part of the program individually
I also made sure that the InterestTable class, that is in charge of main calculation for the Interest keep track if the data used in the calculations has changed. If it didn't change the InterestTable will not recalculate the interest.

### Improvements

One area that could be improved is the function that prints out the investment table

``` C++
Display::printTable(std::vector<BalanceTableRow& t_tableToPrint, const InterestTable& t_tableInfo, std::string t_tableTitle);
```

This function prints out the interest data as a easy to read table, but it doesn't need to take in a vector for the table data because the InterestTable object already has this information the function could be changed to
``` C++
Display::printTable(const InterestTable& t_tableInfo, const std::string& t_tableTitle);
```

This function is easier to use and hides away more of the underlying InterestTable

### Challenges

The most challenging code that I had to write and what took the majority of time in this project was the InterestTable Class. The class went through some design changes as I was figuring out how I wanted the class to be used and how to achieve that. Originally the class would have handle what the Investment Class does, such as user input, and displaying the financial data. This made the class bloated and very large and difficult to use. Separating some of the functionality out by have another class use the InterestTable was how I got over this challenge.

### Skills

Writing flexible OOP code is an important skill to develop.

Being able to write flexible classes that are usable through out the program is very important and can be applied to other projects in the future allowing for maintainable and readable code.

### Maintainability

Other than the distinct separation of functionality split between different classes creating modular functions that reduce the amount of repeated code is also an important factor in keep the program maintainable, readable, and adaptable.


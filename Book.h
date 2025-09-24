#pragma once
#include <iostream>
#include <string>;
using namespace std;
struct Book {
	string title;
	int stars;
	double price;
public:
	void setStars(string amount);
	void setPrice(string price);
	void Print();
	void setPrice2(string amount);
};

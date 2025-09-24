#include "Book.h";

void Book::setPrice2(string amount) {
	cout << "CHECKIGN AND FIXING VALUE" << endl;
	int pos = 4; //the pound sign takes 4
	string numeric = amount.substr(pos);
	cout << "NUMERIC IS: " << numeric << endl;
	price = std::stod(numeric);
}

void Book::setPrice(string amount) {
	size_t pos = 0;
	//skip everything until ASCII digit, dot, or minus
	while (pos < amount.size() &&
		!((amount[pos] >= '0' && amount[pos] <= '9') || amount[pos] == '.' || amount[pos] == '-'))
	{
		++pos;
	}
	std::string numeric = amount.substr(pos);
	price = std::stod(numeric);
}

//weird linker failure sometimes, ok

void Book::setStars(string amount) {
	//Zero, One, Two, Three, Four, Five
	if (amount == "Zero" or amount == "zero") {
		stars = 0;
	}
	else if (amount == "One" or amount == "one") {
		stars = 1;
	}
	else if (amount == "Two" or amount == "two") {
		stars = 2;
	}
	else if (amount == "Three" or amount == "three") {
		stars = 3;
	}
	else if (amount == "Four" or amount == "four") {
		stars = 4;
	}
	else if (amount == "Five" or amount == "five") {
		stars = 5;
	}
	else {
		cerr << "Stars couldnt be converted" << endl;
	}
		
}

void Book::Print() {
	cout << "Title: " << title << endl;
	cout << "Stars: " << stars << endl;
	cout << "Price: " << price << endl;
}
// Projekat.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <cpprest/http_client.h>
#include <iostream>
#include "Fetcher.h"
#include "WebCrawler.h";
#include "Extractor.h"
#include "UrlBuilder.h"
void testing() {
	string url = "https://books.toscrape.com/index.html";
	int timeout = 10;
	string holder;

	Fetcher::BasicFetch(url, holder, timeout);
	//cout << holder << endl;
	Fetcher::FetchRetry(url, holder, timeout, 3, 1);
	cout << "HOLDER OF FETCHRETRY: " << holder << endl;

	//further testing:
	vector<string> pages = {
		"https://books.toscrape.com/index.html",
		"https://books.toscrape.com/catalogue/page-2.html",
		"https://books.toscrape.com/catalogue/page-3.html",
		"https://books.toscrape.com/catalogue/page-4.html"
	};

	WebCrawler crawler(pages, 3, 1, 1);
	crawler.Crawl();
	cout << "" << endl;
	//crawler.Extract();
	cout << "" << endl;
	//crawler.displayPages();
	//functions properly!
	crawler.printAllBooks();
	crawler.printNumOfUniqueUrls();
	crawler.ParallelExtractAll();
	//crawler.printAllBooks();
	//seems to be working
	crawler.UpdateAllInfo();
	crawler.PrintAllInfo();
	crawler.QuickSortBooks();
	crawler.printAllBooks();
}
int main() {
	
	vector<string> pages = {
		"https://books.toscrape.com/index.html",
		"https://books.toscrape.com/catalogue/page-2.html",
		"https://books.toscrape.com/catalogue/page-3.html",
		"https://books.toscrape.com/catalogue/page-4.html"
	};

	UrlBuilder urlBuilder("https://books.toscrape.com/catalogue/page-", ".html");
	vector<string> automaticPages = urlBuilder.MakeUrls(50);
	WebCrawler crawler(automaticPages, 3, 1, 1);
	crawler.Crawl(); //fetch all
	crawler.printNumOfUniqueUrls(); //how many unique urls
	crawler.ParallelExtractAll(); //extract books from all pages
	crawler.UpdateAllInfo(); //update neccessary info based on all books
	crawler.PrintAllInfo();
	crawler.QuickSortBooks(); //sort all books based on price
	//crawler.printAllBooks(); //print them out sorted
	
	
	


}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

//in the end, just tidy up main, and the code somewhat

#pragma once
#include "tbb/concurrent_vector.h"
#include "tbb/concurrent_unordered_set.h"
#include "tbb/blocked_range.h"
#include "tbb/parallel_for.h"
#include "tbb/tick_count.h"
#include "Fetcher.h"
#include <gumbo.h>
#include "Books.h"
#include "Extractor.h"


using namespace tbb;
class WebCrawler {
private:
	atomic<int> collectedPages = 0;
	int retries;
	int delaySeconds;
	int timeoutSeconds;
	concurrent_vector<string> pages; //here will he pages, after crawling
	vector<string> urls;
	Books books;
	concurrent_unordered_set<string> uniqueUrlsVisited;

public:
	WebCrawler(vector<string> links, int retries, int delay, int timeout);
	void Crawl();
	void displayPages();
	void Extract();
	void printAllBooks();
	void printNumOfUniqueUrls();
	void ParallelExtractAll();
	void UpdateAllInfo();
	void PrintAllInfo();
	void QuickSortBooks();
	//nakon sto crawluje kroz stranu, ako je uspjeno:
	//Poveca collectedPages
	//content ide u sta? u paralelni-vektor-kontenjer

	//dvije mogucnosti
	//ili imam book holder klasu ili sveu ovu

	//inace, tokom samog prolazenja kroz html dokumenta bi mogo da skupljam one podatke
	//da ne bi morao da opet prolazim kroz sve te podatke nakon sto sam ih napravio
	//mada mogo bi to + da dodam i mogucnost prolazenja kroz sve njih
	//uz pomoc potencijalno taks groups???
	//svakako to ne bi bilo nesto tesko, parallel koji poziva funkc
	//koja provjerava one tri kar. knjige u update.uje odgovarajuce vrijednosti
	//koje bi inace npr bile atomic

	//najveci dio izgleda ostaje prolazenje kroz samu DOS strukturu

};

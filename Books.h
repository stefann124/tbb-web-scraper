#pragma once
#include "Book.h";
#include <mutex>;
#include "tbb/concurrent_vector.h"
#include "tbb/concurrent_unordered_set.h"
#include "tbb/blocked_range.h"
#include "tbb/parallel_for.h"
#include "tbb/tick_count.h"
#include "tbb/spin_mutex.h"
#include "tbb/parallel_reduce.h"
using namespace std;
using namespace tbb;

class Books {
public:
	concurrent_vector<Book> books;
	int totalStars = 0;
	double totalPrice = 0;

	double averagePrice = 0;
	double averageStars = 0;
	int fiveStarsAmount = 0;
	double BiggestPrice = 0;
	int FourOrMoreStars = 0;
	double highestPrice = 0;
	Book* mostExpensiveBook = NULL;
	typedef spin_mutex bookUpdaterType;
	bookUpdaterType M;
	double parsingTime;


	//functions
	void UpdateBasicInformation();
	void ResetComplexInformation();
	void UpdateByBookM(const Book& book);
	void UpdateAverages();
	void UpdateComplexInformation();
	void PrintAllInfo();
	void UpdateParsingTime(tick_count start, tick_count end);
	void FindMostExpensive();
	void ParallelQuicksort(concurrent_vector<Book>& books, int left, int right);
};

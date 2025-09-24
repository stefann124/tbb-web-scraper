#include "Books.h"

void Books::UpdateBasicInformation() {
	ResetComplexInformation();
	tick_count startTime = tick_count::now();
	parallel_for(blocked_range<size_t>(0, books.size()),
		[this](const blocked_range<size_t>& t) {
			for (size_t i = t.begin(); i != t.end(); i++) {
				
				UpdateByBookM(books[i]);
			}
		});
	tick_count endTime = tick_count::now();
	UpdateParsingTime(startTime, endTime);
	cout << "Seconds taken for updating basic Info: " << parsingTime << endl;
}

void Books::ResetComplexInformation() {
	totalStars = 0;
	totalPrice = 0;

	averagePrice = 0;
	averageStars = 0;
	fiveStarsAmount = 0;
	BiggestPrice = 0;
	FourOrMoreStars = 0;

	highestPrice = 0;
	mostExpensiveBook = NULL;
}

void Books::UpdateByBookM(const Book& book) {
	bookUpdaterType::scoped_lock mylock(M);
	totalStars += book.stars;
	totalPrice += book.price;

	if (book.stars >= 4) {
		FourOrMoreStars++;
		if (book.stars == 5) {
			fiveStarsAmount++;
		}
	}
}

void Books::UpdateAverages() {
	averagePrice = totalPrice / books.size();
	averageStars = totalStars / double (books.size());
}

void Books::UpdateComplexInformation() {
	//updates basic, which cleans automatically
	tick_count startTime = tick_count::now();
	UpdateBasicInformation();
	UpdateAverages();
	FindMostExpensive();
	tick_count endTime = tick_count::now();
	//cout << "Seconds taken: " << (endTime - startTime).seconds() << endl;

	//here what is left is update biggest, which will be done with a reductor
}

void Books::PrintAllInfo() {
	cout << "Total stars: " << totalStars << endl;
	cout << "Total price: " << totalPrice << endl;
	cout << "Average stars: " << averageStars << endl;
	cout << "Average Price: " << averagePrice << endl;
	cout << "Five star books: " << fiveStarsAmount << endl;
	cout << "Four or five star books: " << FourOrMoreStars << endl;
	cout << "Highest price: " << highestPrice << endl;
	if (mostExpensiveBook != NULL) {
		cout << "Most expensive book:" << endl;
		mostExpensiveBook->Print();
	}
}

void Books::UpdateParsingTime(tick_count start, tick_count end) {
	parsingTime = (end - start).seconds();
}

void Books::FindMostExpensive() {
	int index;
	index = parallel_reduce(
		blocked_range<size_t>(0, books.size()),
		size_t(-1), //identity given to all, indicates no valid
		[&](const blocked_range<size_t>& t, size_t localBest) {
			size_t best = localBest;
			for (size_t i = t.begin(); i != t.end(); i++) {
				if (best == size_t(-1) || books[best].price < books[i].price) {
					best = i;
				}
			}
			return best;
		},
		[&](size_t x, size_t y) {
			if (x == size_t(-1)) {
				return y;
			}
			if (y == size_t(-1)) {
				return x;
			}

			if (books[x].price > books[y].price) {
				return x;
			} return y;
		}
		);
	//now i have the apropriate index;
	mostExpensiveBook = &books[index];
	highestPrice = books[index].price;
}

//works, tidy up the comparison function later

void Books::ParallelQuicksort(concurrent_vector<Book>& books,int low, int high) {
	//base case
	

	double pivot = books[(low + high) / 2].price;
	int i = low;
	int j = high;
	task_group g;
	
	do {
		while (books[i].price < pivot) {
			i++;
		}
		while (books[j].price > pivot) {
			j--;
		}
		if(i <= j){
			swap(books[i], books[j]);
			//what if both are equal to pivot, and i == j? infinite loop?
			i++;
			j--;
			//move on

		}
	} while (i <= j);

	//implies existence of elements between low and j to be sorted
	if (low < j) {
		g.run([&] {ParallelQuicksort(books, low, j);  });
	}

	if (i < high) {
		g.run([&] {ParallelQuicksort(books, i, high);  });
	}

	g.wait();
}


//if only one it ends
//if two i and j increase and it is done
//if three they are sorted and it might run on two etc.


//Why combinable seems like a better option:
//since i do not need access to these other than to increase them,
//I do not need real-time updaing, and combinables are thus usable in this context
//They provide better scalability which is the point.
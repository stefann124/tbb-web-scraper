#include "WebCrawler.h";
WebCrawler::WebCrawler(vector<string> links, int retries, int delay, int timeout):
urls(links), retries(retries), delaySeconds(delay), timeoutSeconds(timeout)
{

}

void WebCrawler::Crawl() {
	tick_count startTime = tick_count::now();
	parallel_for(blocked_range<size_t>(0, urls.size()),
		[this](const blocked_range<size_t>& r) {
			for (size_t i = r.begin(); i != r.end(); i++) {
				string content;
				if (Fetcher::FetchRetry(urls[i], content, timeoutSeconds, retries, delaySeconds)) {
					collectedPages++;
					//should add to vector also
					pages.push_back(content); //not in order neccessarily 
					//since succeeded, add to the set
					uniqueUrlsVisited.insert(urls[i]);
				}
			}
		});
	//end of block, parralel crawling
	tick_count endTime = tick_count::now();
	cout << "Fetching time: " << (endTime - startTime).seconds() << endl;
}

void WebCrawler::displayPages() {
	for (int i = 0; i < urls.size(); i++) {
		cout << "PAGE STORED ON POSITION: " << i << endl;
		cout << pages[i] << endl;
	}
}

void WebCrawler::Extract() {
	Extractor::ParseBooksFromHtml(pages[0], books);
}


void WebCrawler::printAllBooks() {
	for (auto& book : books.books) {
		book.Print();
	}
}

void WebCrawler::printNumOfUniqueUrls() {
	cout << "Unique Urls fetched: " << uniqueUrlsVisited.size() << endl;
}

void WebCrawler::ParallelExtractAll() {
	tick_count startTime = tick_count::now();
	parallel_for(blocked_range<size_t>(0, pages.size()),
		[this](const blocked_range<size_t>& t) {
			for (size_t i = t.begin(); i != t.end(); i++) {
				//for every page an extraction of all its books is completed
				Extractor::ParseBooksFromHtml(pages[i], books);
			}
		});
	tick_count endTime = tick_count::now();
	cout << "Extracting time: " << (endTime - startTime).seconds() << endl;
}


void WebCrawler::UpdateAllInfo() {
	books.UpdateComplexInformation();
}
void WebCrawler::PrintAllInfo() {
	books.PrintAllInfo();
}

void WebCrawler::QuickSortBooks() {
	tick_count startTime = tick_count::now();
	books.ParallelQuicksort(books.books, 0, books.books.size() - 1);
	tick_count endTime = tick_count::now();
	cout << "Sorting took: " << (endTime - startTime).seconds() << " seconds." << endl;
}
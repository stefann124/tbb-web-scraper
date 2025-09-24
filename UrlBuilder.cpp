#include "UrlBuilder.h"
#include <string>

UrlBuilder::UrlBuilder(string beginning, string ending):beginningOfUrl(beginning), endOfUrl(ending) {

}

vector<string> UrlBuilder::MakeUrls(int upTo) {
	vector<string> Urls;
	string singleUrl;
	for (int i = 1; i <= upTo; i++) {
		singleUrl = beginningOfUrl + to_string(i) + endOfUrl;
		Urls.push_back(singleUrl);
	}
	return Urls;
}

vector<string> UrlBuilder::MakeUrls(const vector<int>& numbers) {
	vector<string> Urls;
	string singleUrl;

	for (const int& a : numbers) {
		singleUrl = beginningOfUrl + to_string(a) + endOfUrl;
		Urls.push_back(singleUrl);
	}
	return Urls;
}
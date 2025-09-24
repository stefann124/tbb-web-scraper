#pragma once
#include<iostream>
#include<vector>

using namespace std;
class UrlBuilder {
private:
	string beginningOfUrl;
	string endOfUrl;
public:
	UrlBuilder(string beginning, string ending);
	vector<string> MakeUrls(int upTo);
	vector<string> MakeUrls(const vector<int>& numbers);
		
};
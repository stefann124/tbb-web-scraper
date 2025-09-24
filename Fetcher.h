#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cpprest/http_client.h>
#include <cpprest/json.h>
#include <chrono>
#include <thread>
#include <fstream>

using namespace web;
using namespace web::http;
using namespace web::http::client;
using namespace pplx;
using namespace std;

class Fetcher {
public:
	static bool BasicFetch(const string& url, string& htmlContent, int timeoutSeconds);
	static bool FetchRetry(const string& url, string& htmlContent, int timeoutSeconds, int retries, int delay);
		
};

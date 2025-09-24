#include "Fetcher.h"

bool Fetcher::BasicFetch(const string& url, string& htmlContent, int timeoutSeconds) {
	http_client_config config;
	config.set_timeout(chrono::seconds(timeoutSeconds));

	// Convert std::string (UTF-8) to utility::string_t
	utility::string_t uurl = utility::conversions::to_string_t(url);
	http_client client(uurl, config);

	bool success = false;
	try {
		client.request(methods::GET)
			.then([url, &htmlContent, &success](http_response response) {
			if (response.status_code() == status_codes::OK) {
				// extract body as utility::string_t
				utility::string_t body = response.extract_string().get();
				// convert to std::string (UTF-8)
				htmlContent = utility::conversions::to_utf8string(body);
				std::cout << "Successfully fetched: " << url
					<< " | Response Size: " << htmlContent.size() << " bytes\n";
				success = true;
			}
			else {
				std::cerr << "Failed to fetch " << url
					<< " | HTTP Code: " << response.status_code() << std::endl;
			}
				}).wait(); //wait for finishing

		return success;
	}

	catch (const std::exception& e) {
		std::cerr << "Error fetching " << url << ": " << e.what() << std::endl;
		return false; // Failure



	}

}

bool Fetcher::FetchRetry(const string& url, string& htmlContent, int timeoutSeconds, int retries, int delay) {
	for (int i = 0; i < retries; i++) {
		if (BasicFetch(url, htmlContent, timeoutSeconds)) {
			return true;
		}
		else {
			cerr << "Retrying... ( " << retries - i - 1 << " attempts left)" << endl;
			this_thread::sleep_for(chrono::seconds(delay));
		}
	}
	cerr << "Failed to fetch" << endl;
	return false;
}
//tested with wrong link, works
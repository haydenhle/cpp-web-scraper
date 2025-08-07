#include "scraper.hpp"
#include <curl/curl.h>
#include <stdexcept>

// libcurl calls this when data receieved
// appends data to 'userp' string
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb; // return the # of bytes processed
}

// HTTP get request with libcurl and returns string
std::string WebScraper::fetch_html(const std::string& url) {
    CURL* curl = curl_easy_init(); // Initialize CURL session
    std::string response;

    if (!curl) {
        // If CURL failed to initialize, throw an error
        throw std::runtime_error("Failed to initialize CURL");
    }

    // set url
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    // set call back func
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // pass response string "userp" parameter to callback
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // do request and store result 
    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        // if error, cleanup and throw an error
        curl_easy_cleanup(curl);
        throw std::runtime_error("CURL request failed: " + std::string(curl_easy_strerror(res)));
    }

    // clean CURL resources
    curl_easy_cleanup(curl);

    // return full HTML content as a string
    return response;
}
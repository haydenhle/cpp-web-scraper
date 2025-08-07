#include "scraper.hpp"
#include <iostream>

int main() {
    WebScraper scraper; // call class

    try {
        // get HTML content from a given URL
        std::string html = scraper.fetch_html("https://example.com");

        // output first 500 characters
        std::cout << "Fetched HTML content:\n" << html.substr(0, 500) << "...\n";
    } 
    catch (const std::exception& ex) {
        // print errors
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
#ifndef SCRAPER_HPP
#define SCRAPER_HPP

#include <string>

class WebScraper {
public:
    std::string fetch_html(const std::string& url);
};

#endif
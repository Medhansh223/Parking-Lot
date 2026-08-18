#ifndef DATE_TIME_PARSER_H
#define DATE_TIME_PARSER_H

#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

class DateTimeParser {
public:
    time_t parse(const string& input) {
        tm tm_val = {}; // Cleanly initializes all fields to 0
        istringstream ss(input);
        
        // Parse the input string using standard C++ time extraction
        ss >> get_time(&tm_val, "%d %b %I:%M %p %Y");
        
        return mktime(&tm_val);
    }
};

#endif // DATE_TIME_PARSER_H

#include "BitcoinExchange.hpp"
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <cstdlib>

struct FloatScanState
{
    const char* ptr;
    bool        has_digit;
    bool        has_dot;
};

bool BitcoinExchange::isValidFloat(const char* s)
{
    FloatScanState  scan;
    unsigned char   ch;
    double          parsed;

    if (!s || !*s)
        return (false);
    scan.ptr = s;
    if (*scan.ptr == '+' || *scan.ptr == '-')
        ++scan.ptr;
    scan.has_digit = false;
    scan.has_dot = false;
    while (*scan.ptr)
    {
        ch = static_cast<unsigned char>(*scan.ptr);
        if (std::isdigit(ch))
            scan.has_digit = true;
        else if (*scan.ptr == '.' && !scan.has_dot)
            scan.has_dot = true;
        else
            return (false);
        ++scan.ptr;
    }
    if (!scan.has_digit)
        return (false);
    errno = 0;
    parsed = std::strtod(s, NULL);
    if (errno == ERANGE || !(parsed <= FLT_MAX && parsed >= -FLT_MAX))
        return (false);
    return (true);
}

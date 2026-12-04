#include "BitcoinExchange.hpp"
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <cmath>
#include <cctype>
#include <iostream>

static int sig_digits(const char* s)
{
    int first = -1, last = -1, idx = 0;
    for (; *s && *s != 'e' && *s != 'E'; ++s)
    {
        if (!std::isdigit(static_cast<unsigned char>(*s)))
            continue;
        if (*s != '0')
        {
            if (first < 0)
                first = idx;
            last = idx;
        }
        ++idx;
    }
    return (first < 0) ? 1 : last - first + 1;
}

static int shortest_digits(float f)
{
    char buf[64];
    for (int prec = 1; prec <= 9; ++prec)
    {
        std::snprintf(buf, sizeof(buf), "%.*g", prec, f);
        if (std::strtof(buf, NULL) == f)
            return sig_digits(buf);
    }
    return 9;
}

bool BitcoinExchange::isValidFloat(const char* s)
{
    if (!s || !*s)
        return false;
    const char* p = s;
    if (*p == '+' || *p == '-')
        ++p;
    bool digits = false, dot = false;
    for (; *p; ++p)
    {
        if (std::isdigit(static_cast<unsigned char>(*p)))
            digits = true;
        else if (*p == '.' && !dot)
            dot = true;
        else
            return false;
    }
    if (!digits)
        return false;
    errno = 0;
    float f = std::strtof(s, NULL);
    if (errno == ERANGE || !std::isfinite(f))
        return false;
    return sig_digits(s) <= shortest_digits(f);
}

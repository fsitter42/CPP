#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange
{
    public:
        // Public Methods
        static void init(void);
        static void doit(const char *file);
    private:
        // OCF
        BitcoinExchange(void);
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        ~BitcoinExchange(void);
        // Attributes
        static std::map<int, long> db_;
        // Private Methods
        static bool test(std::string&);
        static bool test2(std::string&);
        static bool satoshiNakamoto(char *, std::string&);
         
};


#endif // !BITCOINEXCHANGE_HPP

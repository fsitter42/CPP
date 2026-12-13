#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange
{
    public:
        // Public Methods
        static int run(const char *file);
    private:
        // OCF
        BitcoinExchange(void);
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        ~BitcoinExchange(void);
        // Attributes
        static std::map<int, double> db_;
        // Private Methods
        static bool parseDateAndConvert(std::string&); //TODO umbenennen
        static bool satoshiNakamoto(char *, std::string&);
        static bool isValidFloat(const char*);
        static void convertCsv(std::string&);
        static void init(void);
        static void doit(const char *file);  
};

#endif // !BITCOINEXCHANGE_HPP

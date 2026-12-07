#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange
{
    public:
        // Public Methods
        static void run(const char *file);
        static void init(void);
        static void doit(const char *file);
    private:
        // OCF
        BitcoinExchange(void);
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        ~BitcoinExchange(void);
        // Attributes
        static std::map<int, float> db_;
        // Private Methods
        //static bool test(std::string&); TODO loeschen
        static bool test2(std::string&); //TODO umbenennen
        static bool satoshiNakamoto(char *, std::string&);
        static bool isValidFloat(const char*);
        static bool convertCsv(std::string&);
         
};


#endif // !BITCOINEXCHANGE_HPP

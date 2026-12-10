#ifndef RPN_HPP
# define RPN_HPP

#include <stack>
#include <list>

class RPN
{
    public:
        static int calc(const char *);

    private:
        //OCF
        RPN(void);
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN(void);

        //attibutes
        static std::stack<int, std::list<int> > n_;
};

#endif // !RPN_HPP

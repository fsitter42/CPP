#include "RPN.hpp"
#include <stdexcept>
#include <iostream>

std::stack<int, std::list<int> > RPN::n_;

static int step(int l, int r, char operation)
{
    int         res;
    std::string cases;

    res = 0;
    cases.assign("+-/*");
    if (operation == '/' && r == 0)
       throw std::runtime_error("Error: Division by 0.");
    switch (cases.find_first_of(operation))
    {
        case 0:
            res = l + r;
            break ;
        case 1:
            res = l - r;
            break ;
        case 2:
            res = l / r;
            break ;
        case 3:
            res = l * r;
            break ;
        default:
            throw std::runtime_error("Error: 42.");
    }
    //std::cout << l << " " << operation << " " << r << " = " << res << std::endl;
    return (res);
}

int RPN::calc(const char *s)
{
    std::string             input;
    std::string::size_type  len;
    std::string::size_type  pos;
    int                     lr[2];
    

    if (!s || !*s)
        throw std::runtime_error("Error: No input.");
    input.assign(s);
    len = input.size();
    pos = input.find_first_not_of(" 0123456789+-*/");
    if (pos != input.npos)
        throw std::runtime_error("Error: Input contains invalid characters.");
    pos = 0;
    while (pos + 1 != len)
    {
        while (input[pos] && input[pos] == 32)
            pos++;
        if (std::isdigit(static_cast<unsigned char>(input[pos])) != 0)
            n_.push(static_cast<int>(input[pos] - 48));
        else if (n_.size() < 2)
            throw std::runtime_error("Error: Nothing to calculate.");
        else
        {
            lr[1] = n_.top();
            n_.pop();
            lr[0] = n_.top();
            n_.pop();
            n_.push(step(lr[0], lr[1], input[pos]));
        }
        if (pos + 1 == len)
            break ;
        if (input[pos + 1] != 32)
            throw std::runtime_error("Error: Input invalid.");
        pos++;
    }
    if (n_.size() != 1)
        throw std::runtime_error("Error: Input invalid.");
    return (n_.top());
}

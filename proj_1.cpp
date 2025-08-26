#include <iostream>
#include <bits/stdc++.h>

using namespace std;

enum class Kind : char
{
    name,
    number,
    end,
    pluse = '+',
    mins = '-',
    mul = '*',
    dev = '/',
    print = ';',
    assign = '=',
    lp = '(',
    rp = ')'
};

class Token
{
public:
    Kind kind;
    string string_value;
    double number_value;
};

class Token_Stream
{
public:
    Token_Stream(istream &s) : ip{&s}, owns{false} {}
    Token_Stream(istream *p) : ip{p}, owns{true} {}
    ~Token_Stream() { close(); }

    Token get();                    // read and return next token
    Token &current() { return ct; } // most recently read token
    void set_input(istream &s)
    {
        close();
        ip = &s;
        owns = false;
    }

    void set_input(istream *p)
    {
        close();
        ip = p;
        owns = true;
    }

private:
    void close()
    {
        if (owns)
            delete ip;
    }
    istream *ip;         // pointer to an input istream
    bool owns;           // does the token stream own input stream
    Token ct{Kind::end}; // current token
};

// variables
Token_Stream ts{cin}; // use input from cin
map<string, double> table;
int no_of_errors;

double error(const string &s)
{
    no_of_errors++;
    cerr << "error : " << s << "\n";
    return 1;
}

Token Token_Stream::get()
{
    char ch;

    do
    { // skip white spaces except \n
        if (!ip->get(ch))
            return ct = {Kind::end};
    } while (ch != '\n' && isspace(ch));

    switch (ch)
    {
    case ';':
    case '\n':
        return ct = {Kind::end};
    case '*':
    case '/':
    case '+':
    case '-':
    case '(':
    case ')':
    case '=':
        return ct = {static_cast<Kind>(ch)};
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case '.':
        ip->putback(ch);
        *ip >> ct.number_value;
        ct.kind = Kind::number;
        return ct;
    default: // name or error
        if (isalpha(ch))
        {
            string string_value{ch};
            while (ip->get(ch) && isalnum(ch))
                string_value += ch;
            ip->putback(ch);
            return ct = {Kind::name, string_value};
        }

        error("bad token");
    }
}

double expr(bool get);

double prim(bool get)
{
    if (get)
        ts.get();

    switch (ts.current().kind)
    {
    case Kind::number:
    {
        double v = ts.current().number_value;
        ts.get();
        return v;
    }

    case Kind::name:
    {
        double &v = table[ts.current().string_value];
        if (ts.get().kind == Kind::assign)
            v = expr(true);
        return v;
    }

    case Kind::mins:
        return -prim(true);
    }
}

double term(bool get) // multiply and divide
{
    double left = prim(get);

    for (;;)
    {
        switch (ts.current().kind)
        {
        case Kind::mul:
            left *= prim(true);
            break;
        case Kind::dev:
            if (auto d = prim(true))
            {
                left /= d;
                break;
            }

            return error("divide by 0 ");
        default:
            return left;
        }
    }
}

double expr(bool get) // add and subtract
{
    double left = term(get);

    for (;;)
    {
        switch (ts.current().kind)
        {
        case Kind::pluse:
            left += term(true);
            break;
        case Kind::mins:
            left -= term(true);
            break;
        default:
            return left;
        }
    }
}

void calculate()
{
    for (;;)
    {
        ts.get();
        if (ts.current().kind == Kind::end)
            break;
        if (ts.current().kind == Kind::print)
            continue;
        cout << expr(false) << endl;
    }
}

int main(int argc, char *argv[])
{
    table["pi"] = 3.14159;
    table["e"] = 2.71828;

    switch (argc)
    {
    case 1: // read from input stream
        cout << "one argument   " << endl;
        break;
    case 2: // read from argument string
        cout << "two arguments  " << endl;
        cout << argv[1] << endl;
        ts.set_input(new istringstream{argv[1]});

        break;
    default:
        error("too many arguments");
        break;
    }

    calculate();

    return no_of_errors;
}
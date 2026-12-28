



// Answer 1: Postfix tv++ returns a copy of the object before incrementing, even though the object itself becomes 7.
// Answer 2: The int parameter is a dummy argument used in C++ syntax to differentiate postfix operator++(int) from prefix operator++().

#include <iostream>
#include <string>
using namespace std;

class volume
{
private:
    int level;
public:
    volume(int level = 5);
    volume& operator++();
    volume operator++(int);
    volume& operator--();
    volume operator--(int);
    friend ostream& operator<<(ostream& out, const volume& v);
};

volume::volume(int level)
{
    if (level < 0)
    {
        this->level = 0;
    }

    else if (level > 10)
    {
        this->level = 10;
    }

    else
    {
        this->level = level;
    }

}

volume& volume::operator++()
{
    if (level < 10)
    {
        level++;
    }

    else
    {
        cout << "[Max volume]" << endl;
        level = 10;
    }

    return *this;
}

volume volume::operator++(int)
{
    volume temp = *this;
    ++(*this);
    return temp;
}

volume& volume::operator--()
{
    if (level > 0)
    {
        level--;
    }
    else
    {
        cout << " Already mute " << endl;
        level = 0;
    }
    return *this;
}

volume volume::operator--(int)
{
    volume temp = *this;
    --(*this);
    return temp;
}

ostream& operator<<(ostream& out, const volume& v)
{
    if (v.level == 0)
    {
        out << "Mute";
    }
    else
    {
        out << "volume " << v.level;
    }
    return out;
}


int main()
{
    volume tv;
    cout << "Start: " << tv << endl;
    cout << "++tv : " << ++tv << endl;
    cout << "tv++ : " << tv++ << endl;
    cout << "Now : " << tv << endl;
    cout << "--tv : " << --tv << endl;
    cout << "tv-- : " << tv-- << endl;
    cout << "Now : " << tv << endl;

    volume quiet(1);
    --quiet;

    cout << "Quiet: " << quiet << endl;
    --quiet;

    volume loud(10);
    ++loud;

    cout << "Loud: " << loud << endl;

    string presses;
    cout << "Enter button presses + or -: ";
    cin >> presses;
    for (int i = 0; i < presses.length(); i++)
    {
        if (presses[i] == '+')
            ++tv;
        else if (presses[i] == '-')
            --tv;
    }

    cout << "Final: " << tv << endl;
    return 0;
}

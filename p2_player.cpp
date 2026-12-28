

// Answer 1: operator== compares only the runs member (ignoring name), so both players with 85 runs count as equal.
// Answer 2: operator!= returns !(*this == p) so it reuses operator== instead of repeating the comparison logic.

#include <iostream>
#include <string>
using namespace std;

class player 
{

private:

    string name;
    int runs;

public:
    player(string name = "Unknown", int runs = 0);
    bool operator==(const player& p) const;
    bool operator!=(const player& p) const;
    bool operator<(const player& p) const;
    bool operator>(const player& p) const;
    friend ostream& operator<<(ostream& out, const player& p);
};


player::player(string name, int runs)
{
    this->name = name;
    this->runs = runs;
}

bool player::operator==(const player& p) const
{
    return runs == p.runs;
}

bool player::operator!=(const player& p) const
{
    return !(*this == p);
}

bool player::operator<(const player& p) const

{
    return runs < p.runs;
}

bool player::operator>(const player& p) const
{
    return runs > p.runs;
}

ostream& operator<<(ostream& out, const player& p)
{
    out << p.name << " (" << p.runs << " runs)";
    return out;
}

int main()
{
    player a("Ali", 85);
    player b("Hamza", 85);
    player c("Usman", 102);
    cout << "player A: " << a << endl;
    cout << "player B: " << b << endl;
    cout << "player C: " << c << endl;
    cout << "A == B : " << a == b ? "Yes" : "No" << endl;
    cout << "A != C : " << a != c ? "Yes" : "No" << endl;
    cout << "A < C : " << a < c ? "Yes" : "No" << endl;
    cout << "A > C : " << a > c ? "Yes" : "No" << endl;
    player best = a;

    if (b > best)
        best = b;

    if (c > best)
        best = c;

    cout << "Top scorer: " << best << endl;
    return 0;
}

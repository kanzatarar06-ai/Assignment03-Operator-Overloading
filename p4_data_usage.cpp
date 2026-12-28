#include <iostream>
#include <fstream>
using namespace std;

class Data 
{
private:
    int gb;
    int mb;
    void fix();
public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data& d) const;
    bool operator>(const Data& d) const;
    friend ostream& operator<<(ostream& out, const Data& d);
    friend istream& operator>>(istream& in, Data& d);
};

void Data::fix() 
{
    gb = gb + mb / 1024;
    mb = mb % 1024;
}

Data::Data(int gb, int mb) 
{
    this->gb = gb;
    this->mb = mb;
    fix();
}

Data Data::operator+(const Data& d) const 
{
    return Data(gb + d.gb, mb + d.mb);
}

bool Data::operator>(const Data& d) const
{
    return (gb * 1024 + mb) > (d.gb * 1024 + d.mb);
}

ostream& operator<<(ostream& out, const Data& d)
{
    out << d.gb << " GB " << d.mb << " MB";
    return out;
}

istream& operator>>(istream& in, Data& d)
{
    in >> d.gb >> d.mb;
    d.fix();
    return in;
}

int main()
{
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;

    int days;
    cout << "How many days? ";
    cin >> days;


    Data total(0, 0);
    Data highest(0, 0);
    int highestDay = 0;

    ofstream outFile("usage.txt");

    for (int i = 1; i <= days; i++) 
    {
        Data today;
        cout << "Day " << i << " usage (GB MB): ";
        cin >> today;

        total = total + today;

        if (i == 1 || today > highest) 
        {
            highest = today;
            highestDay = i;
        }

        outFile << "Day " << i << ": " << today << endl;
    }

    outFile << "Total: " << total << endl;
    if (days > 0)
    {
        outFile << "Highest: Day " << highestDay << endl;
    }
    outFile.close();

    // Error : <paste your compiler's first error after temporarily removing friend>
    // Reason: Because cout is on the left side of <<, operator<< cannot be a member function of Data and needs friend access to read private gb and mb.
    return 0;
}

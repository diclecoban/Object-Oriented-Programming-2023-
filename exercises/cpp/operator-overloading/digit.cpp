#include <iostream>
using namespace std;

class Digit {

public:
    Digit();
    Digit(int numberValue);
    void output() const;
    void testNumber();
    int inc();
    Digit operator+(const Digit numberValue);
    Digit operator*(const Digit numberValue);
private:
    int number;
};

int main() {
    
    Digit d1, d2(12);
   // d1.output();
    // d2.output();
    // d1.inc();
    // d2.inc();
    (d1 + d2*3).output();
    
}

Digit::Digit():number(0)
{
    //intentionally empty
}

Digit::Digit(int numberValue): number(numberValue%10)
{
    testNumber();
}

void Digit::testNumber()
{
    if(number <0)
    {
        cerr << "invalid number" << endl;
    }
}

void Digit::output() const
{
    cout << "Your output is " << number << endl;
}

int Digit::inc()
{
    number = (number+1) %10;
    return number;
}

Digit Digit::operator+(const Digit numberValue)
{
    Digit newNumber;
    newNumber.number = (number + numberValue.number)%10;
    return newNumber;
}

Digit Digit::operator*(const Digit numberValue)
{
    Digit newNumber;
    newNumber.number = (number * numberValue.number)%10;
    return newNumber;
}






#include <iostream>
using namespace std;

class Percent{
public:
    friend bool operator==(const Percent &first,
                           const Percent &second);
    friend bool operator <(const Percent &first,
                           const Percent &second);
    Percent();
    friend istream& operator>>(istream &inputStream,Percent &aPercent);
    friend ostream& operator<<(ostream &outputStream,const Percent &aPercent);
    Percent operator+(const Percent x){
        Percent temp;
        
        temp.value = x.value + value;
        
        return temp;
    }
    int getPercent() const;
private:
    int value;
};

bool operator==(const Percent &first, const Percent &second)
{
    return (first.value == second.value);
}

bool operator<(const Percent &first, const Percent &second)
{
    return(first.value < second.value);
}

istream& operator>>(istream &inputStream, Percent &aPercent)
{
    

    inputStream >> aPercent.value;

    return inputStream;
}

ostream& operator<<(ostream &outputStream, const Percent &aPercent)
{
    

    outputStream << aPercent.value << '%' << endl;
    
    return outputStream;
    
}

Percent::Percent() : value(0)
{
    // intentionally empty.
}


int main()
{
    
    Percent p1, p2;
    cout << "Please enter a percent: ";
    cin >> p1;
    
    cout << "Please enter a percent: ";
    cin >> p2;
    
    cout << "Your first value: " << p1;
    cout << "Your second value: " << p2;
    
    cout << "Your multipication is " << p1+p2 << endl;;
    
    if(p1==p2)
    {
        cout << "Your values are the same"<< endl;
    }
    else
        cout << "They're not the same";
    
}

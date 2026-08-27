#include <iostream>
#include <cmath>
using namespace std;
#define PI 3.14;

class Circle{
public:
    Circle();
    Circle(int rValue);
    void input();
    void output();
    double Area();
    double Circum();
private:
    int r;
};

void Circle::input()
{
    
    cout << "Please enter a value of r: ";
    cin >> r;
    
}

void Circle::output()
{
    
    cout << "Your expected value is: " << r<< endl;
    
    
}

Circle::Circle(): r(1)
{
    //intentionally empty function.
}

Circle::Circle(int rValue): r(rValue)
{
    //intentionally empty function.
}

double Circle::Area()
{
   double AreaValue = pow(r,2)* PI ;
    
    return AreaValue;
}

double Circle::Circum()
{
    
   double CircumValue = r*2*PI;
    
    return CircumValue;
    
}

int main()
{
    Circle c1, c2(2), c3;
    
    c3.input();
    c1.output();
    c2.output();
    c3.output();
    
    double area1 = c1.Area();
    cout << "Area 1 is: " << area1 << endl;
    double area2 = c2.Area();
    cout << "Area 2 is: " << area2 << endl;
    double area3 = c3.Area();
    cout << "Area 3 is: " << area3 << endl;
    
    double circum1 = c1.Circum();
    cout << "Circum 1 is: " << circum1 << endl;
    double circum2 = c2.Circum();
    cout << "Circum 2 is: " << circum2 << endl;
    double circum3 = c3.Circum();
    cout << "Circum 3 is: " << circum3 << endl;
    
    
    
}

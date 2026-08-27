#include <iostream>
using namespace std;

class Shape{
public:
    Shape() = default;
    virtual double perimeter() const{
        return 0.0;
    }
    virtual double area() const{
        return 0.0;
    }
};

class Rectangle : public Shape{
public:
    Rectangle();
    Rectangle(double xValue, double yValue): x(xValue), y(yValue){}
    double perimeter() const override{
        return 2*x + 2*y;
    }
    double area() const override{
        return x*y;
    }
    
private:
    double x;
    double y;
};

class Circle : public Shape{
public:
    Circle();
    Circle(double rValue): r(rValue){}
    double perimeter() const override{
        return 2*(3.14)*r;
    }
    double area() const override{
        return (3.14)*r*r;
    }
private:
    double r;
    
};

class Square : public Shape{
public:
    Square() = default;
    Square(double zValue): z(zValue){}
    double perimeter() const override{
        return 4*z;
    }
    double area() const override{
        return z*z;
    }
private:
    double z;
};

int main(){
    
    Shape s;
    Circle c(4);
    Rectangle r(2,3);
    Square sq(5);
    
    cout << s.area() << endl;
    cout << "The area of the circle is: " << c.area() << endl;
    cout << "The perimeter of the circle is: " << c.perimeter() << endl;
    cout << endl;
    
    cout << "The area of the rectangle is: " << r.area() << endl;
    cout << "The perimeter of the rectangle is: " << r.perimeter() << endl;
    cout << endl;
    
    cout << "The area of the square is: " << sq.area() << endl;
    cout << "The perimeter of the square is: " << sq.perimeter() << endl;
    
}

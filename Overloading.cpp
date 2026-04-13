#include <iostream>
using namespace std;

class Age{
public:
    Age();
    Age(int ageValue);
    void output() const;
    int getAge() const;
    void setAge();
    friend const Age operator+(const Age &age1, const Age &age2);
    friend const Age operator-(const Age &age1, const Age &age2);
    friend const Age operator==(const Age &age1, const Age &age2);
    friend const Age operator<<(decltype(cout) &out, const Age &o);
private:
    int age;
};

Age::Age():age(0)
{
    //intentionally empty
}

Age::Age(int ageValue):age(ageValue)
{
    //intentionally empty
}

const Age operator+(const Age &age1, const Age &age2)
{
    Age newAge;
    
    newAge.age = age1.getAge() + age2.getAge();
    
    return newAge;
    
}

const Age operator-(const Age &age1, const Age &age2)
{
    Age newAge;
    
    newAge.age = age1.getAge() - age2.getAge();
    
    return newAge;
}

void Age::output() const
{
    cout << "Your expected value is: " << age << endl;
}

int Age::getAge() const
{
    return age;
}
void Age::setAge()
{
    cout << "Please enter the Person's age: ";
    cin >> age;
}

int main()
{
    Age p1, p2(3), p3;
    p3.setAge();
    
    (1+p1).output();
    (p1+p2+p3).output();
    
}

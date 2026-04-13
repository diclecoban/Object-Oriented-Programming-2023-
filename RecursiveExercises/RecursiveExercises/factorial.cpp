#include <iostream>
using namespace std;

int factorial(int a){
    if(a == 0)
        return 1;
    return a * factorial(a-1);
}


int main()
{
    int a=6;
    cout << "factorial of the " << a << " is: " << factorial(a) << endl;
    
    
}

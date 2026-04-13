#include <iostream>
#include <string>

using namespace std;

int main()
{
     int *p1 = new int(5);
    char *p2 = new char('a');
    string *p3 = new string("Hello");
    
    int *p1 = new int;
    *p1 = 5;
    char *p2 = new char;
    *p2 = 'a';
    string *p3 = new string;
    *p3 = "Hello";
    
    cout<<*p1<<endl; //If I write *p it displays values.
    cout<<*p2<<endl;
    cout<<*p3<<endl;
     
    delete p1; //Always remember to delete the dynamic memory.
    delete p2;
    delete p3;
    
    int size = 3;
    int* dynamicIntArray = new int[size];
    
    for(int i=0; i<size; i++)
    {
        dynamicIntArray[i] = i + 1;
    }
    
    cout<< "Dynamic Int Array is: "<< endl;
    for(int i=0; i<size;i++)
    {
        cout<<dynamicIntArray[i]<<endl;
    }
    
    delete[] dynamicIntArray;
    
}

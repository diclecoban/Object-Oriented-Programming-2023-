#include <iostream>
#include <string>
using namespace std;

class MyStr{
public:
    MyStr& operator=(const MyStr& Rside);
    MyStr();
    MyStr(const char *ptr);
    MyStr(const MyStr& obj);
    ~MyStr();
    void output();
    void input();
private:
    char *str;
    int length;
    int capacity;
};


MyStr& MyStr::operator=(const MyStr& Rside)
{
    if(this != &Rside) //This dediği elimde olan obje. Bir objeyi kendisiyle assign etmemek için var burası.
    {
        delete[] str;
        
        capacity = Rside.capacity;
        length = Rside.length;
        
        str = new char[capacity];
        
        for(int i=0;i<length;i++)
        {
            str[i] = Rside.str[i]; //Boş olan char arrayimin içine hazırladığım char arrayini atadım.
        }
    }
    return *this;
}

void MyStr::output()
{
    
    for(int i=0; i<length; i++)
    {
        cout << str[i];
    }
    
    cout<<endl;
    
}

int main()
{
    MyStr s1, s2;
    
    s1.input();
    cout << "Your s1 input is: ";
    s1.output();
    cout << endl;
    
    s2.input();
    cout << "Your s2 input is: ";
    s2.output();
    cout << endl;
    
    s1 = s2;
    cout << "Your final array is: ";
    s1.output();
}

void MyStr::input()
{
    cout << "Please enter your array: ";
    
    // Use a temporary buffer to read the input
    char buffer[100];
    cin.getline(buffer, sizeof(buffer));

    delete[] str;
    
    str = new char[strlen(buffer) + 1];
    strcpy(str, buffer);
    length = strlen(str);
}

MyStr::MyStr():capacity(100),length(0)
{
    str = new char[capacity];
    
}

MyStr::~MyStr(){
    delete[] str;
    str = nullptr;
}

MyStr::MyStr(const char *ptr):capacity(100){
    length = strlen(ptr);
    
    if(capacity < length)
    {
        str = new char[length];
    }
    
    strcpy(str, ptr);
    length = strlen(str);
}

MyStr::MyStr(const MyStr& obj):capacity(obj.capacity),length(obj.length)
{
    str = new char[capacity];
    strcpy(str, obj.str);
}

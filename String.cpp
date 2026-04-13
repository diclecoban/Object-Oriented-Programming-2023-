#include <iostream>
#include <cstring>
using namespace std;

class MyString{
private:
    char* array;
    int length;
public:
    MyString();
    MyString(const char* ptr);
    MyString(const MyString& tempObj);
    ~MyString();
    MyString& operator=(const MyString& RsideObj);
    MyString& operator+=(const MyString& RsideObj);
    void output() const;
};

MyString::MyString():length(0){
    array = nullptr;
}

MyString::MyString(const char* ptr)
/* 1. Uzunluğu ptr'ın uzunluğu belirledim.
   2. classta tanımladığım array için new fonksiyonu ile yer açtım.
   3. ptr'ın içindekini arraye attım */

{
    length = strlen(ptr);
    array = new char[length+1];
    strcpy(array, ptr);
}

MyString::MyString(const MyString& TempObj)
{
    if(length != 0)
    {
        delete[] array;
    }
    
    length = TempObj.length;
    array = new char[length+1];
    strcpy(array,TempObj.array);
    
}

MyString:: ~MyString()
{
    delete[] array;
    array = nullptr;
}

void MyString::output() const
{
    
    cout << "Your string is: ";
    for(int i=0; i<length; i++)
    {
        cout<<array[i];
    }
    
}

MyString& MyString::operator=(const MyString& RsideObj)
{
    if(this == &RsideObj)
    {
        return *this;
    }
    if(length != 0)
    {
        delete[] array;
    }
    else
    {
        length = RsideObj.length;
        array = new char[length+1];
        strcpy(array,RsideObj.array);
    }
    
    return *this;
}

MyString& MyString::operator+=(const MyString& RsideObj)
{
     if(length == 0)
     {
         length = RsideObj.length;
         array = new char[length+1];
         strcpy(array,RsideObj.array);
     }
    else
    {
        MyString temp(*this);
        length = length + RsideObj.length;
        delete[] array;
        array = new char[length+1];
        strcpy(array,temp.array);
        strcat(array,RsideObj.array);
    }
    
    return *this;
}

int main()
{
    MyString s1("World"), s2("Hello");
    
    
    MyString s3(s2);
    s1 += s2;
    s1.output();
}

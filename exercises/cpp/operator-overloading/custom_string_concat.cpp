#include<iostream>
#include<cstring>
using namespace std;

class MyStr
{
private:
    char *MyString;
    int length;
public:
    MyStr();
    MyStr(const char *str);//parametreli constructor
    MyStr(const MyStr& copyStr);//copy constructor
    ~MyStr();//destructor
    int Length() const {return length;};
    void GetString();
    MyStr& operator=(const MyStr& assingStr);
    MyStr& operator+=(const MyStr& other);
};

MyStr::MyStr(){
    MyString = nullptr;
    length=0;
    }
MyStr::MyStr(const char *str)
{
    length = strlen(str);
    MyString = new char [length+1];
    strcpy(MyString,str);

}

MyStr::MyStr (const MyStr& copyStr){
    if (copyStr.length!=0)
    {
        length = copyStr.Length();
        MyString = new char [length + 1];
        strcpy(MyString,copyStr.MyString);
    }
    else{
        MyString = nullptr;
        length = 0;
    }
  
}

MyStr& MyStr::operator=(const MyStr& assignStr){

    if (this != &assignStr){
        delete[] MyString;
        length = assignStr.Length();
        MyString = new char[length+1];
        strcpy(MyString,assignStr.MyString);
    }
    return *this;
}
MyStr& MyStr::operator+=(const MyStr& other) {
    if (length == 0) {
        length = other.length;
        MyString = new char[length + 1];
        strcpy(MyString, other.MyString);
    } else {
        MyStr temp(*this);
        length = length + other.length;
        delete[] MyString;
        MyString = new char[length+1];
        strcpy(MyString, temp.MyString);
        strcat(MyString,other.MyString);
    }

    return *this;
}





void MyStr::GetString(){
    cout << MyString;
}

MyStr::~MyStr()
{
    delete[] MyString;
    MyString = nullptr;
}
int main(){
    MyStr s1, s2("Helloo ");
    int length=s2.Length();
    for (int i=0; i<length; ++i){
        s1+=s2;
    }
        
    
    MyStr s3(s2);
    s1.GetString();

    return 0;
}

#include <iostream>
#include <vector>
using namespace std;

bool isArranged(vector<int> v);

int main()
{
    
    vector<int> v;
    cout << "Please enter a group of numbers: " << endl;
    
    for(int i=0; i<v.size()-1; ++i)
    {
        int num;
        cin >> num;
        v.push_back(num);
    }
    
    if (isArranged(v))
    {
        cout << "Congrats! It's arranged." << endl;
    }
    else
    {
        cout << "It's not arranged as expected." << endl;
    }
    
    return 0;
}

bool isArranged(vector<int> v)
{
    for(int i=0; i<v.size()-1; ++i)
    {
        if(v[i] > v[i + 1])
        {
            return false;
        }
    }
    return true;
}

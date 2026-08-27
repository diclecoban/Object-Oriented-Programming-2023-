#include <iostream>
#include <vector>
using namespace std;

bool isArranged(vector<int> v);

int main()
{
    
    int count;
    cout << "How many numbers will you enter? ";
    cin >> count;

    vector<int> v;
    cout << "Please enter " << count << " numbers: " << endl;

    for(int i = 0; i < count; ++i)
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
    for(size_t i = 0; i + 1 < v.size(); ++i)
    {
        if(v[i] > v[i + 1])
        {
            return false;
        }
    }
    return true;
}

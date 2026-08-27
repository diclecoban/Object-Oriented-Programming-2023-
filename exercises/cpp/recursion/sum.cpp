#include <iostream>
using namespace std;

int sumOfArray(int array[], int size)
{
    if(size == 0)
    {
        return 0;
    }
    
    return array[size-1] + sumOfArray(array, size-1);
    // 4 + (3 + 2 + 1 + 0) parantez içi sumOfArray'e tekrar girişi.
}

int main()
{
    int array[4] = {1,2,3,4};
    int solution;
    
    solution = sumOfArray(array,4);
    cout << "The sum of this array is: " << solution << endl;
}



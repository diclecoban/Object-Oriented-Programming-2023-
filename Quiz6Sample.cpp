#include <iostream>
#include <vector>
using namespace std;

int BinarySearch(std::vector<int>& array, int target)
{
    int left = 0;
    int right = array.size() - 1;
    int mid = left + (right-left)/2;
    
    while(left<=right)
    {
        if(array[mid] == target)
        {
            return mid;
        }
        else if(array[mid] < target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
        
        return -1;
}
    
    
int main()
{
    vector<int> Sarray = {1,2,3,4,5};
 int solution = BinarySearch(Sarray,4);
 cout<<"Your target is: " << solution << endl;
}

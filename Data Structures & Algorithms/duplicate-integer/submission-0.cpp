#include <unordered_set>
using namespace std;

class Solution {
public:
    bool hasDuplicate(vector<int>& nums) 
    {
        unordered_set<int> unique_set;

        for (const int& val: nums)
        {
            if (unique_set.contains(val))
            {
                return true;
            }
            unique_set.insert(val);
        }

        return false;
    }
};
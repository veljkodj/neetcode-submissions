#include <unordered_map>
#include <vector>

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) 
    {
        std::vector<int> result;
        result.reserve(2);

        // element, index
        std::unordered_map<size_t, size_t> my_map;

        for (size_t i = 0; i < nums.size(); i++)
        {
            size_t counterpart = target - nums[i];

            if (my_map.contains(counterpart))
            {
                result.push_back(my_map[counterpart]);
                result.push_back(i);
                break;
            }

            my_map[nums[i]] = i;
        }

        return result;
    }
};

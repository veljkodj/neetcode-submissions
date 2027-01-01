class Solution {
   public:
    int search(vector<int>& nums, int target) {
        if (nums.empty()) 
        {
            return -1;
        }

        int start = 0;
        int end = nums.size() - 1;

        while (start <= end) 
        {
            int toSearch = (start + end) / 2;

            if (target > nums[toSearch]) 
            {
                start = toSearch + 1;
            } 
            else if (target < nums[toSearch]) 
            {
                end = toSearch - 1;
            } 
            else 
            {
                return toSearch;
            }
        }

        return -1;
    }
};

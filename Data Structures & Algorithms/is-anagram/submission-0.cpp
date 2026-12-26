#include <unordered_map>
#include <string>

using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) 
    {
        if (s.size() != t.size())
        {
            return false;
        }

        unordered_map<char, int> character_count;

        for (size_t i = 0; i < s.size(); i++)
        {
            character_count[s[i]]++;
            character_count[t[i]]--;
        }

        for (const auto& [character, count] : character_count)
        {
            if (count != 0)
            {
                return false;
            }
        }

        return true;
    }
};

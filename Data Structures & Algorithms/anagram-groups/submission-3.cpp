class Solution {
public:
    std::string calculateHashKey(const std::string& str)
    {
        std::array<size_t, 26> charCount{};

        for (const char& c: str)
        {
            charCount[static_cast<unsigned char>(c) - static_cast<unsigned char>('a')]++;
        }

        std::ostringstream result{};

        for (const size_t& count: charCount)
        {
            result << count << "-";
        }

        return result.str();

    }

    vector<vector<string>> groupAnagrams(vector<string>& strs) 
    {
        unordered_map<string, vector<string>> map;

        for (const string& str: strs)
        {
            map[calculateHashKey(str)].push_back(str);
        }

        vector<vector<string>> result;

        for (const auto& [key,value]:map)
        {
            result.push_back(std::move(value));
        }

        return result;
    }

};

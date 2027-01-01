class Solution {
   public:
    static constexpr char SEPARATOR = '#';

    string encode(vector<string>& strs) {
        std::string result;

        for (auto& str : strs) {
            result += std::to_string(str.size()) + SEPARATOR + std::move(str);
        }

        return result;
    }

    vector<string> decode(string s) {
        vector<string> result;

        for (size_t i = 0; i < s.size();) {
            std::string stringified_number;

            while (s[i] != SEPARATOR) {
                stringified_number += s[i++];
            }
            i++;

            size_t number = std::stoi(stringified_number);

            result.push_back(s.substr(i, number));

            i += number;
        }

        return result;
    }
};

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        std::unordered_map<std::string, std::vector<std::string>> groups;
        groups.reserve(strs.size());

        std::array<int, 26> counts{};
        std::string key;

        for (const std::string& s : strs) {
            counts.fill(0);
            for (unsigned char c : s) {
                counts[c - static_cast<unsigned char>('a')]++;
            }

            // Delimiters avoid collisions like [11, 0, ...] vs [1, 1, ...]
            key.clear();
            for (int count : counts) {
                key.push_back('#');
                key += std::to_string(count);
            }

            groups[key].push_back(s);
        }

        std::vector<std::vector<std::string>> res;
        res.reserve(groups.size());
        for (auto& [_, bucket] : groups) {
            res.push_back(std::move(bucket));
        }
        return res;
    }
};

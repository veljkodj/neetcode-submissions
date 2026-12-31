class Solution {
   public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        struct ArrayHash {
            size_t operator()(const std::array<int, 26>& counts) const noexcept {
                size_t h = 0;
                for (int c : counts) {
                    h = h * 1315423911u + static_cast<size_t>(c) + 0x9e3779b9u;
                }
                return h;
            }
        };

        std::unordered_map<std::array<int, 26>, std::vector<std::string>, ArrayHash> groups;
        groups.reserve(strs.size());

        for (const std::string& str : strs) {
            std::array<int, 26> counts{};
            for (unsigned char c : str) {
                if (c < 'a' || c > 'z') {
                    return {};
                }
                ++counts[c - 'a'];
            }

            auto [it, _] = groups.try_emplace(counts);
            it->second.push_back(str);
        }

        std::vector<std::vector<std::string>> result;
        result.reserve(groups.size());
        for (auto& [_, bucket] : groups) {
            result.push_back(std::move(bucket));
        }
        return result;
    }
};

class Solution {
   public:
    std::optional<std::uint8_t> alphabetDistance(char c) {
        unsigned char uc = static_cast<unsigned char>(c);

        if (uc < static_cast<unsigned char>('a') || uc > static_cast<unsigned char>('z')) {
            return std::nullopt;
        }

        return static_cast<std::uint8_t>(uc - static_cast<unsigned char>('a'));
    };

    std::optional<std::string> calculateHashKey(const std::string& str) {
        std::array<size_t, 26> charCount{};

        for (const char& c : str) {
            auto ad = alphabetDistance(c);

            if (!ad.has_value()) {
                return std::nullopt;
            }

            charCount[static_cast<size_t>(ad.value())]++;
        }

        std::string key;
        key.reserve(100);

        for (const size_t& count : charCount) {
            key += std::to_string(count);
            key.push_back('-');
        }

        return key;
    }
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        std::unordered_map<std::string, std::vector<std::string>> hashKeyToStringsMap;

        for (const std::string& str : strs) {
            auto hashKey = calculateHashKey(str);
            if (!hashKey.has_value()) {
                return {};
            }

            if (hashKeyToStringsMap.find(hashKey.value()) == hashKeyToStringsMap.end()) {
                hashKeyToStringsMap[hashKey.value()].reserve(strs.size());
            }

            hashKeyToStringsMap[hashKey.value()].push_back(str);
        }

        std::vector<std::vector<std::string>> result;

        result.reserve(hashKeyToStringsMap.size());

        for (auto& [key, vector] : hashKeyToStringsMap) {
            result.push_back(std::move(vector));
        }

        return result;
    }
};

class Solution {
   public:
    std::optional<std::uint8_t> getUnsignedIntRepresentation(char c) {
        unsigned char uc = static_cast<unsigned char>(c);

        if (uc >= static_cast<unsigned char>('a') && uc <= static_cast<unsigned char>('z')) {
            uc -= 32;
        }

        if (uc >= static_cast<unsigned char>('A') && uc <= static_cast<unsigned char>('Z')) {
            return static_cast<std::uint8_t>(uc - static_cast<unsigned char>('A'));
        }

        if (uc >= static_cast<unsigned char>('0') && uc <= static_cast<unsigned char>('9')) {
            return static_cast<std::uint8_t>(uc);
        }

        return nullopt;
    }

    bool isPalindrome(string s) {
        int start = 0;
        int end = s.size() - 1;

        while (start < end) {
            std::optional<std::uint8_t> leftChar = getUnsignedIntRepresentation(s[start]);
            std::optional<std::uint8_t> rightChar = getUnsignedIntRepresentation(s[end]);

            while (!leftChar.has_value() && start < s.size()) {
                leftChar = getUnsignedIntRepresentation(s[++start]);
            }

            while (!rightChar.has_value() && end >= 0) {
                rightChar = getUnsignedIntRepresentation(s[--end]);
            }

            if (start < end && leftChar.value() != rightChar.value()) {
                return false;
            }

            start++;
            end--;
        }

        return true;
    }
};

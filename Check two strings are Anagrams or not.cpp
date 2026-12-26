#include <algorithm>
#include <array>
#include <climits>
#include <cstddef>
#include <string>
#include <string_view>

// Sorting: O(n log n) time, O(n) space for the copies.
// Compare exact bytes, including spaces and letter case.
bool areanagram(std::string str1, std::string str2)
{
    if (str1.size() != str2.size()) return false;

    std::sort(str1.begin(), str1.end());
    std::sort(str2.begin(), str2.end());
    return str1 == str2;
}

// Two strings are permutations if every byte occurs equally often.
// Counting takes O(n) time and constant space for a fixed alphabet.
bool isPermutation(std::string_view first, std::string_view second)
{
    if (first.size() != second.size()) return false;

    std::array<std::size_t, UCHAR_MAX + 1> counts{};
    for (char ch : first) ++counts[static_cast<unsigned char>(ch)];
    for (char byte : second) {
        const auto ch = static_cast<unsigned char>(byte);
        if (counts[ch] == 0) return false;
        --counts[ch];
    }
    return true;
}

// Keep the C-string version of the anagram check.
bool areanagrams(const char* str1, const char* str2)
{
    return str1 && str2 && isPermutation(str1, str2);
}

// A pangram contains every English letter at least once, in either case.
bool isPangram(const std::string& text)
{
    std::array<bool, 26> seen{};
    for (char ch : text) {
        if (ch >= 'a' && ch <= 'z') seen[ch - 'a'] = true;
        if (ch >= 'A' && ch <= 'Z') seen[ch - 'A'] = true;
    }
    return std::all_of(seen.begin(), seen.end(), [](bool present) {
        return present;
    });
}

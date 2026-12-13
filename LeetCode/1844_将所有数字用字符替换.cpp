// 1844_将所有数字用字符替换.cpp
#include "stdafx.h"
ustd

class Solution {
public:
    string replaceDigits(string s) {
        string result;
        for (size_t i = 1; i < s.size(); i += 2)
        {
            result += s[i - 1];
            result += static_cast<char>(s[i - 1] + s[i] - '0');
        }
        if (s.size() & 1)
        {
            result += s[s.size() - 1];
        }
        return result;
    }
};


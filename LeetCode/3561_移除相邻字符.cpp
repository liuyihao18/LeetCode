// 3561_ÒÆ³ıÏàÁÚ×Ö·û.cpp
#include "stdafx.h"
ustd

class Solution {
    bool isAdjacent(char a, char b) {
        if (abs(a - b) == 1) {
            return true;
        }
        if (a == 'a' && b == 'z'
            || a == 'z' && b == 'a') {
            return true;
        }
        return false;
    }
public:
    string resultingString(string s) {
        if (s.size() < 2) {
            return s;
        }
        size_t n = s.size();
        size_t index = 1;
        string result = s.substr(0, 1);
        while (index < n) {
            if (isAdjacent(result.back(), s[index])) {
                result.pop_back();
                if (result.empty()) {
                    if (index + 1 < n) {
                        result.push_back(s[index + 1]);
                    }
                    index += 2;
                }
                else {
                    index += 1;
                }
            }
            else {
                result.push_back(s[index]);
                index += 1;
            }
        }
        return result;
    }
};

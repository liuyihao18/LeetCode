// 2124_检查是否所有A都在B之前.cpp
#include "stdafx.h"
ustd

class Solution {
public:
    bool checkString(string s) {
        int lastA = -1;
        int firstB = -1;
        for (int i = 0, n = static_cast<int>(s.size()); i < n; i++) 
        {
            if (s[i] == 'a')
            {
                lastA = i;
            }
            else if (s[i] == 'b' && firstB == -1)
            {
                firstB = i;
            }
        }
        return lastA == -1 || firstB == -1 || lastA < firstB;
    }
};

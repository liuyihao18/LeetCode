// 3732_一次替换后的三元素最大乘积.cpp
#include "stdafx.h"
ustd

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long maxAbs1 = 0, maxAbs2 = 0;
        for (const long long num: nums) {
            if (const long long absNum = abs(num);
                absNum > maxAbs1)
            {
                maxAbs2 = maxAbs1;
                maxAbs1 = absNum;
            }
            else if (absNum > maxAbs2) 
            {
                maxAbs2 = absNum;
            }
        }
        return maxAbs1 * maxAbs2 * 1e5;
    }
};

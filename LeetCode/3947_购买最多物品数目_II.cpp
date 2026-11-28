// 3947_购买最多物品数目_II.cpp
#include "stdafx.h"
ustd

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int maxFactor = ranges::max_element(items,
            [](const vector<int>& item1, const vector<int>& item2) {
                return item1[0] < item2[0];
            })->at(0);
        vector<int> gains(maxFactor + 1, 0);
        for (const vector<int>& item : items)
        {
            gains[item[0]]++;
        }
        for (int factor = 1; factor <= maxFactor; factor++)
        {
            for (int multiple = factor * 2; multiple <= maxFactor; multiple += factor)
            {
                gains[factor] += gains[multiple];
            }
        }
        ranges::sort(items,
            [](const vector<int>& item1, const vector<int>& item2) {
                return item1[1] < item2[1];
            }
        );
        const int minPrice = items[0][1];
        int result = 0;
        for (const vector<int>& item : items)
        {
            const int factor = item[0], price = item[1];
            if (price > 2 * minPrice)
            {
                break;
            }
            const int take = min(budget / price, gains[factor] - 1);
            result += 2 * take;
            budget -= take * price;
        }
        result += budget / minPrice;
        return result;
    }
};

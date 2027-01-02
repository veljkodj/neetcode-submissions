class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        if (prices.size() < 2) {
            return 0;
        }

        int max_profit = 0, buy = 0, sell = 1;

        while (sell < prices.size()) {
            if (prices[buy] < prices[sell]) {
                max_profit = std::max(max_profit, prices[sell] - prices[buy]);
            } else {
                buy = sell;
            }
            sell++;
        }

        return max_profit;
    }
};

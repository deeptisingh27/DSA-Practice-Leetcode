class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        long long min_price = 2e18;

        for (const auto& item : items) {
            freq[item[0]]++;
            min_price = min(min_price, (long long)item[1]);
        }

        // Count how many items have a factor divisible by f
        vector<int> div_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= n; multiple += f) {
                div_count[f] += freq[multiple];
            }
        }

        // Group available 2-item bundles by price: (price, count)
        vector<pair<long long, long long>> bundles;
        bundles.reserve(n);
        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            long long free_opportunities = div_count[f] - 1;
            if (free_opportunities > 0 && p < 2 * min_price) {
                bundles.push_back({p, free_opportunities});
            }
        }

        sort(bundles.begin(), bundles.end());

        long long rem_budget = budget;
        long long current_items = 0;
        // Option 0: Buy 0 bundles, spend everything on the cheapest single item
        long long ans = rem_budget / min_price;

        for (auto& [price, count] : bundles) {
            if (rem_budget < price) break;

            long long can_buy = min(count, rem_budget / price);
            rem_budget -= can_buy * price;
            current_items += can_buy * 2;

            // Consider stopping bundle purchases here and spending remaining budget on min_price
            ans = max(ans, current_items + rem_budget / min_price);

            // Also consider buying 1 fewer bundle if we bought at least one, 
            // in case trading 1 bundle (price) + leftover for min_price items yields more.
            if (can_buy > 0) {
                long long alt_budget = rem_budget + price;
                long long alt_items = (current_items - 2) + alt_budget / min_price;
                ans = max(ans, alt_items);
            }
        }

        return ans;
    }
};
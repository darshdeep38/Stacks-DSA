class Solution {
public:
    int longestWPI(vector<int>& hours) {
        int n = hours.size();
        vector<int> prefix(n + 1, 0);

        // Step 1: Build prefix sum based on tiring (>8) and non-tiring (<=8) days
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + (hours[i] > 8 ? 1 : -1);
        }

        // Step 2: Use a monotonic decreasing stack
        stack<int> mono;
        for (int i = 0; i < prefix.size(); ++i) {
            if (mono.empty() || prefix[i] < prefix[mono.top()]) {
                mono.push(i);
            }
        }

        // Step 3: Traverse from the end and find longest interval
        int result = 0;
        for (int j = prefix.size() - 1; j >= 0; --j) {
            while (!mono.empty() && prefix[j] > prefix[mono.top()]) {
                result = max(result, j - mono.top());
                mono.pop();
            }
        }

        return result;
    }
};


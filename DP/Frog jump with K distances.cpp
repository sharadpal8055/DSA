# Intuition
A greedy strategy of picking the cheapest immediate jump fails because a slightly more expensive jump now might lead to a much cheaper path later.

Instead, we use **1D bottom-up dynamic programming** where `dp[i]` represents the **minimum total energy required to reach step `i`**. To arrive at step `i`, the frog's last jump must have come from one of the previous `k` steps (`i - 1, i - 2, ..., i - k`, provided the index is $\ge 0$). Therefore, `dp[i]` is simply the minimum over all those reachable previous steps of:
$$\text{dp}[i] = \min_{1 \le j \le k,\ i - j \ge 0} \big(\text{dp}[i - j] + |\text{heights}[i] - \text{heights}[i - j]|\big)$$

# Approach
1. **Initialize DP Table**:
   - Let `n = heights.size()`.
   - Create `vector<int> dp(n, INT_MAX)` and set the base case `dp[0] = 0` (no energy needed to start on step `0`).
2. **Fill Table Bottom-Up (`i = 1` to `n - 1`)**:
   - For each step `i`, check every jump distance `j` from `1` to `k`:
     - If `i - j >= 0`:
       - Compute `cost = dp[i - j] + abs(heights[i] - heights[i - j])`.
       - Update `dp[i] = min(dp[i], cost)`.
3. **Return**: Return `dp[n - 1]`, the minimum energy to reach the last step.

# Complexity
- Time complexity:
$$O(n \cdot k)$$
where $n$ is the number of steps and $k$ is the maximum jump distance. Each of the $n$ states checks at most $k$ previous states in $O(1)$ time.

- Space complexity:
$$O(n)$$
to store the `dp` array of size $n$ (can be reduced to $O(k)$ using a rolling array/deque of the last `k` values, though $O(n)$ is standard and clean for $n \le 10^4$).

# Memory Rule
- **Look Backward in Bottom-Up DP**: Instead of pushing greedily forward from `i`, define `dp[i]` by pulling from all valid previous states `[i - k .. i - 1]` and taking the minimum *cumulative* cost.
- **Initialize Min-DP to `INT_MAX`**: Never initialize a running minimum to `0` when all step costs (`abs(...)`) are non-negative.

# Core Pattern
- **1D Bottom-Up DP (Bounded Lookback / Minimum-Cost Path)**: Computing each state from the best of the last `k` states in $O(n \cdot k)$ time.

# Code
```cpp []
class Solution {
public:
    int frogJump(vector<int>& heights, int k) {
        int n = heights.size();
        vector<int> dp(n, INT_MAX);
        dp[0] = 0;

        for (int i = 1; i < n; i++) {
            for (int j = 1; j <= k; j++) {
                if (i - j >= 0) {
                    int cost = dp[i - j] + abs(heights[i] - heights[i - j]);
                    dp[i] = min(dp[i], cost);
                }
            }
        }

        return dp[n - 1];
    }
};
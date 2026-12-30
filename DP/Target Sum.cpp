class Solution {
public:
vector<vector<int>>dp;
    int solve(vector<int>& nums, int targetsum, int idx) {
        if(targetsum<0) return 0;

        if (idx == nums.size()) {
            return targetsum == 0 ? 1 : 0;
        }
        if(dp[idx][targetsum]!=-1) return dp[idx][targetsum];
        int take = solve(nums, targetsum - nums[idx], idx + 1);
        int skip = solve(nums, targetsum, idx + 1);
        return dp[idx][targetsum]= take + skip;
    }
    int findTargetSumWays(vector<int>& nums, int target) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if(abs(target)>total||(total + target)%2!=0) return 0;
        int targetsum = (total + target) / 2;
        
        dp.assign(nums.size(),vector<int>(targetsum+1,-1));
        return solve(nums, targetsum, 0);
    }
};
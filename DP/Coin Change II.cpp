class Solution {
public:
    int change(int amount, vector<int>& coins) {
        vector<unsigned long long>dp(amount+1,0);
        dp[0]=1;
        for(int c:coins){
            for(int s=c;s<=amount;s++){
                dp[s]+=dp[s-c];
            }
        }
        return static_cast<int>(dp[amount]);
        
    }
};
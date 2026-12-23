class Solution {
public:
int t[71][71][71];
    int solve(vector<vector<int>>& grid, int row, int col1, int col2) {
        
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;
        if (row>=m) {
            return 0;
        }
        if(t[row][col1][col2]!=-1) return t[row][col1][col2];
        int cherry=grid[row][col1];
        if(col1!=col2){
            cherry+=grid[row][col2];
        }
        for (int shift = -1; shift <= 1; shift++) {
            for (int shift2 = -1; shift2 <= 1; shift2++) {
                int newcol1=col1+shift;
                int newcol2=col2+shift2;
                int newrow=row+1;
                if(newcol1<n&&newcol2<n&&newcol1>=0&&newcol2>=0)
                ans=max(ans,solve(grid,newrow,newcol1,newcol2));
            }
        }
        return t[row][col1][col2]= ans+cherry;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        memset(t,-1,sizeof(t));
        return  solve(grid, 0, 0, n - 1);
        
    }
};
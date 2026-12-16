class Solution {
public:

    int up(int i,int j,vector<vector<int>> &dp,vector<vector<int>> &grid){
        int n=grid.size();
        int m=grid[0].size();
        if(i<0 || j<0 || i>=n || j>=m || grid[i][j]==0 ) return 0;
        if(dp[i][j]!=-1) return dp[i][j];
        int one=up(i-1,j,dp,grid);
        int two=up(i-1,j+1,dp,grid);
        int three=up(i-1,j-1,dp,grid);

        return dp[i][j]=min(one,min(two,three))+1;
    }

    int down(int i,int j,vector<vector<int>> &dp,vector<vector<int>> &grid){
        int n=grid.size();
        int m=grid[0].size();
        if(i<0 || j<0 || i>=n || j>=m || grid[i][j]==0 ) return 0;
        if(dp[i][j]!=-1) return dp[i][j];

        int one=down(i+1,j,dp,grid);
        int two=down(i+1,j+1,dp,grid);
        int three=down(i+1,j-1,dp,grid);

        return dp[i][j]=min(one,min(two,three))+1;
    }

    int countPyramids(vector<vector<int>>& grid) {
        // the most basic approach i can think of is the one in which i count the inverted pyraminds seperately 
        int n=grid.size();
        int m=grid[0].size();

        vector<vector<int>> upright(n,vector<int>(m,-1)); // this is the dp array for storing the max height of pyramid starting from this cell

        vector<vector<int>> inverted(n,vector<int>(m,-1)); 

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==1){
                    int one=down(i,j,upright,grid);
                    int two=up(i,j,inverted,grid);
                }
            }
        }
        int sum=0;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(upright[i][j]!=-1){
                    int h=upright[i][j];
                    sum+=(h-1);
                }
                if(inverted[i][j]!=-1){
                    int h=inverted[i][j];
                    sum+=(h-1);
                }
            }
        }
        return sum;
    }
};

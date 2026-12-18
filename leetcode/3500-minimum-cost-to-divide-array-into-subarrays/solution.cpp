class Solution {
public:
    // i intially took count as my state for dp which tracked what is the number of subarray i am on
    // but we dont actually need to track this because when we expand the formula 
    // (pre_nums[r]+count*k) * (pre_cost[r]-pre_cost[i-1]) == > pre_nums[r] * (pre_cost[r]-pre_cost[i-1]) + suffix_cost(i to n-1) ..... every increase in count adding the element of cost (i to n-1 ) one more time to our final ans 

    long long partition(int i,int &k,vector<long long> &pre_nums,vector<long long> &pre_cost,vector<long long> &dp){
        int n=pre_nums.size();
        if(i==n) return 0;
        if(dp[i]!=-1) return dp[i];

        long long prev_cost= (i>0) ? pre_cost[i-1] : 0;
        long long suffix_cost=pre_cost[n-1]-prev_cost;
        long long ans=1e18;
        for(int r=i;r<n;r++){
            long long sub_cost = pre_cost[r] - prev_cost;
            long long current = pre_nums[r] * sub_cost + partition(r + 1, k, pre_nums, pre_cost, dp);
            if(current<ans){
                ans=current;
                //cout<<"ans changed at this point where r = "<<r<<" and ans is : "<<ans<<endl;
            }
        }
        return dp[i]=ans + 1LL * k * suffix_cost;
    }

    vector<long long> prefix_sum(vector<int> &nums){
        int n=nums.size();
        vector<long long> arr(n,0);
        arr[0]=nums[0];
        for(int i=1;i<n;i++){
            arr[i]=nums[i]+arr[i-1];
        }
        return arr;
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n=nums.size();
        vector<long long> pre_nums=prefix_sum(nums);
        vector<long long> pre_cost=prefix_sum(cost);
        vector<long long> dp(n,-1);

        return partition(0,k,pre_nums,pre_cost,dp);

    }
};

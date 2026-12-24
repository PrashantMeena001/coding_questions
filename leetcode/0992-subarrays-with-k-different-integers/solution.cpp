class Solution {
public:

    int helper(vector<int> &nums,int k){
        int n=nums.size();
        int l=0 , r=0 , count=0 ;
        unordered_map<int,int> mp; //(val,occurance)
        while(r<n){
            mp[nums[r]]++;
            while(mp.size()>k){
                mp[nums[l]]--;
                if(mp[nums[l]]==0) mp.erase(nums[l]);
                l++;
            }
            count+=(r-l+1);
            r++;
        }
        return count;
    }

    int subarraysWithKDistinct(vector<int>& nums, int k) {
        // this will also follow the pattern of binary subarrayv sum of sliding window 
        // this time it will use map data structure
        return helper(nums,k)-helper(nums,k-1);
    }
};

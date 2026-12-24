class Solution {
public:

    long long count(int k,vector<int> &nums){
        int l=0;
        int r=0;
        int n=nums.size();
        unordered_map<int,int> mp;
        long long sum=0;
        while(r<n){
            mp[nums[r]]++;
            while(mp.size()>k){
                mp[nums[l]]--;
                if(mp[nums[l]]==0) mp.erase(nums[l]);
                l++;
            }
            sum+=(r-l+1);
            r++;
        }
        return sum;
    }

    long long binary(int l,int r,long long mid,vector<int> &nums){
        if(l>r) return -1;
        long long k=((r-l)/2)+l;
        if(count(k,nums)<mid) return binary(k+1,r,mid,nums);
        else{
            long long pos=binary(l,k-1,mid,nums);
            return (pos==-1) ? k : pos;
        }
        return -1;
    }

    int medianOfUniquenessArray(vector<int>& nums) {
        //i will try the brute force first in which i am sure that i will get the TLE 
        int n=nums.size();
        long long total = 1LL * n * (n + 1) / 2;
        long long mid = (total + 1) / 2;
        //cout<<"value of mid is : "<<mid<<endl;

        // now the tle which we were getting is because of the linear search of k 
        // now we can see that , we want k (count(k)) thus we can binary search here 
        // the biggest learning i got from this example is to keep the track of varible dtype we are using 
        // mid is defined as long long but passed as int to binary fucntion thus on larger test cases , that will
        // truncate the mid and assign it some random value which will give us the wrong ans as we saw
        return binary(1,n,mid,nums);
    }
};

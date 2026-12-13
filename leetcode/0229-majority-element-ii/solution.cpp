class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        // the good part of this problem is that it can be interpreted that we cant have more than 2 elements in our ans 
        // now we can use some method to do in O(1) space and O(n) time 

        int m=nums.size()/3;
        int maj1=-1e9;
        int maj2=-1e9;

        int count1=0;
        int count2=0;

        for(int i=0;i<nums.size();i++){
            if(nums[i]==maj1) count1++;
            else if(nums[i]==maj2) count2++;
            else if(count1==0){
                maj1=nums[i];
                count1=1;
            }else if(count2==0){
                maj2=nums[i];
                count2=1;
            }else {
                count1--; count2--;
            }
        }

        //checking step
        count1=0; count2=0;
        for(int i=0;i<nums.size();i++){
            if(nums[i]==maj1 && maj1!=-1e9) count1++;
            else if(nums[i]==maj2 && maj2!=-1e9) count2++;
        }
        cout<<"majority 1 is : "<<maj1<<" and 2 is : "<<maj2;
        if(count1>m && count2>m) return {maj1,maj2};
        else if(count1>m) return {maj1};
        else if (count2>m)return {maj2};
        return {};
    }
};


class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n=nums.size();
        int count=0;
        int maxi=0;
        int start=0;
        int end=-1;
        vector<int> nums1=nums;
        vector<int> nums2=nums;
        //traversing forward for longest non decreasing subarray
        for(int i=0;i<n;i++){
            if(i>0 && nums1[i]<nums1[i-1]){
                count++;
                if(count==1){
                    nums1[i]=nums1[i-1];
                    maxi=max(maxi,i-start+1);
                    end=i; //storing the index where i increased the count and changed nums1 , so that i can start my loop again from this point if count goes to 2

                    // i am doing this beacuse it can happen that the original value at this index is actaully contributing to final ans , so we need to get it back and start loop from this point 

                    //example -- > [7,-3,2,6,1] ;
                    continue;
                }

                maxi=max(maxi,i-start);
                i=end;
                nums1[i]=nums[i];
                start=i;
                count=0;
            }
            else maxi=max(maxi,i-start+1);
        }
        start=nums.size()-1;
        count=0;
        //cout<<"start value for now is :"<<start<<endl;
        //cout<<"max value for now is : "<<maxi<<endl;
        //traversing backwards for longest non increasing subarray
        for(int i=n-1;i>=0;i--){
            if(i<n-1 && nums2[i]>nums2[i+1]){
                count++;
                if(count==1){
                    nums2[i]=nums2[i+1];
                    maxi=max(maxi,start-i+1);
                    end=i;
                    //cout<<"start value "<<start<<" ";
                    continue;
                }

                maxi=max(maxi,start-i);
                i=end;
                nums2[i]=nums[i];
                start=i;
                //cout<<"start val after change : "<<start<<" with i be : "<<i<<endl;
                count=0;
            }
            else maxi=max(maxi,start-i+1);
        }
        return maxi;
    }
};

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n=nums.size();
        vector<int> nums1=nums;
        vector<int> nums2=nums;

        int start=0;
        int end=-1;
        int maxi=0;
        int count=0;
        int diff=-1e9;
        //forward pass
        for(int i=0;i<n;i++){
            if(i>0 && diff==-1e9){
                diff=nums1[i]-nums1[i-1];
                continue;
            }
            if(i>0 && nums1[i]-nums1[i-1]!=diff){
                count++;
                if(count==1){
                    nums1[i]=nums1[i-1]+diff;
                    maxi=max(maxi,i-start+1);
                    end=i;
                    continue;
                }

                maxi=max(maxi,i-start);
                i=end;
                start=i-1;
                //cout<<"start change in forward psss is : "<<start<<endl;
                count=0;
                //diff=-1e9;
                nums1[i]=nums[i];
                diff=nums1[i]-nums1[i-1];
            }else maxi=max(maxi,i-start+1);
        }
        //cout<<"maxi after forward pass is : "<<maxi<<endl;

        //now comes the backward pass 
        start=n-1;
        count=0;
        diff=-1e9;
        end=-1;

        for(int i=n-1;i>=0;i--){
            if(i<n-1 && diff==-1e9){
                diff=nums2[i]-nums2[i+1];
                //cout<<"diff updates at i = "<<i<<endl;
                continue;
            }
            if(i<n-1 && nums2[i]-nums2[i+1]!=diff){
                count++;
                if(count==1){
                    nums2[i]=nums2[i+1]+diff;
                    maxi=max(maxi,start-i+1);
                    //cout<<"maxi changed in back pass when count==1 at i = "<<i<<endl;
                    end=i;
                    continue;
                }

                maxi=max(maxi,start-i);
                //cout<<"maxi changed in back pass when count==2 at i = "<<i<<endl;
                i=end;
                start=i+1;
                //cout<<"start change in backward pass is : "<<start<<endl;
                count=0;
                //diff=-1e9;
                nums2[i]=nums[i];
                diff=nums2[i]-nums2[i+1];
            }else{
                maxi=max(maxi,start-i+1);
                //cout<<"maxi changed in back pass at i = "<<i<<endl;
            }
        }
        //cout<<"maxi after backward pass is : "<<maxi<<endl;
        return maxi;
    }
};

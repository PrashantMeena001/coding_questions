class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        // this is very good problem and the dp solution wont work here cause of constraints 
        // the main intution of this problem is such that the character i am targeting to replace has some charcter available to be replaced in ...((matched left)_i_(matched right)) ---> this is for s , so this i should have some charcters in t as (matched left)_(some chars)_(matched_right) --> this is t


        int n=s.size();
        int m=t.size();

        vector<int> left_starting_index(n,1e9);
        vector<int> right_starting_index(n,-1e9);
        
        //now it is time to fill in these arrays
        for(int i=0;i<n;i++){
            int j=(i>0) ? left_starting_index[i-1] : 0;
            while(j<m && t[j]!=s[i]) j++;
            if(j>=m) break;
            left_starting_index[i]=j+1; 
        }

        for(int i=n-1;i>=0;i--){
            int j=(i<n-1) ? right_starting_index[i+1] : m-1;
            while(j>=0 && t[j]!=s[i]) j--;
            if(j<0) break;
            right_starting_index[i]=j-1;
        }

        //now comes the final condition in which we loook for the i in s that has valid search window 
        //if i happed to find one then i got my answer beacuse i have left and right matched string along with valid search space in between 

        for(int i =0;i<n;i++){
            int left= (i>0) ? left_starting_index[i-1] : 0;
            int right=(i<n-1) ? right_starting_index[i+1] : m-1;

            if(left<=right) return true;
        }
        return false;
    }
};

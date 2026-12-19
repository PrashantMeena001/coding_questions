class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n=s.size();
        int m=sub.size();
        int end=-1;

        //unordered_map<char,vector<char>> mp;
        //just trying to see that pair set works or not 
        set<pair<char,char>> st;

        //precomputation
        // this map can be a max matric of (26+26+10) *(26+26+10)
        //for(int i=0;i<mappings.size();i++) mp[mappings[i][0]].push_back(mappings[i][1]);
        for(int i=0;i<mappings.size();i++) st.insert({mappings[i][0],mappings[i][1]});

        //now comes the actual part of comparing
        for(int i=0;i<n;i++){  // O(n)
            string temp=s.substr(i,min(m,n-i));
            if(temp.size()!=m) continue;
            bool ans=false;
            for(int j=0;j<=m;j++){  //O(m)
                if(j==m) ans=true;
                if(sub[j]!=temp[j]){
                    // if(mp.find(sub[j])!=mp.end()){  //O(62)
                    //     vector<char> arr=mp[sub[j]];
                    //     bool found=false;
                    //     for(int k=0;k<arr.size();k++){   //O(62)
                    //         if(arr[k]==temp[j]){
                    //             found=true;
                    //             break;
                    //         }
                    //     }
                    //     if(found) continue;
                    //     else break;
                    // }else break;
                    if(st.find({sub[j],temp[j]})!=st.end()) continue;
                    else break;
                }else continue;
            }
            if(ans) return true;
        }
        return false;
    }
};

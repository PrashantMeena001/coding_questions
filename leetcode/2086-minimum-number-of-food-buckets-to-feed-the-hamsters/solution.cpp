class Solution {
public:

    int minimumBuckets(string hamsters) {
        // solving this using dp 
        //first we will check that the hamsters are feedable or not 

        int n=hamsters.size();
        if(n==1) return (hamsters[0]=='H') ? -1 : 0 ;
        // for(int i=0;i<n;i++){
        //     if(i==0 && hamsters[i]=='H'){
        //         if(hamsters[i+1]=='H') return -1;
        //     }
        //     else if(i==n-1 && hamsters[i]=='H'){
        //         if(hamsters[i-1]=='H') return -1;
        //     }
        //     else if(hamsters[i]=='H'){
        //         if(hamsters[i-1]=='H' && hamsters[i+1]=='H') return -1;
        //     }
        // }

        // now it is proved that hamsters can be fed
        // now we will be following a simple greedy solution to it 

        int count=0;
        for(int i=0;i<n;i++){
            if(hamsters[i]=='H'){
                if(i==0){
                    if(hamsters[i+1]=='H') return -1;
                    hamsters[i+1]='B';
                    count++;
                    continue;
                }else if(i==n-1){
                    if(hamsters[i-1]=='H') return -1;
                    if(hamsters[i-1]=='.'){
                        count++;
                        hamsters[i-1]='B';
                        continue;
                    }
                }else{
                    if(hamsters[i-1]=='H' && hamsters[i+1]=='H') return -1;
                    if(hamsters[i-1]=='B' || hamsters[i+1]=='B') continue;
                    else if(hamsters[i+1]!='H'){
                        hamsters[i+1]='B';
                        count++;
                        continue;
                    }else{
                        hamsters[i-1]='B';
                        count++;
                        continue;
                    }
                }
            }
        }

        //cout<<"finally the string is : "<<hamsters<<endl;
        return count;
    }
};

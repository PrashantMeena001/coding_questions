class Solution {
public:

    int BFS(int start,vector<vector<int>> &adj,vector<bool> &vis){
        queue<pair<int,int>> q;
        int max_distance=0;
        q.push({start,0});

        while(!q.empty()){
            auto [node,dist]=q.front();
            q.pop();

            for(auto v : adj[node]){
                if(!vis[v]){
                    vis[v]=true;
                    q.push({v,dist+1});
                    max_distance=max(max_distance,dist+1);
                }
            }
        }
        return max_distance;
    }

    int maximumInvitations(vector<int>& favorite) {
        int n=favorite.size();
        vector<vector<int>> adj(n);

        //reversing the graph
        for(int i=0;i<n;i++){
            adj[favorite[i]].push_back(i);
        }

        //now finding the largest cycle and will do the bfs for the cycles which have 2 lenght 
        int longest_cycle_lenght=0;
        int happy_cycle_lenght=0;

        vector<bool> visited(n,false); // this is to keep track of the visited nodes
        for(int i=0;i<n;i++){
            if(!visited[i]){
                unordered_map<int,int> mp ; // {node, count};
                int curr_node=i;
                int curr_node_count=0;

                while(!visited[curr_node]){
                    visited[curr_node]=true;
                    mp[curr_node]=curr_node_count;

                    int next_node=favorite[curr_node];
                    curr_node_count+=1;

                    if(mp.count(next_node)){
                        int cycle_lenght=curr_node_count-mp[next_node];
                        longest_cycle_lenght=max(longest_cycle_lenght,cycle_lenght);

                        if(cycle_lenght==2){
                            vector<bool> visitednodes(n,false);
                            visitednodes[curr_node]=true;
                            visitednodes[next_node]=true;
                            happy_cycle_lenght+=2+BFS(curr_node,adj,visitednodes)+BFS(next_node,adj,visitednodes);
                        }
                        break ;//cycle mil gya toh aage aur kyu dhundhna h 
                    }
                    curr_node=next_node; //else wala case
                }
            }
        }

        return max(happy_cycle_lenght,longest_cycle_lenght);
    }
};

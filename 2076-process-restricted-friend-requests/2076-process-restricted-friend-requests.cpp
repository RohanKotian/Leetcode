class DisJointSet{
    public:
    vector<int> parent, rank;

    DisJointSet(int n){
        rank.assign(n, 1);

        parent.resize(n);
        for(int i=0; i<n; i++){
            parent[i] = i;
        }
    }

    int findParent(int node){
        if(parent[node] == node) return node;

        return parent[node] = findParent(parent[node]);
    }

    void unionByRank(int u, int v){
        int up = findParent(u);
        int vp = findParent(v);

        if(up == vp) return;

        if(rank[up] > rank[vp]){
            rank[up] += rank[vp];
            parent[vp] = up;
        }
        else{
            rank[vp] += rank[up];
            parent[up] = vp;
        }
    }
};
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        
        DisJointSet ds(n);

        vector<bool> res;
        for(vector<int>& req:requests){
            int u = req[0];
            int v = req[1];

            int rootU = ds.findParent(u);
            int rootV = ds.findParent(v);

            bool canBeFriends = true;

            if(rootU != rootV){
                for(auto& restriction:restrictions){
                    int rootX = ds.findParent(restriction[0]);
                    int rootY = ds.findParent(restriction[1]);
                    
                    if((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)){
                        canBeFriends = false;
                        break;
                    }
                }
            }
            
            if(canBeFriends){
                ds.unionByRank(u, v);
            }

            res.push_back(canBeFriends);
        }
        return res;
    }
};
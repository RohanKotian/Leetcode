class Solution {
public:
    int n, m;
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};

    int sr, sc;
    int er, ec;

    void dfs(int r, int c, vector<vector<int>>& land){
        er = max(er, r), ec = max(ec, c);
        land[r][c] = 0;

        for(int k=0; k<4; k++){
            int nr = r + dr[k];
            int nc = c + dc[k];

            if(nr >= 0 && nr < n && nc >= 0 && nc < m && land[nr][nc] == 1){
                dfs(nr, nc, land);
            }
        }
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        n = land.size();
        m = land[0].size();

        vector<vector<int>> res;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(land[i][j] == 1){
                    sr = i, sc = j;
                    er = i, ec = j;
                    dfs(i, j, land);

                    res.push_back({sr, sc, er, ec});
                }
            }
        }
        return res;
    }
};
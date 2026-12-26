// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/39ddc0957ddf60ecc625564c55c1d7e568b1a8d7/400/DFS.cpp
int N, M;
vector<bool> visited(200009);
vector<int> dfs_depth(200009);  // 0 は未訪問、2引数版が深度を保存
vector<vector<int>> G(200009);  // 隣接リスト

// DFS
void dfs(int pos, vector<vector<int>>& G,
         vector<bool>& visited) {  // 今いるpos(i番)から深さ優先探索を行う)
    visited[pos] = true;           // 1以上の数 => 着色
    int x = G[pos].size();
    //============侵入の処理=============

    //==================================
    for (int j = 0; j < x; j++) {
        int nex = G[pos][j];          // posに隣接する頂点.
        if (visited[nex] == false) {  // 未探索のとき
            dfs(nex, G, visited);     // nexに侵入.

        }  // if visited false
    }  // for j

    //============退出の処理=============

    //==================================
}

// DFS木の深さを保存するDFS。初期値 i >= 1（通常1）。
// 訪問判定は従来の visited、深度は dfs_depth から取得する。
// 再探索前には visited と dfs_depth の両方を初期化する。
void dfs(int pos, int i) {  // 今いるpos(i番)から深さ優先探索を行う
    visited[pos] = true;    // 従来のbool着色を維持
    dfs_depth[pos] = i;
    int x = G[pos].size();
    for (int j = 0; j < x; j++) {
        int nex = G[pos][j];  // 現在位置に隣接するやつを順に見る.

        if (visited[nex] == 0) {  // まだ着色されてない

            dfs(nex, i + 1);  // 白ならnexに行く.
            // mymap[nex] = pos;
        }
    }
}
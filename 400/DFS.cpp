// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/f267b337ce660d64e321a184b71b09f3e7540e90/400/DFS.cpp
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

// DFS木の情報。頂点番号は1..n、未到達は parent/depth/tin/tout=-1、subtree_size=0。
struct DFSResult {
    vector<int> parent, depth, tin, tout, order, postorder, subtree_size;
};

// n >= 0。根の候補を順番に探索する。roots の頂点は 1..n。
// graph.size() >= n+1、各辺の行き先も 1..n。時間 O(n+m+roots.size())。
// 再帰を使わず、再帰DFSと同じ隣接リスト順で入退場を処理する。
DFSResult dfs_result_from_roots(int n, const vector<vector<int>>& graph,
                                const vector<int>& roots) {
    DFSResult res{
        vector<int>(n+1,-1), vector<int>(n+1,-1),
        vector<int>(n+1,-1), vector<int>(n+1,-1),
        {}, {}, vector<int>(n+1,0)
    };
    vector<pair<int,size_t>> st; // {頂点, 次に調べる辺の位置}
    auto enter = [&](int v, int p, int d) {
        res.parent[v] = p;
        res.depth[v] = d;
        res.tin[v] = (int)res.order.size();
        res.order.push_back(v);
        st.push_back({v,0});
    };

    for (int root : roots) {
        if (res.depth[root] != -1) continue;
        enter(root, -1, 0);
        while (!st.empty()) {
            int v = st.back().first;
            if (st.back().second < graph[v].size()) {
                int to = graph[v][st.back().second++];
                if (res.depth[to] == -1) enter(to, v, res.depth[v]+1);
            } else {
                res.tout[v] = (int)res.order.size();
                res.subtree_size[v] = res.tout[v] - res.tin[v];
                res.postorder.push_back(v);
                st.pop_back();
            }
        }
    }
    return res;
}

// 1始点から到達できる頂点だけを探索する。n>=1、start は1..n。
DFSResult dfs_result(int n, const vector<vector<int>>& graph, int start = 1) {
    return dfs_result_from_roots(n, graph, {start});
}

// 頂点1..nを順番に根の候補とするDFS森。n=0なら頂点情報は添字0のみ。
DFSResult dfs_forest(int n, const vector<vector<int>>& graph) {
    vector<int> roots(n);
    iota(roots.begin(), roots.end(), 1);
    return dfs_result_from_roots(n, graph, roots);
}

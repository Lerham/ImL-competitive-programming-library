// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/Tree/LCA/LCA.cpp
#include <algorithm>
#include <vector>
using std::swap;
using std::vector;

vector<int> G[MAX_V];
int root; //根の頂点

int parent[MAX_LOG_V][MAX_V];
int depth[MAX_V];

void dfs(int v, int p, int d) // v:現在の頂点, p:親の頂点, d:深さ
{
    parent[0][v] = p;
    depth[v] = d;
    for (int i=0; i<G[v].size(); i++){
        if (G[v][i] != p) dfs(G[v][i], v, d+1);
    }
}

void init(int V) // V:頂点数
{
    dfs(root, -1, 0);
    //parentダブリングテーブルの初期化
    for (int k=0; k+1<MAX_LOG_V; k++){
        for (int v=0; v<V; v++){
            if (parent[k][v] == -1) parent[k+1][v] = -1;
            else parent[k+1][v] = parent[k][parent[k][v]];
        }
    }
}


int lca(int u, int v) // u,v:頂点
{
    if (depth[u] > depth[v]) swap(u, v);
    //深さを合わせる
    for (int k=0; k<MAX_LOG_V; k++){
        if ((depth[v] - depth[u]) >> k & 1){
            v = parent[k][v]; // vを2^kだけ上にあげる
        }
    }
    if (u == v) return u; // すでに同じ頂点ならそれがLCA

    // 2^kだけ上にあげていって、親が同じになる直前の頂点を探す
    for (int k=MAX_LOG_V-1; k>=0; k--){
        if (parent[k][u] != parent[k][v]){
            u = parent[k][u];
            v = parent[k][v];
        }
    }
    return parent[0][u];
}

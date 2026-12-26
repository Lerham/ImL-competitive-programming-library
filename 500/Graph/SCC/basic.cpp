// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/500/Graph/SCC/basic.cpp
// SCC (Strongly Connected Components) - Kosaraju, 1-indexed
// 有向グラフを「互いに行き来できる頂点」の成分へ分解する。
// build() 後、component(v) で頂点 v の成分番号、groups() で各成分の頂点一覧を得る。
// 成分番号は縮約 DAG のトポロジカル順になる。計算量 O(N + M)。
//
// 使い方:
//   SCCGraph scc(N);
//   scc.add_edge(u, v);
//   int k = scc.build();
//   auto groups = scc.groups();

#include <algorithm>
#include <cassert>
#include <vector>

class SCCGraph {
public:
    explicit SCCGraph(int n)
        : n_(n), graph_(n + 1), reverse_graph_(n + 1), component_id_(n + 1, -1) {}

    // add_edge（有向辺 u -> v を追加する処理）
    void add_edge(int u, int v) {
        assert(1 <= u && u <= n_);
        assert(1 <= v && v <= n_);
        graph_[u].push_back(v);
        reverse_graph_[v].push_back(u);
    }

    // build（強連結成分分解を実行する処理）
    // 戻り値は強連結成分の個数。
    int build() {
        order_.clear();
        groups_.clear();
        std::fill(component_id_.begin(), component_id_.end(), -1);

        std::vector<char> used(n_ + 1, false);
        for (int start = 1; start <= n_; ++start) {
            if (used[start]) continue;
            dfs_order_iterative(start, used);
        }

        std::reverse(order_.begin(), order_.end());
        for (int start : order_) {
            if (component_id_[start] != -1) continue;
            const int id = static_cast<int>(groups_.size());
            groups_.push_back({});
            dfs_component_iterative(start, id);
        }
        return static_cast<int>(groups_.size());
    }

    // component（頂点 v が属する強連結成分の番号を返す処理）
    int component(int v) const {
        assert(1 <= v && v <= n_);
        return component_id_[v];
    }

    // groups（各強連結成分に属する頂点一覧を返す処理）
    const std::vector<std::vector<int>>& groups() const {
        return groups_;
    }

private:
    int n_;
    std::vector<std::vector<int>> graph_;
    std::vector<std::vector<int>> reverse_graph_;
    std::vector<int> order_;
    std::vector<int> component_id_;
    std::vector<std::vector<int>> groups_;

    // 再帰を使わず、帰りがけ順を order_ に積む。
    void dfs_order_iterative(int start, std::vector<char>& used) {
        std::vector<std::pair<int, int>> stack;
        stack.push_back({start, 0});
        used[start] = true;

        while (!stack.empty()) {
            int v = stack.back().first;
            int& next_index = stack.back().second;
            if (next_index < static_cast<int>(graph_[v].size())) {
                int to = graph_[v][next_index++];
                if (!used[to]) {
                    used[to] = true;
                    stack.push_back({to, 0});
                }
            } else {
                order_.push_back(v);
                stack.pop_back();
            }
        }
    }

    // 逆向きグラフ上で同じ強連結成分を集める。
    void dfs_component_iterative(int start, int id) {
        std::vector<int> stack = {start};
        component_id_[start] = id;

        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            groups_[id].push_back(v);
            for (int to : reverse_graph_[v]) {
                if (component_id_[to] == -1) {
                    component_id_[to] = id;
                    stack.push_back(to);
                }
            }
        }
    }
};

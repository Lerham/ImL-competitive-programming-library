// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/Trie/trie.cpp
#include <iostream>
#include <map>
#include <string>
using namespace std;

// Trie木の実装
struct Node
{
    int cnt = 0; // そのNodeを通る文字列の数
    map<char, Node*> to; // 文字cから次のNodeへのポインタを格納するマップ
};

int main()
{
    int n;
    cin >> n;
    Node root;
    long long ans = 0; // ansは、挿入する文字列のうち、すでにTrie木に存在する文字列の数

    for (int i = 0; i < n; i++)
    {
        string s;
        cin >> s;
        Node* now = &root; // *nowはNode型のポインタで、rootを指す
        for (char c : s)
        {
            if (now->to.count(c)) // now->toの中にcがキーとして存在するかどうかを返す
            {
                ans += now->to[c]->cnt; // now->to[c]が指すNodeを通る文字列の数をansに加算
            }
            else
            {
                now->to[c] = new Node(); // 新しいNodeを作成してnow->to[c]に格納
            }
            now->to[c]->cnt++; // now->to[c]はNode型のポインタで、cntはそのNodeを通る文字列の数
            now = now->to[c]; // nowを次のNodeに移動させる
        }
    }

    cout << ans << endl;
    return 0;
}

// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/bfa1b1119a3d3a44450855dbcb9c7ba08e256d15/400/Trie/tests/trie_test.cpp
#include <cassert>
#include <sstream>

#define main trie_example_main
#include "../trie.cpp"
#undef main

int main() {
    // Shared prefixes: a, ab, abc, b => 0 + 1 + 3 + 0 = 4.
    istringstream input("4\na\nab\nabc\nb\n");
    ostringstream output;
    streambuf* old_input = cin.rdbuf(input.rdbuf());
    streambuf* old_output = cout.rdbuf(output.rdbuf());
    const int result = trie_example_main();
    cin.rdbuf(old_input);
    cout.rdbuf(old_output);

    assert(result == 0);
    assert(output.str() == "4\n");
}

/*
* Input:
*   - N: number of patterns (integer)
*   - M: (unused in this specific implementation, but typically length of text) (integer)
*   - N lines, each with:
*     - length: length of the pattern (integer)
*     - word: the pattern string (string)
*   - text: the main text to search within (string)
*
* Output:
*   - The total count of occurrences of all patterns within the given text.
*
* Purpose:
*   - To efficiently find all occurrences of a set of patterns within a given text.
*
* Algorithm Name:
*   - Aho-Corasick Algorithm
*
* Explanation of the algorithm:
*   - The Aho-Corasick algorithm is a string-searching algorithm that finds all occurrences of a finite set of patterns (a dictionary) within an input text.
*   - It constructs a finite-state automaton (FSA) from the dictionary, which is essentially a Trie with additional "failure links".
*   - Trie Construction (insert function):
*     - All patterns are inserted into a Trie. Each node in the Trie represents a prefix of one or more patterns.
*     - The `output` field in a TrieNode indicates how many patterns end at that node.
*   - Failure Link Construction (buildFailures function):
*     - Failure links are crucial for efficient searching. A failure link from a node `u` points to the longest proper suffix of the string represented by `u` that is also a prefix of some pattern in the dictionary.
*     - These links are built using a Breadth-First Search (BFS) traversal of the Trie.
*     - If a character match fails during traversal, the algorithm follows the failure link to continue searching without backtracking.
*   - Querying (query function):
*     - The algorithm traverses the input text, moving through the FSA.
*     - When a character is processed, it tries to follow the corresponding edge in the Trie.
*     - If no direct edge exists, it follows failure links until a match is found or the root is reached.
*     - At each node visited, it adds the `output` count of that node and recursively follows its failure links to count matches of shorter patterns that end at the current position.
*   - This allows for linear time complexity (O(text_length + total_patterns_length + total_matches)) for searching multiple patterns simultaneously.
*/
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <cstring>

using namespace std;

const int ALPHABET = 26; 

struct TrieNode {
    vector<int> children; 
    int fail;             // fail link to
    int output;           // 以该节点为结尾的模式串数量

    TrieNode() : children(ALPHABET, -1), fail(0), output(0) {}
};

vector<TrieNode> trie; 

void insert(const string& word) { // insert a word into the trie
    int node = 0; 
    for (char ch : word) {
        int idx = ch - 'a'; 
        if (trie[node].children[idx] == -1) { // if the node doesn't exist
            trie[node].children[idx] = trie.size(); // fill the node with the number of the nodes
            trie.emplace_back(); // new node added to the end
        }
        node = trie[node].children[idx]; // if the node exists, move to the next node
    }
    trie[node].output++; 
}

void buildFailures() {
    queue<int> q;
    for (int i = 0; i < ALPHABET; ++i) { // ! for chars in the first level
        int child = trie[0].children[i];
        if (child != -1) {
            trie[child].fail = 0; // fail link to the root
            q.push(child); // push the child to the queue
        }
    }
    // BFS 
    while (!q.empty()) {
        int current = q.front();
        q.pop(); // ? to process THIS node: current
        for (int i = 0; i < ALPHABET; ++i) {
            int child = trie[current].children[i];
            if (child != -1) { // ! for every child of the current node
                int f = trie[current].fail;
                while (f && trie[f].children[i] == -1) {
                    f = trie[f].fail;
                }
                if (trie[f].children[i] != -1) {
                    trie[child].fail = trie[f].children[i]; // fail link to the node
                } else {
                    trie[child].fail = 0; // fail link to the root
                }
                q.push(child);
            }
        }
    }
}

int query(const string& text) {
    int node = 0; 
    int totalMatches = 0;
    for (char ch : text) {
        int idx = ch - 'a';
        while (node && trie[node].children[idx] == -1) {
            node = trie[node].fail;
        }
        if (trie[node].children[idx] != -1) {
            node = trie[node].children[idx];
        } else {
            node = 0;
        }
        int temp = node;
        while (temp && trie[temp].output != -1) {
            if (trie[temp].output > 0) {
                totalMatches += trie[temp].output;
            }
            temp = trie[temp].fail;
        }
    }
    return totalMatches;
}

int main() {
    int N, M;
    cin >> N >> M;
    string word;
    int length;
    trie.emplace_back(); 
    for (int i = 0; i < N; ++i) {
        cin >> length >> word;
        insert(word);
    }

    buildFailures();

    string text;
    cin >> text;

    int result = query(text);
    cout << result << endl;

    return 0;
}
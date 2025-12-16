#include <iostream>
#include <string>
#include <cstring>
#include <queue>

using namespace std;
typedef long long ll;
// multiple pattern matching
// Aho-Corasick algorithm
const ll MAXNODE = 500000 + 10;
const ll ALPHABET = 26;

struct DictionaryNode{
    ll child[ALPHABET];
    ll fail;
    ll output;

    DictionaryNode(){
        memset(child, 0, sizeof(child));
        fail = 0;
        output = 0;
    }
};

DictionaryNode trie[MAXNODE];
ll node_cnt = 0;

void insert(const string &word){ // insert a word into the trie
    ll node = 0;
    for (char ch: word){
        ll idx = ch - 'a';
        if (!trie[node].child[idx]){ // if the node doesn't exist
            trie[node].child[idx] = ++node_cnt; // fill the node
            trie[node_cnt] = DictionaryNode(); // initialize the node
        }
        node = trie[node].child[idx]; // if the node exists, move to the next node
    }
    trie[node].output++;
}

void buildFailures(){
    queue<ll> q;
    for (ll i = 0; i < ALPHABET; i++){ // ! for chars in the first level
        ll child = trie[0].child[i];
        if (child){
            trie[child].fail = 0; // fail link to the root
            q.push(child); // push the child to the queue
        }
    }

    // bfs
    while (!q.empty()){
        ll curr = q.front();
        q.pop(); // ? to process THIS node: curr
        for (ll i = 0; i < ALPHABET; i++){
            ll child = trie[curr].child[i];
            if (child){ // ! for every child of the curr node
                ll f = trie[curr].fail;
                while (f && !trie[f].child[i]) f = trie[f].fail;
                if (trie[f].child[i]) {
                    trie[child].fail = trie[f].child[i]; // fail link to the child of the fail node
                } else {
                    trie[child].fail = 0; // fail link to the root
                }
                q.push(child);
            }
        }
    }
}

ll query(const string &text){
    ll node = 0;
    ll totalMatches = 0;
    for (char ch : text){
        ll idx = ch - 'a';
        while (node && !trie[node].child[idx]) node = trie[node].fail;
        if (trie[node].child[idx]) {
            node = trie[node].child[idx];
        } else {
            node = 0;
        }
        ll temp = node;
        while (temp){
            if (trie[temp].output){
                totalMatches += trie[temp].output;
            }
            temp = trie[temp].fail;
        } 
    }
    return totalMatches;
}

int main (){
    ll N, M;
    cin >> N >> M;

    string word;
    ll word_len;
    for (ll i = 0; i < N; i++){
        cin >> word_len >> word;
        insert(word);
    }

    buildFailures();

    string text;
    cin >> text;

    ll ans = query(text);
    cout << ans << endl;

    return 0;

}
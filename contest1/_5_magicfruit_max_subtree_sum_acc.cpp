/*
 * @brief This program calculates the maximum "magic" of a fruit in a tree structure.
 *        The magic of a fruit is the sum of its own value and the values of all its descendants.
 * 
 * @input The first line contains an integer n, the number of fruits.
 *        The second line contains n integers, the value of each fruit.
 *        The next n-1 lines each contain two integers p and c, indicating that fruit p is the parent of fruit c.
 * 
 * @output A single integer representing the maximum magic value found among all fruits.
 * 
 * @effect This program calculates the sum of values for every possible subtree in the given tree structure
 *         and then finds the maximum among these sums.
 * 
 * @algorithm Tree Traversal / Subtree Sum
 * @brief The program represents the fruits as a tree. For each parent-child relationship provided,
 * it adds the value of the child to the 'magic' of its parent and all of its ancestors by traversing up the tree.
 * This process is repeated for all n-1 relationships. By the end, the 'magic' of each node will hold the sum of its own value
 * and the values of all nodes in its subtree. The final step is to iterate through all fruits to find the maximum 'magic' value.
 */
#include <iostream>
#include <vector>
#include <algorithm>
#define INI_MIN -2147483648
using namespace std;

struct node{
    int value;
    int magic;
    struct node *parent;
}fruit;
vector<node> fruits;

int main(){
    int n; // the number of fruits
    cin >> n;
    fruits.resize(n);
    for(int i = 0; i < n; i++){
        cin >> fruits[i].value;
        fruits[i].magic = fruits[i].value;
        fruits[i].parent = NULL;
    }


    for (int i = 0; i < n - 1; i++){
        int p, c;
        cin >> p >> c;
        fruits[c-1].parent = &fruits[p-1];
        
        for (node *temp = &fruits[c-1]; temp->parent;){
            temp->parent->magic += fruits[c-1].magic;
            temp = temp->parent;
        }
    }

    int max_magic = INI_MIN;
    for (int i = 0; i < n; i++){
        max_magic = max(max_magic, fruits[i].magic);
    }

    cout << max_magic << endl;
    return 0;
}

#include <iostream>
#include <numeric>
#include <vector>
#include <algorithm>
using namespace std;

int findMinIncre(vector<float> flasks, int n){
    double aver = accumulate(flasks.begin(), flasks.end(), 0.0) / n;
    int X = 0; // increment the poison
    double half_aver = aver / 2;
    sort(flasks.begin(), flasks.end());

    int count_lt_half_av = lower_bound(flasks.begin(), flasks.end(), half_aver) - flasks.begin();
    double max_poison = flasks.back();

    while(count_lt_half_av <= n / 2){
        max_poison++;
        X++;
        half_aver += 0.5 / double(n);

        count_lt_half_av = lower_bound(
            flasks.begin(), flasks.end(), 
            half_aver) - flasks.begin();       
    }

    return X;
}
    

int main(){
    int n; // the number of flasks
    cin >> n;
    vector<float> flasks(n);
    int min_incre = 0;
    for(int i = 0; i < n; i++)
        cin >> flasks[i];

    if (n <= 2){
        cout << -1 << endl;
        return 0;
    }
        
    min_incre = findMinIncre(flasks, n);

    cout << min_incre << endl;
    return 0;
}
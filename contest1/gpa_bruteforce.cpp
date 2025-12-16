#include <iostream>
using namespace std;

int count_anger(int n, int gpa[]){
    int total_anger = 0;
    for (int i = 1; i < n; i++){
        int my_anger = 0;
        for (int j = 0; j < i; j++){
            if (gpa[j] > gpa[i])
                my_anger++;
        }
        total_anger += my_anger;
    }
    return total_anger;
}

int main(){
    int n; // the number of stu
    cin >> n;
    int gpa[n];
    for(int i = 0; i < n; i++)
        cin >> gpa[i];
    
    int anger = count_anger(n, gpa);
    cout << anger << endl;
    return 0;
}
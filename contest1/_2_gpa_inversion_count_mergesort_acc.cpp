/*
 * @brief This program calculates the "anger" value from a list of student GPAs, which corresponds to the number of inversions in the array.
 * 
 * @input The first line contains an integer n, the number of students.
 *        The second line contains n integers, representing the GPA of each student.
 * 
 * @output A single integer representing the total "anger" value (number of inversions).
 * 
 * @effect This program counts the number of pairs of students (i, j) such that i < j and gpa[i] > gpa[j].
 * 
 * @algorithm Inversion Count using Merge Sort
 * @brief This algorithm uses the divide-and-conquer strategy of Merge Sort to count inversions.
 * The total number of inversions is the sum of inversions in the left subarray, inversions in the right subarray,
 * and the inversions that occur between the two subarrays. The cross-inversions are counted during the merge step.
 * When an element from the right half is moved before an element from the left half, it contributes to the inversion count.
 */
#include <iostream>
#include <cstdint>

using namespace std;

int64_t merge(int64_t arr[], int64_t temp[], int l, int m, int r){
    int i, j, k;
    int64_t anger = 0;

    for (i = l, j = m + 1, k = l; i <= m && j <= r;){
        if (arr[i] > arr[j]){
            temp[k++] = arr[j++];
            anger += (m - i + 1);
        } else {
            temp[k++] = arr[i++];
        }
    }
    while (i <= m)
        temp[k++] = arr[i++];
    while (j <= r)
        temp[k++] = arr[j++];

    for (i = l; i <= r; i++)
        arr[i] = temp[i];
    return anger;
}

int64_t merge_sort(int64_t arr[], int64_t temp[], int l, int r){
    int64_t anger = 0;
    if (l < r){
        int m = (l + r) / 2;
        anger += merge_sort(arr, temp, l, m);
        anger += merge_sort(arr, temp, m + 1, r);
        anger += merge(arr, temp, l, m, r);
    }
    return anger;
}

int64_t count_anger(int n, int64_t gpa[]){
    int64_t * temp = new int64_t[n];
    int64_t * gpa_copy = new int64_t[n];
    for(int i = 0; i < n; i++)
        gpa_copy[i] = gpa[i];
    int64_t anger = merge_sort(gpa_copy, temp, 0, n - 1);
    delete [] temp;
    delete [] gpa_copy;
    return anger;
}

int main(){
    int n; // the number of stu
    cin >> n;
    int64_t gpa[n];
    for(int i = 0; i < n; i++)
        cin >> gpa[i];
    
    int64_t anger = count_anger(n, gpa);
    cout << anger << endl;
    return 0;
}

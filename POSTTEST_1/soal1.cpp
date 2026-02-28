#include <iostream>
#include <vector>
using namespace std;

/*/
 * TABEL KOMPLEKSITAS:
 * | Pseudocode          | Cost | Tmin | Tmax |
 * |---------------------|------|------|------|
 * | procedure FindMin   | C1   | 1    | 1    |
 * | min ← A[0]          | C2   | 1    | 1    |
 * | for i ← 1 to n-1    | C3   | n    | n    |
 * | if A[i] < min       | C4   | n-1  | n-1  |
 * | min ← A[i]          | C5   | 0    | n-1  |
 * | end if              | C6   | n-1  | n-1  |
 * | end for             | C7   | n    | n    |
 * | return min          | C8   | 1    | 1    |
 * | end procedure       | C9   | 1    | 1    |
 * 
 * PERHITUNGAN T(n):
 * -----------------
 * Best Case (Tmin):
 * T(n) = C1 + C2 + C3n + C4(n-1) + 0 + C6(n-1) + C7n + C8 + C9
 * T(n) = (C3 + C4 + C6 + C7)n + (C1 + C2 + C8 + C9 - C4 - C6)
 * T(n) = (1 + 1 + 1 + 1)n + (1 + 1 + 1 + 1 - 1 - 1)
 * T(n) = 4n + 4
 * Big-O: O(n) [Lanjar]
 * 
 * Worst Case (Tmax):
 * T(n) = C1 + C2 + C3n + C4(n-1) + C5(n-1) + C6(n-1) + C7n + C8 + C9
 * T(n) = (C3 + C4 + C5 + C6 + C7)n + (C1 + C2 + C8 + C9 - C4 - C6 - C5)
 * T(n) = (1 + 1 + 1 + 1 + 1)n + (1 + 1 + 1 + 1 - 1 - 1 - 1)
 * T(n) = 5n + 3
 * Big-O: O(n) [Lanjar]
 * 
 * KESIMPULAN BIG-O:
 * • Best Case  : O(n)
 * • Worst Case : O(n)
 */

int FindMin(const vector<int>& A, int& minIndex) {
    if (A.empty()) { 
        minIndex = -1; 
        return 0; 
    }
    
    int minVal = A[0];  // C2: 1 kali
    minIndex = 0;
    
    // C3, C4, C5, C6, C7: Loop n kali
    for (int i = 1; i < A.size(); ++i) {
        if (A[i] < minVal) {  // C4: n-1 kali
            minVal = A[i];    // C5: 0 kali (Tmin) atau n-1 kali (Tmax)
            minIndex = i;
        }
    }
    
    return minVal;  // C8: 1 kali
}

int main() {
    // Array 8 elemen Bilangan Fibonacci
    vector<int> A = {1, 1, 2, 3, 5, 8, 13, 21};
    int n = A.size();
    
    int minIndex;
    int minValue = FindMin(A, minIndex);
    
    cout << "=== Program FindMin ===" << endl;
    cout << "Input Array (Fibonacci, n=" << n << "): ";
    for (int x : A) cout << x << " ";
    cout << endl;
    cout << "Nilai Minimum : " << minValue << endl;
    cout << "Indeks Minimum: " << minIndex << endl;

    return 0;
}
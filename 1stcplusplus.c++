#include <iostream>
using namespace std;
//A simple program to check if a number is even
bool isEven(int num) {
    return num % 2 == 0;
}

int main(){
    int n;
    cout << "Enter a number: ";
    cin >> n;

    cout << "Numbers from 1 to " << n << ":\n";

    for(int i = 1; i <= n; i++) {
        cout << i;
        if(isEven(i))
            cout << " (even)";
        else
            cout << " (odd)";
cout << endl;
    }
return 0;
}
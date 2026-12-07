// setup_check.cpp
// One program to test your whole C++ setup.
//
// Normal build:
//   g++ -std=c++17 -Wall -Wextra -g setup_check.cpp -o setup_check
//
// Optional "broken" builds (add one flag at a time):
//   -DTEST_WARN   -> shows compiler warnings
//   -DTEST_OOB    -> out-of-bounds array bug (use with sanitizers)
//   -DTEST_LEAK   -> memory leak (use with sanitizers)
//
// Sanitizer build:
//   g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined setup_check.cpp -o setup_check

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // ---- CHECK 1: compiler and C++ standard ----
    cout << "Compiler: " << __VERSION__ << "\n";
    cout << "C++ standard: " << __cplusplus << "\n\n";
    // 201703 = C++17, 202002 = C++20, 201402 = C++14

    // ---- CHECK 2: input / output (cin + getline bug) ----
    int age;
    string name;
    cout << "Enter your age: ";
    cin >> age;
    cin.ignore();  // try deleting this line and see what breaks
    cout << "Enter your full name: ";
    getline(cin, name);
    cout << "Hello " << name << ", age " << age << "\n\n";

    // ---- CHECK 3: debugger (put a breakpoint on the sum line) ----
    int sum = 0;
    for (int i = 1; i <= 5; i++) {
        sum += i;  // <-- breakpoint here, watch i and sum change
    }
    cout << "Sum of 1..5 = " << sum << "\n\n";

    // ---- CHECK 4: pointers ----
    int num = 10;
    int* ptr = &num;
    *ptr = 20;  // changes num through the pointer
    cout << "num = " << num << ", stored at address " << ptr << "\n\n";

    // ---- CHECK 5: arrays, sizeof, vector, auto, STL sort ----
    int arr[5] = {5, 3, 1, 4, 2};
    int count = sizeof(arr) / sizeof(arr[0]);
    vector<int> v(arr, arr + count);
    sort(v.begin(), v.end());
    cout << "Sorted: ";
    for (auto x : v) {
        cout << x << " ";
    }
    cout << "\n\n";

    // ---- CHECK 6: dynamic memory ----
    int* dyn = new int[3]{1, 2, 3};
    cout << "Dynamic array: " << dyn[0] << " " << dyn[1] << " " << dyn[2] << "\n";
#ifndef TEST_LEAK
    delete[] dyn;  // with -DTEST_LEAK this line is removed on purpose
#endif

    // ---- OPTIONAL BUGS (off by default) ----
#ifdef TEST_WARN
    int unusedVar = 5;  // -Wall warns: unused variable
    int garbage;
    cout << "Garbage value: " << garbage << "\n";  // warns: uninitialized
#endif

#ifdef TEST_OOB
    for (int i = 0; i <= 5; i++) {  // off by one: arr only has indexes 0..4
        cout << arr[i] << " ";
    }
    cout << "\n";
#endif

    cout << "\nAll checks finished.\n";
    return 0;
}
#include <iostream>
#include <vector>
using namespace std;

// Function under test (with bug)
int findMax_bug(int num1, int num2, int num3) {
    int max_val = 0;
    if ((num1 > num2) && (num1 > num3))
        max_val = num1;
    if ((num2 > num1) && (num2 > num3))
        max_val = num2;
    if ((num3 > num1) && (num3 > num2))
        max_val = num3;
    return max_val;
}

// Test runner and reporter function
void run_test(int num1, int num2, int num3, int expected, int& test_count, int& fail_count) {
    int actual = findMax_bug(num1, num2, num3);
    test_count++;
    if (actual != expected) {
        cout << "[FAIL] Test with inputs (" << num1 << ", " << num2 << ", " << num3 << ")" << endl;
        cout << "  Expected: " << expected << endl;
        cout << "  Actual:   " << actual << endl;
        fail_count++;
    } else {
        cout << "[PASS] Test with inputs (" << num1 << ", " << num2 << ", " << num3 << ")" << endl;
    }
}

int main() {
    cout << "Running test suite for function findMax (buggy version)..." << endl;
    
    // List of test cases: (input, expected_output)
    vector<pair<vector<int>, int>> test_cases = {
        {{3, 2, 1}, 3},    // Test-case 1: max at first position
        {{1, 3, 2}, 3},    // Test-case 2: max at second position
        {{1, 2, 3}, 3},    // Test-case 3: max at third position
        {{2, 2, 1}, 2},    // Test-case 4: two equal numbers (max)
        {{2, 2, 2}, 2},    // Test-case 5: all numbers equal
        {{-5, 0, 5}, 5},   // Test-case 6: negative and positive numbers
        {{-1, -2, -3}, -1} // Test-case 7: all negative numbers
    };

    int total_tests = 0;
    int failed_tests = 0;

    // Run all test cases
    for (auto& test : test_cases) {
        vector<int> inputs = test.first;
        run_test(inputs[0], inputs[1], inputs[2], test.second, total_tests, failed_tests);
    }

    // Overall report
    cout << "\n=== Test Summary ===" << endl;
    cout << "Total tests: " << total_tests << endl;
    cout << "Passed: " << total_tests - failed_tests << endl;
    cout << "Failed: " << failed_tests << endl;

    // Error analysis
    if (failed_tests > 0) {
        cout << "\n=== Analysis of the Fault ===" << endl;
        cout << "The function has a logical error in handling equal values." << endl;
        cout << "When two or more numbers are equal and greater than others," << endl;
        cout << "none of the conditions are satisfied, so it returns the" << endl;
        cout << "initial value 0 instead of the correct maximum value." << endl;
        cout << "This happens because:" << endl;
        cout << "1. Conditions use strict inequalities (>) instead of (>=)" << endl;
        cout << "2. There's no fallback for cases where numbers are equal" << endl;
    }

    return (failed_tests > 0) ? 1 : 0; // Return 1 if errors, 0 if all passed
}
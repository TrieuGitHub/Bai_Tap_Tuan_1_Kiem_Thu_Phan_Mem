#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
using namespace std;

// Hàm cần kiểm thử
int f3(int x) {
    // Xử lý các trường hợp gây lỗi miền xác định của log
    double arg = x * x * cos(x);
    if (arg <= 0) {
        throw domain_error("Math domain error: log argument <= 0");
    }
    
    if (log(arg) < 3 * x)
        return 2 * x;
    else
        return 2 * x;
}

// Hàm kiểm tra và báo cáo
void run_test(int x, int expected, bool expect_error, int& test_count, int& fail_count) {
    test_count++;
    try {
        int actual = f3(x);
        if (expect_error) {
            cout << "[FAIL] Test with x = " << x << endl;
            cout << "  Expected: Domain error" << endl;
            cout << "  Actual:   " << actual << " (No error occurred)" << endl;
            fail_count++;
        } else {
            if (actual != expected) {
                cout << "[FAIL] Test with x = " << x << endl;
                cout << "  Expected: " << expected << endl;
                cout << "  Actual:   " << actual << endl;
                fail_count++;
            } else {
                cout << "[PASS] Test with x = " << x << endl;
            }
        }
    } catch (const exception& e) {
        if (!expect_error) {
            cout << "[FAIL] Test with x = " << x << endl;
            cout << "  Expected: " << expected << endl;
            cout << "  Actual:   Domain error (" << e.what() << ")" << endl;
            fail_count++;
        } else {
            cout << "[PASS] Test with x = " << x << " (Domain error as expected)" << endl;
        }
    }
}

int main() {
    cout << "Running test suite for function f3..." << endl;
    
    // Danh sách các test-case: (input, expected_output, expect_error)
    vector<tuple<int, int, bool>> test_cases = {
        {1, 2, false},     // Test-case 1: Valid input
        {0, 0, true},      // Test-case 2: log(0) - domain error
        {-1, -2, false},   // Test-case 3: Valid input (cos(-1) > 0)
        {2, 0, true},      // Test-case 4: log(negative) - domain error
        {10, 0, true}      // Test-case 5: log(negative) - domain error
    };

    int total_tests = 0;
    int failed_tests = 0;

    // Chạy tất cả các test-case
    for (auto& test : test_cases) {
        int x = get<0>(test);
        int expected = get<1>(test);
        bool expect_error = get<2>(test);
        run_test(x, expected, expect_error, total_tests, failed_tests);
    }

    // Báo cáo tổng thể
    cout << "\n=== Test Summary ===" << endl;
    cout << "Total tests: " << total_tests << endl;
    cout << "Passed: " << total_tests - failed_tests << endl;
    cout << "Failed: " << failed_tests << endl;

    return (failed_tests > 0) ? 1 : 0; // Trả về 1 nếu có lỗi, 0 nếu tất cả passed
}
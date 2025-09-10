#include <iostream>
#include <vector>
using namespace std;

// Hàm cần kiểm thử (phiên bản đúng)
int f1(int x) {
    if (x > 10)
        return 2 * x;
    else
        return -x;
}

// Hàm kiểm tra và báo cáo
void run_test(int x, int expected, int& test_count, int& fail_count) {
    int actual = f1(x);
    test_count++;
    if (actual != expected) {
        cout << "[FAIL] Test with x = " << x << endl;
        cout << "  Expected: " << expected << endl;
        cout << "  Actual:   " << actual << endl;
        fail_count++;
    } else {
        cout << "[PASS] Test with x = " << x << endl;
    }
}

int main() {
    cout << "Running test suite for function f1..." << endl;
    
    // Danh sách các test-case: (input, expected_output)
    vector<pair<int, int>> test_cases = {
        {9, -9},    // Test-case 1: x just below boundary (x=9 < 10)
        {10, -10},  // Test-case 2: x at the boundary (x=10)
        {11, 22},   // Test-case 3: x just above the boundary (x=11 > 10)
        {-5, 5}     // Test-case 4: A negative value (x=-5 < 10)
    };

    int total_tests = 0;
    int failed_tests = 0;

    // Chạy tất cả các test-case
    for (auto& test : test_cases) {
        run_test(test.first, test.second, total_tests, failed_tests);
    }

    // Báo cáo tổng thể
    cout << "\n=== Test Summary ===" << endl;
    cout << "Total tests: " << total_tests << endl;
    cout << "Passed: " << total_tests - failed_tests << endl;
    cout << "Failed: " << failed_tests << endl;

    // Phân tích ngắn gọn (Optional)
    if (failed_tests == 0) {
        cout << "\nAll tests passed! The function f1 behaves as expected." << endl;
    } else {
        cout << "\nSome tests failed. Review the function logic." << endl;
    }

    return (failed_tests > 0) ? 1 : 0; // Trả về 1 nếu có lỗi, 0 nếu tất cả passed
}
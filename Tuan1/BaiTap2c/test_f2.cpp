#include <iostream>
#include <vector>
using namespace std;

// Hàm cần kiểm thử (có lỗi)
int f2(int x) {
    if (x < 10)
        return 2 * x;
    else if (x < 2)
        return -x;
    else
        return 2 * x;
}

// Hàm kiểm tra và báo cáo
void run_test(int x, int expected, int& test_count, int& fail_count) {
    int actual = f2(x);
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
    cout << "Running test suite for function f2..." << endl;
    
    // Danh sách các test-case: (input, expected_output)
    vector<pair<int, int>> test_cases = {
        {1, -1},   // Test-case 1: x < 2 (nhánh bị lỗi)
        {9, 18},    // Test-case 2: x < 10
        {10, 20}    // Test-case 3: x >= 10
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

    return (failed_tests > 0) ? 1 : 0; // Trả về 1 nếu có lỗi, 0 nếu tất cả passed
}
#include <iostream>
#include <vector>
using namespace std;

// Hàm cần kiểm thử (có lỗi)
int f1(int x) {
    if (x > 10)
        return 2 * x;
    else if (x > 0)
        return -x;
    else
        return 2 * x; // Lỗi: đúng ra phải là return -x;
}

// Hàm đúng để so sánh
int f1_correct(int x) {
    if (x > 10)
        return 2 * x;
    else
        return -x;
}

// Hàm kiểm tra và báo cáo
void run_test(int x, int expected, int& test_count, int& fail_count) {
    int actual = f1(x);
    int correct = f1_correct(x);
    test_count++;
    
    if (actual != expected) {
        cout << "[FAIL] Test with x = " << x << endl;
        cout << "  Expected: " << expected << endl;
        cout << "  Actual:   " << actual << endl;
        cout << "  Correct:  " << correct << endl;
        fail_count++;
    } else {
        cout << "[PASS] Test with x = " << x << endl;
        cout << "  Result: " << actual << " (matches expected and correct value)" << endl;
    }
    cout << "----------------------------------------" << endl;
}

int main() {
    cout << "Running test suite for function f1 (incorrect implementation)..." << endl;
    cout << "========================================" << endl;
    
    // Danh sách các test-case: (input, expected_output)
    vector<pair<int, int>> test_cases = {
        {15, 30},   // Test-case 1: x > 10
        {5, -5},    // Test-case 2: x > 0 và x <= 10
        {0, 0},     // Test-case 3: x = 0
        {-1, 1}     // Test-case 4: x < 0 (sẽ phát hiện lỗi)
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

    // Phân tích lỗi
    if (failed_tests > 0) {
        cout << "\n=== Error Analysis ===" << endl;
        cout << "The function has a logical error in the else branch." << endl;
        cout << "For x <= 0, it returns 2 * x instead of -x" << endl;
        cout << "Example: f1(-1) returns " << f1(-1) << " but should return " << f1_correct(-1) << endl;
    }

    return (failed_tests > 0) ? 1 : 0; // Trả về 1 nếu có lỗi, 0 nếu tất cả passed
}
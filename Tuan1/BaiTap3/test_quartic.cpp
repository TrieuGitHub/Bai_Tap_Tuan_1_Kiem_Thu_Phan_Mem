#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

// Hàm giải phương trình trùng phương (cần kiểm thử)
int solveQuartic(double a, double b, double c, double x[]) {
    if (a == 0 && b == 0 && c == 0) {
        return -1;
    }
    if (a == 0 && b == 0) {
        return 0;
    }
    if (a == 0) {
        double y = -c / b;
        if (y < 0) return 0;
        x[0] = sqrt(y);
        x[1] = -sqrt(y);
        return 2;
    }

    double delta = b * b - 4 * a * c;
    if (delta < 0) return 0;

    double y1 = (-b + sqrt(delta)) / (2 * a);
    double y2 = (-b - sqrt(delta)) / (2 * a);

    int count = 0;
    if (y1 >= 0) {
        x[count++] = sqrt(y1);
        x[count++] = -sqrt(y1);
    }
    if (y2 >= 0 && y2 != y1) {
        x[count++] = sqrt(y2);
        x[count++] = -sqrt(y2);
    }
    return count;
}

// Hàm so sánh mảng nghiệm (có xét sai số)
bool compareSolutions(double actual[], int actual_count, double expected[], int expected_count, double tolerance = 1e-6) {
    if (actual_count != expected_count) return false;
    
    vector<double> actual_sorted(actual, actual + actual_count);
    vector<double> expected_sorted(expected, expected + expected_count);
    
    sort(actual_sorted.begin(), actual_sorted.end());
    sort(expected_sorted.begin(), expected_sorted.end());
    
    for (int i = 0; i < actual_count; i++) {
        if (fabs(actual_sorted[i] - expected_sorted[i]) > tolerance) {
            return false;
        }
    }
    return true;
}

// Hàm in mảng nghiệm
void printSolutions(double solutions[], int count) {
    cout << "[";
    for (int i = 0; i < count; i++) {
        cout << solutions[i];
        if (i < count - 1) cout << ", ";
    }
    cout << "]";
}

// Hàm kiểm tra và báo cáo
void run_test(double a, double b, double c, int expected_count, double expected_solutions[], 
              int& test_count, int& fail_count) {
    double actual_solutions[4];
    int actual_count = solveQuartic(a, b, c, actual_solutions);
    
    test_count++;
    
    bool count_correct = (actual_count == expected_count);
    bool solutions_correct = true;
    
    if (count_correct && expected_count > 0) {
        solutions_correct = compareSolutions(actual_solutions, actual_count, 
                                           expected_solutions, expected_count);
    }
    
    if (count_correct && solutions_correct) {
        cout << "[PASS] Test with a=" << a << ", b=" << b << ", c=" << c << endl;
    } else {
        cout << "[FAIL] Test with a=" << a << ", b=" << b << ", c=" << c << endl;
        cout << "  Expected: n=" << expected_count << ", solutions=";
        printSolutions(expected_solutions, expected_count);
        cout << endl;
        cout << "  Actual:   n=" << actual_count << ", solutions=";
        printSolutions(actual_solutions, actual_count);
        cout << endl;
        fail_count++;
    }
}

int main() {
    cout << "Running test suite for function solveQuartic..." << endl;
    
    // Danh sách các test-case: (a, b, c, expected_count, expected_solutions)
    vector<pair<vector<double>, pair<int, vector<double>>>> test_cases = {
        {{0, 0, 0}, {-1, {}}},                           // Vô số nghiệm
        {{0, 0, 1}, {0, {}}},                            // Vô nghiệm
        {{0, 1, -1}, {2, {1.0, -1.0}}},                  // Phương trình bậc 2
        {{1, 1, 1}, {0, {}}},                            // Delta âm
        {{1, -2, 1}, {2, {1.0, -1.0}}},                  // Nghiệm kép
        {{1, -5, 6}, {4, {sqrt(3), -sqrt(3), sqrt(2), -sqrt(2)}}},  // 4 nghiệm
        {{1, -3, 2}, {4, {sqrt(2), -sqrt(2), 1.0, -1.0}}}, // 4 nghiệm
        {{1, 3, 2}, {0, {}}},                            // 0 nghiệm 
        {{1, -4, 4}, {2, {sqrt(2), -sqrt(2)}}}           // Nghiệm kép
    };

    int total_tests = 0;
    int failed_tests = 0;

    // Chạy tất cả các test-case
    for (auto& test : test_cases) {
        double a = test.first[0];
        double b = test.first[1];
        double c = test.first[2];
        int expected_count = test.second.first;
        vector<double> expected_solutions_vec = test.second.second;
        
        double expected_solutions[4];
        copy(expected_solutions_vec.begin(), expected_solutions_vec.end(), expected_solutions);
        
        run_test(a, b, c, expected_count, expected_solutions, total_tests, failed_tests);
    }

    // Báo cáo tổng thể
    cout << "\n=== Test Summary ===" << endl;
    cout << "Total tests: " << total_tests << endl;
    cout << "Passed: " << total_tests - failed_tests << endl;
    cout << "Failed: " << failed_tests << endl;

    // Phân tích kết quả
    cout << "\n=== Analysis ===" << endl;
    if (failed_tests == 0) {
        cout << "All tests passed! The function appears to be correct." << endl;
    } else {
        cout << "Some tests failed. The function may have issues with:" << endl;
        cout << "- Special cases (a=0, b=0, etc.)" << endl;
        cout << "- Handling of multiple solutions" << endl;
        cout << "- Floating point precision" << endl;
    }

    return (failed_tests > 0) ? 1 : 0; // Trả về 1 nếu có lỗi, 0 nếu tất cả passed
}
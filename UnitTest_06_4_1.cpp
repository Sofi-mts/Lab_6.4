// UnitTest_06_4_1.cpp
// Юніт-тести до лабораторної роботи № 6.4 (ітераційний спосіб), варіант 8.
// Кучер Софія
// Запуск: відкрити цей файл у VS Code і натиснути F5 (або Ctrl+F5).

#define main lab_main          // беремо функції з лаби, але без її main()
#include "Lab_06_4_1.cpp"
#undef main

#include <sstream>
#include <string>
#include <cmath>

static int passed = 0, failed = 0;

#define CHECK_EQ(expected, actual)                                          \
    do {                                                                    \
        auto e_ = (expected);                                               \
        auto a_ = (actual);                                                 \
        if (e_ == a_) {                                                     \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK_NEAR(expected, actual)                                        \
    do {                                                                    \
        double e_ = (expected), a_ = (actual);                              \
        if (fabs(e_ - a_) < 1e-9) {                                         \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK(cond) CHECK_EQ(true, (bool)(cond))

static void RunTest(const char* name, void (*test)()) {
    int failedBefore = failed;
    test();
    cout << (failed == failedBefore ? "[ OK ] " : "[FAIL] ") << name << endl;
}

static void Summary() {
    cout << endl << "Checks passed: " << passed << ", failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
}

// ---------- IndexOfMin ----------

void TestIndexOfMin() {
    double b[] = {1.5, -0.3, 2.0, -2.7, 0.9};
    CHECK_EQ(3, IndexOfMin(b, 5));
}

void TestIndexOfMin_First() {
    double b[] = {-9.0, 1.0, 2.0};
    CHECK_EQ(0, IndexOfMin(b, 3));
}

// ---------- FindNegative / SumRange ----------

void TestNegatives_SumBetween() {
    double b[] = {1.0, -2.0, 0.5, 3.0, -1.0, 4.0, -6.0};
    int i1 = FindNegative(b, 7, 0);
    int i2 = FindNegative(b, 7, i1 + 1);
    CHECK_EQ(1, i1);
    CHECK_EQ(4, i2);
    CHECK_NEAR(3.5, SumRange(b, i1 + 1, i2 - 1));
}

void TestNegatives_Adjacent() {
    double b[] = {2.0, -1.0, -3.0, 5.0};
    int i1 = FindNegative(b, 4, 0);
    int i2 = FindNegative(b, 4, i1 + 1);
    CHECK_NEAR(0.0, SumRange(b, i1 + 1, i2 - 1));   // між ними немає елементів
}

void TestNegatives_OnlyOne() {
    double b[] = {2.0, -1.0, 3.0};
    int i1 = FindNegative(b, 3, 0);
    CHECK_EQ(-1, FindNegative(b, 3, i1 + 1));
}

// ---------- Rearrange ----------

void TestRearrange() {
    double b[] = {2.5, -0.5, -3.0, 1.0, 0.0, 4.2, -1.0};
    Rearrange(b, 7);
    double e[] = {-0.5, 1.0, 0.0, -1.0, 2.5, -3.0, 4.2};
    for (int i = 0; i < 7; i++) CHECK_NEAR(e[i], b[i]);
}

void TestRearrange_NoSmall() {
    double b[] = {2.0, -3.0, 5.0};
    Rearrange(b, 3);
    double e[] = {2.0, -3.0, 5.0};
    for (int i = 0; i < 3; i++) CHECK_NEAR(e[i], b[i]);
}

// ---------- Create ----------

void TestCreate_Range() {
    const int n = 100;
    double b[n];
    Create(b, n, -3, 3);
    for (int i = 0; i < n; i++) CHECK(b[i] >= -3 && b[i] <= 3);
}

int main() {
    srand(1);
    RunTest("IndexOfMin: min in the middle", TestIndexOfMin);
    RunTest("IndexOfMin: min is the first element", TestIndexOfMin_First);
    RunTest("Sum between 1st and 2nd negative elements", TestNegatives_SumBetween);
    RunTest("Sum between adjacent negative elements = 0", TestNegatives_Adjacent);
    RunTest("Only one negative element: second not found", TestNegatives_OnlyOne);
    RunTest("Rearrange: |x| <= 1 first, order kept", TestRearrange);
    RunTest("Rearrange: no elements with |x| <= 1", TestRearrange_NoSmall);
    RunTest("Create: values in [Low, High]", TestCreate_Range);
    Summary();
    system("pause");
    return failed == 0 ? 0 : 1;
}

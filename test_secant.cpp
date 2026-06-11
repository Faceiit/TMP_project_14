#include <QtTest>
#include "secantmethod.h"
#include <cmath>

class TestSecantMethod : public QObject
{
    Q_OBJECT

private slots:
    void testQuadraticPositiveRoot();
    void testQuadraticNegativeRoot();
    void testNoRoot();
    void testDivisionByZero();
    void testInvalidExpression();
    void testRootAtBoundary();
    void testAlreadyRoot();
    void testLargeNumbers();
};

void TestSecantMethod::testQuadraticPositiveRoot()
{
    SecantMethod sm;
    auto res = sm.findRoot("x**2-4", 1.0, 3.0, 1e-6);
    QVERIFY(res.success);
    QVERIFY(std::abs(res.root - 2.0) < 1e-6);
}

void TestSecantMethod::testQuadraticNegativeRoot()
{
    SecantMethod sm;
    auto res = sm.findRoot("x**2-4", -3.0, -1.0, 1e-6);
    QVERIFY(res.success);
    QVERIFY(std::abs(res.root + 2.0) < 1e-6);
}

void TestSecantMethod::testNoRoot()
{
    SecantMethod sm;
    auto res = sm.findRoot("x**2+1", 0.0, 1.0, 1e-6);
    QVERIFY(!res.success);
    // Возможные сообщения об ошибке:
    // - "Maximum iterations reached without convergence"
    // - "Function evaluation failed (NaN)"
    // - "Division by zero ..." (если знаменатель обнулился)
    bool ok = res.errorMsg.contains("Maximum iterations") ||
              res.errorMsg.contains("NaN") ||
              res.errorMsg.contains("Division by zero");
    QVERIFY(ok);
}

void TestSecantMethod::testDivisionByZero()
{
    SecantMethod sm;
    auto res = sm.findRoot("x**2-121", -1000.0, 1000.0, 1e-6);
    QVERIFY(!res.success);
    QVERIFY(res.errorMsg.contains("Division by zero"));
}

void TestSecantMethod::testInvalidExpression()
{
    SecantMethod sm;
    auto res = sm.findRoot("invalid expression", 0.0, 1.0, 1e-6);
    QVERIFY(!res.success);
    QVERIFY(res.errorMsg.contains("NaN") || res.errorMsg.contains("Invalid input"));
}

void TestSecantMethod::testRootAtBoundary()
{
    SecantMethod sm;
    // Корень совпадает с x0 (2)
    auto res = sm.findRoot("x**2-4", 2.0, 3.0, 1e-6);
    QVERIFY(res.success);
    QVERIFY(std::abs(res.root - 2.0) < 1e-6);
}

void TestSecantMethod::testAlreadyRoot()
{
    SecantMethod sm;
    // Обе начальные точки равны (недопустимо для метода секущих)
    auto res = sm.findRoot("x**2-4", 2.0, 2.0, 1e-6);
    QVERIFY(!res.success);
    QVERIFY(res.errorMsg.contains("Invalid input parameters"));
}

void TestSecantMethod::testLargeNumbers()
{
    SecantMethod sm;
    // Уравнение x^2 - 1e12 = 0, корень x = 1e6
    auto res = sm.findRoot("x**2-1e12", 0.0, 2e6, 1e-3);
    QVERIFY(res.success);
    double expected = 1e6;
    double relError = std::abs(res.root - expected) / expected;
    QVERIFY(relError < 1e-4);   // допуск 0.01% — достаточно для теста
}

QTEST_MAIN(TestSecantMethod)
#include "test_secant.moc"

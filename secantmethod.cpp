#include "secantmethod.h"
#include <QDebug>
#include <cmath>
#include <QtGlobal>

SecantMethod::SecantMethod() {}

double SecantMethod::evaluateFunction(const QString& expr, double x) {
    QString jsExpr = expr;
    jsExpr.replace("x", "(" + QString::number(x) + ")");
    QJSValue result = m_engine.evaluate(jsExpr);
    if (result.isError() || !result.isNumber()) {
        qDebug() << "Evaluation error:" << jsExpr << result.toString();
        return qQNaN();
    }
    return result.toNumber();
}

bool SecantMethod::validateInput(const QString& expr, double x0, double x1,
                                 double epsilon, int maxIter) {
    if (expr.isEmpty()) return false;
    if (std::abs(x1 - x0) < 1e-12) return false;
    if (epsilon <= 0 || maxIter <= 0) return false;
    return true;
}

SecantMethod::Result SecantMethod::findRoot(const QString& expression,
                                            double x0, double x1,
                                            double epsilon,
                                            int maxIterations) {
    Result result;

    if (!validateInput(expression, x0, x1, epsilon, maxIterations)) {
        result.errorMsg = "Invalid input parameters";
        return result;
    }

    double xPrev = x0;
    double xCurr = x1;
    double fPrev = evaluateFunction(expression, xPrev);
    double fCurr = evaluateFunction(expression, xCurr);

    if (qIsNaN(fPrev) || qIsNaN(fCurr)) {
        result.errorMsg = "Function evaluation failed (NaN)";
        return result;
    }

    for (int i = 0; i < maxIterations; ++i) {
        result.iterations = i + 1;

        if (std::abs(fCurr - fPrev) < 1e-12) {
            result.errorMsg = "Division by zero (f(x_n) - f(x_{n-1}) too small)";
            return result;
        }

        double xNext = xCurr - fCurr * (xCurr - xPrev) / (fCurr - fPrev);
        double fNext = evaluateFunction(expression, xNext);

        if (std::abs(xNext - xCurr) < epsilon || std::abs(fNext) < epsilon) {
            result.root = xNext;
            result.success = true;
            return result;
        }

        xPrev = xCurr;
        xCurr = xNext;
        fPrev = fCurr;
        fCurr = fNext;
    }

    result.errorMsg = "Maximum iterations reached without convergence";
    result.root = xCurr;
    return result;
}

#ifndef SECANTMETHOD_H
#define SECANTMETHOD_H

#include <QString>
#include <QJSEngine>

class SecantMethod {
public:
    struct Result {
        double root = 0.0;
        QString errorMsg;
        bool success = false;
        int iterations = 0;
    };

    SecantMethod();
    Result findRoot(const QString& expression,
                    double x0, double x1,
                    double epsilon = 1e-6,
                    int maxIterations = 100);

    // Публичный метод для вычисления значения функции (если нужно)
    double evaluateFunction(const QString& expr, double x);

private:
    bool validateInput(const QString& expr, double x0, double x1,
                       double epsilon, int maxIter);
    QJSEngine m_engine;
};

#endif // SECANTMETHOD_H

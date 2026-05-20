#include "graphcycle.h"

QString GraphCycle::check(const QString& graphStr) {
    // создаем матрицу 10 на 10, заполненную нулями
    int matrix[10][10] = {0};

    // разбиваем строку на ребра по запятой
    QStringList edges = graphStr.split(',');

    for (const QString& edge : edges) {
        // разбиваем каждое ребро по дефису
        QStringList nodes = edge.split('-');
        if (nodes.size() != 2) continue;

        int u = nodes[0].trimmed().toInt();
        int v = nodes[1].trimmed().toInt();

        // чтобы не выйти за границы массива 10х10
        if (u < 0 || u >= 10 || v < 0 || v >= 10) continue;
        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    // перебором проверяем, есть ли замкнутый треугольник.
    for (int u = 0; u < 10; ++u) {
        for (int v = 0; v < 10; ++v) {
            for (int w = 0; w < 10; ++w) {
                // исключаем повторение одной и той же вершины
                if (u != v && v != w && u != w) {
                    // если есть связь u-v И v-w И w-u, то это цикл
                    if (matrix[u][v] == 1 && matrix[v][w] == 1 && matrix[w][u] == 1) {
                        return "YES";
                    }
                }
            }
        }
    }
    return "NO";
}
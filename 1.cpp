// Задача 20
#include <iostream>
#include <vector>
#include <cstdlib>   // для std::abs(int)

using namespace std;

// Возвращает число способов расставить n ферзей на доске n x n
// так, чтобы они не били друг друга.
int countNQueens(int n) {
    if (n <= 0) return 1;          // пустая доска — одна «пустая» расстановка

    vector<int> queens;            // queens[r] = столбец ферзя в строке r
    int total = 0;                 // счётчик найденных расстановок

    // place(row) — расставляет ферзей начиная со строки row.
    // Предполагается, что строки 0..row-1 уже заняты (см. queens).
    auto place = [&](auto&& self, int row) -> void {
        if (row == n) {            // все n строк заполнены — расстановка готова
            ++total;
            return;
        }
        for (int c = 0; c < n; ++c) {
            bool ok = true;
            // Проверяем клетку (row, c) против всех уже стоящих ферзей
            for (int r = 0; r < (int)queens.size(); ++r) {
                // тот же столбец?
                // та же диагональ? (|Δcol| == |Δrow|, где Δrow = row - r > 0)
                if (queens[r] == c || std::abs(queens[r] - c) == row - r) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                queens.push_back(c);   // ставим ферзя
                self(self, row + 1);   // переходим в следующую строку
                queens.pop_back();     // откат (backtracking)
            }
        }
    };

    place(place, 0);
    return total;
}

int main() {
    cout << countNQueens(8) << '\n';   // 92
    return 0;
}
// Задача 44
#include <iostream>
#include <string>
#include <array>
using namespace std;

// Проверяет, что окно s[lo..hi] покрывает все символы t с нужным количеством
bool windowCovers(const string& s, int lo, int hi, const array<int, 256>& need) {
    array<int, 256> have{};                        // сколько каждого символа в окне
    for (int k = lo; k <= hi; ++k)
        ++have[(unsigned char)s[k]];
    for (int c = 0; c < 256; ++c)
        if (have[c] < need[c]) return false;       // не добрали какой-то символ
    return true;
}

string minWindow(const string& s, const string& t) {
    if (t.empty() || s.size() < t.size()) return "";

    // Сначала посчитаем, сколько каждого символа нужно
    array<int, 256> need{};
    for (char c : t) ++need[(unsigned char)c];

    int left = 0, bestStart = 0, bestLen = INT_MAX;

    for (int right = 0; right < (int)s.size(); ++right) {
        // Расширяем окно справа. Пока окно [left..right] не покрывает t,
        // правый край двигаем дальше — for сам это делает.
        // Как только покрывает — пытаемся сжать слева:
        while (windowCovers(s, left, right, need)) {
            int len = right - left + 1;
            if (len < bestLen) {                   // нашли окно короче?
                bestLen = len;
                bestStart = left;
            }
            ++left;                                // пытаемся сжать ещё
        }
    }
    if (bestLen == INT_MAX) return "";
    return s.substr(bestStart, bestLen);
}

int main() {
    cout << minWindow("ADOBECODEBANC", "ABC") << '\n';   // BANC
    return 0;
}
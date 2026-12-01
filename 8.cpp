#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>

using namespace std;

int main() {
    int n;
    cout << "Введите количество строк: ";
    cin >> n;

    if (n <= 0) {
        cout << "Неправильно!!!!.\n";
        return 0;
    }

    vector<string> words(n);
    cout << "Введите " << n << " строк:\n";
    for (int i = 0; i < n; ++i) {
        cin >> words[i];
    }
    cout << '\n';

    string longest = *max_element(words.begin(), words.end(),
        [](const string& a, const string& b) {
            return a.size() < b.size();
        });
    cout << "1. Самая длинная строка: " << longest << "\n\n";

    vector<string> alpha_sorted = words;
    sort(alpha_sorted.begin(), alpha_sorted.end());

    cout << "2. По алфавиту: ";
    for (const auto& w : alpha_sorted) cout << w << ' ';
    cout << "\n\n";

    vector<string> len_sorted = words;
    sort(len_sorted.begin(), len_sorted.end(),
        [](const string& a, const string& b) {
            if (a.size() != b.size()) {
                return a.size() < b.size();
            }
            return a < b;
        });

    cout << "3. По длине и алфавиту: ";
    for (const auto& w : len_sorted) cout << w << ' ';
    cout << "\n\n";

    vector<string> unique_words;
    unordered_set<string> seen;
    for (const auto& w : words) {
        if (seen.insert(w).second) {
            unique_words.push_back(w);
        }
    }
    cout << "4. Без дубликатов: ";
    for (const auto& w : unique_words) cout << w << ' ';
    cout << '\n';

    return 0;
}
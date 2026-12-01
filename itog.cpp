#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <map>

using namespace std;

vector<string> splitWords(const string& s) {
    vector<string> words;
    stringstream ss(s);
    string word;
    while (ss >> word) {
        words.push_back(word);
    }
    return words;
}

string findLongest(const vector<string>& words) {
    if (words.empty()) return "";
    string longest = words[0];
    for (const string& w : words) {
        if (w.length() > longest.length()) {
            longest = w;
        }
    }
    return longest;
}

void sortAlphabetical(vector<string>& words) {
    sort(words.begin(), words.end());
}

void printReverse(const vector<string>& words) {
    for (int i = static_cast<int>(words.size()) - 1; i >= 0; --i) {
        cout << words[i] << (i > 0 ? " " : "");
    }
    cout << "\n";
}

void printTopFrequent(const vector<string>& words) {
    map<string, int> freq;
    for (const string& w : words) {
        freq[w]++;
    }

    vector<pair<string, int>> freqVec(freq.begin(), freq.end());

    sort(freqVec.begin(), freqVec.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    int limit = min(3, static_cast<int>(freqVec.size()));
    for (int i = 0; i < limit; ++i) {
        cout << i + 1 << ". " << freqVec[i].first << " (" << freqVec[i].second << ")\n";
    }
}

int main() {
    setlocale(LC_ALL, "");

    cout << "Введите текст: ";
    string input;
    getline(cin, input);

    vector<string> words = splitWords(input);

    if (words.empty()) {
        cout << "Текст не содержит слов.\n";
        return 0;
    }

    cout << "\nКоличество слов: " << words.size() << "\n";

    cout << "Самое длинное слово: " << findLongest(words) << "\n";

    cout << "Слова в обратном порядке: ";
    printReverse(words);

    cout << "Топ-3 самых частых слова:\n";
    printTopFrequent(words);

    sortAlphabetical(words);
    cout << "Слова по алфавиту: ";
    for (size_t i = 0; i < words.size(); ++i) {
        cout << words[i] << (i + 1 < words.size() ? " " : "");
    }
    cout << "\n";

    return 0;
}

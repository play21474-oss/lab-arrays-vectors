#include <iostream>
#include <string>
#include <sstream>
#include <cwctype>
#include <locale>

using namespace std;

bool isVowel(wchar_t c) {
    c = towlower(c);
    wstring vowels = L"aeiouyаеёиоуыэюя";
    return vowels.find(c) != wstring::npos;
}

int main() {
    setlocale(LC_ALL, "");
    wcin.imbue(locale(""));
    wcout.imbue(locale(""));

    wstring s;
    wcout << L"Введите строку: ";
    getline(wcin, s);

    if (s.length() > 255) {
        s = s.substr(0, 255);
    }

    wstringstream ss(s);
    wstring word, longestWord;
    int wordCount = 0;

    while (ss >> word) {
        wordCount++;
        if (word.length() > longestWord.length()) {
            longestWord = word;
        }
    }

    wcout << L"\n1. Количество слов: "<< wordCount << endl;
    wcout << L"2. Самое длинное слово: "<< (longestWord.empty() ? L"отсутствует" : longestWord) << endl;

    wstring noVowels;
    for (wchar_t c : s) {
        if (!isVowel(c)) {
            noVowels += c;
        }
    }
    wcout << L"3. Строка без гласных: " << noVowels << endl;

    wstring clean;
    for (wchar_t c : s) {
        if (!iswspace(c)) {
            clean += towlower(c);
        }
    }

    bool isPalindrome = true;
    int n = clean.length();
    for (int i = 0; i < n / 2; i++) {
        if (clean[i] != clean[n - 1 - i]) {
            isPalindrome = false;
            break;
        }
    }

    wcout << L"4. Палиндром: " << (isPalindrome ? L"Да" : L"Нет") << endl;

    return 0;
}
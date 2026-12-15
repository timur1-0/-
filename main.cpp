#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "search.h"
#include "text.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

bool readText(bool fromFile, string& text, Words& words) {
    string input;
    if (fromFile) {
        cout << "Имя файла: ";
        string path;
        if (!getline(cin, path)) return false;
        ifstream file(path);
        if (!file) {
            cout << "Не удалось открыть файл.\n";
            return false;
        }
        string line;
        while (getline(file, line)) {
            if (!input.empty()) input += ' ';
            input += line;
        }
        if (!file.eof()) {
            cout << "Ошибка при чтении файла.\n";
            return false;
        }
    } else {
        cout << "Введите слова с точкой в конце: ";
        if (!getline(cin, input)) return false;
    }

    auto newWords = wordsFrom(input);
    const size_t maxWords = 50;
    const size_t maxWordLength = 10;
    if (newWords.empty() || newWords.size() > maxWords) {
        cout << "Нужно от 1 до 50 слов.\n";
        return false;
    }
    for (const auto& word : newWords) {
        if (word.length() > maxWordLength) {
            cout << "В слове должно быть не больше 10 символов.\n";
            return false;
        }
    }
    size_t end = input.length();
    while (end > 0 && space(input[end - 1])) --end;
    if (end == 0 || input[end - 1] != '.') {
        cout << "В конце последовательности нужна точка.\n";
        return false;
    }
    text = input;
    words = newWords;
    cout << "Слов загружено: " << words.size() << '\n';
    return true;
}

void menu() {
    cout << "\n1. Ввод с клавиатуры\n2. Ввод из файла\n3. Редактирование текста\n"
         << "4. Обратный порядок\n5. Алфавитный порядок\n6. Слова без цифр\n"
         << "7. Слова с повторяющимися буквами\n8. Первая буква повторяется\n"
         << "9. Группировка букв и цифр\n10. Первая буква прописная\n"
         << "11. Длина слов\n12. Удаление заданных символов\n13. Замена цифр буквами\n"
         << "14. Перенос цифр в конец\n15. Вертикальный вывод\n16. Колонки\n"
         << "17. Поиск подстроки\n18. Сравнение времени поиска\n"
         << "19. Индивидуальное задание - анаграммы\n0. Выход\n> ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    string text, line;
    Words words;
    while (true) {
        menu();
        if (!getline(cin, line)) break;
        istringstream input(line);
        int choice;
        char extra;
        if (!(input >> choice) || (input >> extra) || choice < 0 || choice > 19) {
            cout << "Введите номер пункта меню.\n";
            continue;
        }
        if (choice == 0) break;
        if (choice == 1 || choice == 2) {
            readText(choice == 2, text, words);
            continue;
        }
        if (words.empty() && choice != 18) {
            cout << "Сначала введите последовательность.\n";
            continue;
        }
        switch (choice) {
            case 3: cout << editText(text) << '\n'; break;
            case 4: printWords(reverseWords(words)); break;
            case 5: printWords(alphabetic(words)); break;
            case 6: printWords(withoutDigits(words)); break;
            case 7: printWords(repeatedLetters(words)); break;
            case 8: printWords(repeatedFirstLetter(words)); break;
            case 9: printWords(grouped(words)); break;
            case 10: printWords(capitalize(words)); break;
            case 11: lengths(words); break;
            case 12:
                cout << "Символы для удаления: ";
                if (!getline(cin, line)) return 0;
                printWords(removeChars(words, line));
                break;
            case 13: printWords(replaceDigits(words)); break;
            case 14: printWords(digitsLast(words)); break;
            case 15: vertical(words); break;
            case 16: columns(words); break;
            case 17:
                cout << "Подстрока: ";
                if (!getline(cin, line)) return 0;
                if (line.empty()) cout << "Введите непустую подстроку.\n";
                else compareSearch(text, line, 1000, true);
                break;
            case 18: benchmark(); break;
            case 19: anagrams(words); break;
        }
    }
}

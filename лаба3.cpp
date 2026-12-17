#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <chrono>
#include <iomanip>

using Words = std::vector<std::string>;

bool digit(char c) { return c >= '0' && c <= '9'; }
bool lowerLetter(char c) { return c >= 'a' && c <= 'z'; }
bool letter(char c) { return lowerLetter(c) || (c >= 'A' && c <= 'Z'); }
char lower(char c) { return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c; }
char upper(char c) { return lowerLetter(c) ? c - 'a' + 'A' : c; }

// 1) ручное разбиение на слова
Words wordsFrom(const std::string& text) {
    Words words;
    std::string word;
    for (char c : text) {
        if (letter(c) || digit(c)) word += c;
        else if (!word.empty()) {
            words.push_back(word);
            word.clear();
        }
    }
    if (!word.empty()) words.push_back(word);
    return words;
}

bool space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

int punctuation(const std::string& s, std::size_t i) {
    if (i + 2 < s.length() &&
        ((s[i] == '.' && s[i + 1] == '.' && s[i + 2] == '.') ||
         (s[i] == '\xE2' && s[i + 1] == '\x80' && s[i + 2] == '\xA6'))) return 3;
    char c = s[i];
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ':' ||
           c == ';' || c == '-' || c == '(' || c == ')' || c == '"' ||
           c == '\'' ? 1 : 0;
}

// 2) редактирование текста
std::string editText(const std::string& text) {
    std::string result;
    bool pendingSpace = false, previousMark = false, inWord = false, fixCase = false;
    for (std::size_t i = 0; i < text.length();) {
        char c = text[i];
        if (space(c)) {
            pendingSpace = true;
            previousMark = false;
            inWord = false;
            ++i;
            continue;
        }
        int width = punctuation(text, i);
        if (width > 0) {
            if (!previousMark) {
                for (int j = 0; j < width; ++j) result += text[i + j];
            }
            previousMark = true;
            pendingSpace = false;
            inWord = false;
            i += width;
            continue;
        }
        if (pendingSpace && !result.empty()) result += ' ';
        pendingSpace = false;
        previousMark = false;
        if (letter(c) || digit(c)) {
            if (!inWord) {
                fixCase = lowerLetter(c);
                if (fixCase) c = upper(c);
            } else if (fixCase) c = lower(c);
            inWord = true;
        } else inWord = false;
        result += c;
        ++i;
    }
    return result;
}

void printWords(const Words& words) {
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i > 0) std::cout << ' ';
        if (words[i].empty()) std::cout << "[]";
        else std::cout << words[i];
    }
    std::cout << '\n';
}

// 3.1) обратный порядок слов
Words reverseWords(const Words& words) {
    Words result;
    for (std::size_t i = words.size(); i > 0; --i) result.push_back(words[i - 1]);
    return result;
}

bool before(const std::string& a, const std::string& b) {
    std::size_t i = 0;
    while (i < a.length() && i < b.length()) {
        if (lower(a[i]) != lower(b[i])) return lower(a[i]) < lower(b[i]);
        ++i;
    }
    return a.length() < b.length();
}

// 3.2) алфавитный порядок
Words alphabetic(Words words) {
    for (std::size_t i = 1; i < words.size(); ++i) {
        std::string word = words[i];
        std::size_t j = i;
        while (j > 0 && before(word, words[j - 1])) {
            words[j] = words[j - 1];
            --j;
        }
        words[j] = word;
    }
    return words;
}

int wordType(const std::string& word) {
    bool hasLetter = false, hasDigit = false;
    for (char c : word) {
        if (letter(c)) hasLetter = true;
        if (digit(c)) hasDigit = true;
    }
    if (!hasDigit) return 0;
    if (!hasLetter) return 1;
    return 2;
}

// 3.3) слова без цифр
Words withoutDigits(const Words& words) {
    Words result;
    for (const auto& word : words) if (wordType(word) == 0) result.push_back(word);
    return result;
}

// 3.4) слова с повторяющимися буквами
Words repeatedLetters(const Words& words) {
    Words result;
    for (const auto& word : words) {
        int count[26] = {};
        for (char c : word) {
            if (letter(c) && ++count[lower(c) - 'a'] == 2) {
                result.push_back(word);
                break;
            }
        }
    }
    return result;
}

// 3.5) повтор первой буквы
Words repeatedFirstLetter(const Words& words) {
    Words result;
    for (const auto& word : words) {
        std::size_t i = 0;
        while (i < word.length() && !letter(word[i])) ++i;
        if (i == word.length()) continue;
        char first = lower(word[i++]);
        for (; i < word.length(); ++i) {
            if (lower(word[i]) == first) {
                result.push_back(word);
                break;
            }
        }
    }
    return result;
}

// 3.6) группировка букв и цифр
Words grouped(const Words& words) {
    Words result;
    for (int type = 0; type < 3; ++type)
        for (const auto& word : words) if (wordType(word) == type) result.push_back(word);
    return result;
}

// 4.1) первая буква прописная
Words capitalize(Words words) {
    for (auto& word : words) {
        for (char& c : word) {
            if (letter(c)) {
                c = upper(c);
                break;
            }
        }
    }
    return words;
}

// 4.2) длина слов
void lengths(const Words& words) {
    for (const auto& word : words) std::cout << word << " - " << word.length() << '\n';
}

// 4.3) удаление заданных символов
Words removeChars(const Words& words, const std::string& removed) {
    Words result;
    for (const auto& word : words) {
        std::string copy;
        for (char c : word) {
            bool remove = false;
            for (char x : removed) {
                if (lower(c) == lower(x)) {
                    remove = true;
                    break;
                }
            }
            if (!remove) copy += c;
        }
        result.push_back(copy);
    }
    return result;
}

// 4.4) замена цифр буквами
Words replaceDigits(Words words) {
    for (auto& word : words)
        for (char& c : word) if (c >= '1' && c <= '9') c = 'a' + (c - '1');
    return words;
}

// 4.5) перенос цифр в конец
Words digitsLast(const Words& words) {
    Words result;
    for (const auto& word : words) {
        std::string digits, letters;
        for (char c : word) {
            if (digit(c)) digits += c;
            else letters += c;
        }
        result.push_back(letters + digits);
    }
    return result;
}

// 4.6) вертикальный вывод
void vertical(const Words& words) {
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i > 0) std::cout << '\n';
        for (char c : words[i]) std::cout << c << '\n';
    }
}

// 4.7) вывод по колонкам
void columns(const Words& words) {
    const std::size_t threeColumnsFrom = 10;
    std::size_t count = words.size() >= threeColumnsFrom ? 3 : 2;
    std::vector<std::size_t> widths(count, 0);
    for (std::size_t i = 0; i < words.size(); ++i)
        if (words[i].length() > widths[i % count]) widths[i % count] = words[i].length();
    for (std::size_t i = 0; i < words.size(); ++i) {
        std::size_t col = i % count;
        if (col > 0) std::cout << "  ";
        for (std::size_t pad = words[i].length(); pad < widths[col]; ++pad) std::cout << ' ';
        std::cout << words[i];
        if (col == count - 1 || i + 1 == words.size()) std::cout << '\n';
    }
}

std::vector<int> signature(const std::string& word) {
    std::vector<int> count(36, 0);
    for (char c : word) {
        if (digit(c)) ++count[26 + c - '0'];
        else ++count[lower(c) - 'a'];
    }
    return count;
}

// индивидуальное задание 3) анаграммы
void anagrams(const Words& words) {
    std::vector<Words> groups;
    std::vector<std::vector<int>> keys;
    for (const auto& word : words) {
        auto key = signature(word);
        std::size_t group = 0;
        while (group < keys.size() && keys[group] != key) ++group;
        if (group == keys.size()) {
            keys.push_back(key);
            groups.push_back(Words{});
        }
        groups[group].push_back(word);
    }
    for (const auto& group : groups) printWords(group);
}

using Positions = std::vector<std::size_t>;

// 5.1) линейный поиск
Positions linear(const std::string& text, const std::string& pattern) {
    Positions result;
    std::size_t n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return result;
    for (std::size_t i = 0; i <= n - m; ++i) {
        std::size_t j = 0;
        while (j < m && text[i + j] == pattern[j]) ++j;
        if (j == m) result.push_back(i);
    }
    return result;
}

// 5.2) поиск КМП
Positions kmp(const std::string& text, const std::string& pattern) {
    Positions result;
    std::size_t m = pattern.length();
    if (m == 0 || m > text.length()) return result;
    Positions prefix(m, 0);
    for (std::size_t i = 1, j = 0; i < m; ++i) {
        while (j > 0 && pattern[i] != pattern[j]) j = prefix[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        prefix[i] = j;
    }
    for (std::size_t i = 0, j = 0; i < text.length(); ++i) {
        while (j > 0 && text[i] != pattern[j]) j = prefix[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == m) {
            result.push_back(i + 1 - m);
            j = prefix[j - 1];
        }
    }
    return result;
}

// 5.3) поиск Бойера–Мура
Positions boyerMoore(const std::string& text, const std::string& pattern) {
    Positions result;
    std::size_t n = text.length(), m = pattern.length();
    if (m == 0 || m > n) return result;
    std::array<std::size_t, 256> last{};
    for (std::size_t i = 0; i < m; ++i) last[static_cast<unsigned char>(pattern[i])] = i + 1;

    for (std::size_t i = 0; i <= n - m;) {
        std::size_t j = m;
        while (j > 0 && text[i + j - 1] == pattern[j - 1]) --j;
        if (j == 0) {
            result.push_back(i);
            ++i; // сохраняем перекрывающиеся вхождения
        } else {
            auto pos = last[static_cast<unsigned char>(text[i + j - 1])];
            i += j > pos ? j - pos : 1;
        }
    }
    return result;
}

struct SearchResult {
    Positions positions;
    double micros;
    bool stable;
};

using Search = Positions (*)(const std::string&, const std::string&);

SearchResult measure(Search search, const std::string& text,
                            const std::string& pattern, int repeats) {
    using Clock = std::chrono::steady_clock;
    SearchResult result{{}, 0, true};
    for (int i = 0; i < repeats; ++i) {
        auto start = Clock::now();
        auto positions = search(text, pattern);
        auto finish = Clock::now();
        result.micros += std::chrono::duration<double, std::micro>(finish - start).count();
        if (i == 0) result.positions = positions;
        else if (result.positions != positions) result.stable = false;
    }
    result.micros /= repeats;
    return result;
}

// 5) вывод позиций и сравнение времени
void compareSearch(const std::string& text, const std::string& pattern,
                          int repeats, bool showPositions) {
    const char* names[] = {"Линейный", "КМП", "Бойер-Мур"};
    const Search methods[] = {linear, kmp, boyerMoore};
    Positions expected;
    bool same = true;
    for (int i = 0; i < 3; ++i) {
        auto result = measure(methods[i], text, pattern, repeats);
        if (i == 0) expected = result.positions;
        if (!result.stable || expected != result.positions) same = false;
        std::cout << names[i] << ": " << std::fixed << std::setprecision(3)
                  << result.micros << " мкс, найдено " << result.positions.size();
        if (showPositions) {
            std::cout << ", позиции:";
            for (auto pos : result.positions) std::cout << ' ' << pos;
        }
        std::cout << '\n';
    }
    std::cout << (same ? "Результаты совпали.\n" : "Результаты различаются.\n");
}

// 5) замеры на разных текстах и образцах
void benchmark() {
    const std::string shortPattern = "abcde";
    const std::string longPattern = "abcdefghijklmnopqrst";
    std::string shortText(1000, 'x');
    std::string longText(100000, 'x');
    for (std::size_t j = 0; j < shortPattern.length(); ++j) shortText[123 + j] = shortPattern[j];
    for (std::size_t j = 0; j < longPattern.length(); ++j) longText[56789 + j] = longPattern[j];

    std::cout << "1000 / 5, обычный текст, 1000 прогонов\n";
    compareSearch(shortText, shortPattern, 1000, true);
    std::cout << "100000 / 5, обычный текст, 100 прогонов\n";
    compareSearch(longText, shortPattern, 100, true);
    std::cout << "100000 / 20, обычный текст, 100 прогонов\n";
    compareSearch(longText, longPattern, 100, true);

    longText = std::string(100000, 'a');
    longText[longText.length() - 1] = 'b';
    std::string repeatedPattern(19, 'a');
    repeatedPattern += 'b';
    std::cout << "100000 / 20, повторяющиеся символы, 100 прогонов\n";
    compareSearch(longText, repeatedPattern, 100, true);
}

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// 1) ввод с клавиатуры и из файла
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

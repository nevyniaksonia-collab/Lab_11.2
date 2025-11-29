#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Функція 1: Знаходить довжину найдовшої послідовності цифр в рядку
size_t MaxLengthInString(const string& s)
{
    size_t maxLen = 0;
    size_t start = 0;
    size_t finish = 0;
    size_t len = 0;

    while ((start = s.find_first_of("0123456789", finish)) != string::npos)
    {
        finish = s.find_first_not_of("0123456789", start);

        if (finish == string::npos)
            finish = s.length();

        len = finish - start;

        // Ручне порівняння (замість std::max)
        if (len > maxLen)
            maxLen = len;

        start = finish;
    }

    return maxLen;
}

// Функція 2: Читає файл і знаходить максимум серед усіх рядків
size_t FindMaxDigitSequenceInFile(const string& filename)
{
    ifstream fin(filename);
    if (!fin.is_open())
    {
        return 0;
    }

    string line;
    size_t globalMax = 0;

    while (getline(fin, line))
    {
        size_t lineMax = MaxLengthInString(line);

        // Ручне порівняння з глобальним максимумом
        if (lineMax > globalMax)
        {
            globalMax = lineMax;
        }
    }

    fin.close();
    return globalMax;
}

#ifndef UNIT_TEST 
int main()
{
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    // Перевіряємо, чи існує файл, щоб вивести зрозумілу помилку
    ifstream check(filename);
    if (!check.good())
    {
        cout << "Error: File not found!" << endl;
        return 1;
    }
    check.close();

    size_t maxDigits = FindMaxDigitSequenceInFile(filename);

    cout << "Maximum number of consecutive digits in file: " << maxDigits << endl;

    return 0;
}
#endif
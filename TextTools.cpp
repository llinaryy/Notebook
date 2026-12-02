#include "TextTools.h"
#include "NoteException.h"
#include <iostream>
#include <fstream>   // файловые потоки: ifstream - чтение из файла
#include <sstream>   // строковые потоки: istringstream и ostringstream
#include <cctype>    // isspace - проверка, что символ пробельный

// Проверяем, что предложение начинается с тире. Пробелы, табы и переносы строк перед тире пропускаем.
// В start записываем номер символа, с которого начинается само предложение
bool startsWithDash(const std::string& sentence, int& start) {
    int length = sentence.length();
    int i = 0;
    while (i < length && isspace((unsigned char)sentence[i])) {
        i++;                                   // пропускаем пробельные символы
    }
    start = i;
    if (i >= length) {
        return false;                          // в предложении были одни пробелы
    }
    if (sentence[i] == '-') {
        return true;                           // обычный дефис-минус
    }
    if (sentence.compare(i, 3, "\xE2\x80\x94") == 0) {
        return true;                           // длинное тире "—", в файле в кодировке UTF-8 оно занимает 3 байта
    }
    if (sentence.compare(i, 3, "\xE2\x80\x93") == 0) {
        return true;                           // среднее тире "–" в UTF-8
    }
    unsigned char first = (unsigned char)sentence[i];
    if (first == 150 || first == 151) {
        return true;                           // эти же тире, если файл в кодировке Windows-1251
    }
    return false;
}

// Смотрим одно предложение, и если оно с тире, то добавляем его в result
void checkSentence(const std::string& sentence, std::ostringstream& result, int& found) {
    int start = 0;
    if (startsWithDash(sentence, start)) {
        found++;                                          // нашли ещё одно предложение
        std::string clean = sentence.substr(start);       // берём предложение без пробелов в начале
        for (int i = 0; i < (int)clean.length(); i++) {
            if (clean[i] == '\n') {
                clean[i] = ' ';                           // если предложение шло на нескольких строках, склеиваем в одну
            }
        }
        result << found << ") " << clean << std::endl;    // записываем в строковый поток
    }
}

void showDashSentences(const std::string& fileName) {
    std::ifstream file(fileName.c_str());                 // открываем файл для чтения
    if (!file.is_open()) {                                // если файла нет или он не открылся
        throw NoteException("Cannot open the file for reading: " + fileName);
    }

    std::string text;                                     // сюда соберём весь текст из файла
    std::string line;
    while (std::getline(file, line)) {                    // читаем файл по строкам, пока строки не кончатся
        text = text + line + "\n";                        // добавляем строку и перенос
    }
    file.close();                                         // файл больше не нужен, закрываем

    std::istringstream stream(text);                      // строковый поток для чтения: читаем из text как из файла
    std::ostringstream result;                            // строковый поток для записи: сюда складываем найденное
    std::string sentence;                                 // сюда по буквам собираем текущее предложение
    int found = 0;                                        // сколько нашли предложений с тире
    char symbol;
    while (stream.get(symbol)) {                          // get читает по одному символу
        sentence = sentence + symbol;
        if (symbol == '.' || symbol == '!' || symbol == '?') {   // знак в конце - предложение закончилось
            checkSentence(sentence, result, found);
            sentence = "";                                // начинаем собирать новое предложение
        }
    }
    checkSentence(sentence, result, found);               // последнее предложение могло быть без точки в конце

    if (found == 0) {
        std::cout << "There are no sentences that start with a dash." << std::endl;
    }
    else {
        std::cout << result.str();                        // str() достаёт из потока готовый текст
    }
}
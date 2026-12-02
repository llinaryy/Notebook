#ifndef TEXTTOOLS_H   // чтобы файл не подключился два раза
#define TEXTTOOLS_H

#include <string>

// Читает текст из файла и выводит на экран только те предложения,
// которые начинаются с тире (перед тире могут быть только пробелы)
void showDashSentences(const std::string& fileName);

#endif
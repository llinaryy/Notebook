#ifndef NOTEEXCEPTION_H   // чтобы файл не подключился два раза
#define NOTEEXCEPTION_H

#include <stdexcept>      // тут есть runtime_error, от него наследуем свой класс ошибки
#include <string>         // для текста (std::string)

// Свой класс для ошибок. Если в программе что-то не так (неправильная дата, нет такого номера,
// файл не открылся), то "бросаем" (throw) его вместе с текстом, что случилось.
class NoteException : public std::runtime_error {   // наследуем от runtime_error, он умеет хранить текст ошибки
private:
    // своих данных нет
protected:
    // тут тоже ничего нет
public:
    NoteException(const std::string& message);   // конструктор, message - текст ошибки
    NoteException(const NoteException& other);   // конструктор копирования
    virtual ~NoteException() noexcept;           // деструктор
};

#endif

#ifndef NOTEBOOK_H   // чтобы файл не подключился два раза
#define NOTEBOOK_H

#include <string>
#include "NOTE.h"    // нужен класс NOTE, его записи будем хранить

// Контейнер "Записная книжка": хранит записи NOTE. Без STL, свой динамический массив указателей.
class Notebook {
private:
    NOTE** items_;   // массив указателей на записи (две звёздочки - это указатель на указатели)
    int count_;      // сколько записей сейчас хранится

protected:
    // тут ничего нет

public:
    Notebook();                                 // пустая книжка
    Notebook(const NOTE& first);                // книжка, в которую сразу кладём одну запись
    Notebook(const Notebook& other);            // конструктор копирования (копирует все записи)
    ~Notebook();                                // деструктор, удаляет все записи

    Notebook& operator=(const Notebook& other); // оператор присваивания
    NOTE& operator[](int index) const;          // book[0] вернёт первую запись

    void add(const NOTE& note);                     // добавить в конец
    void insert(int position, const NOTE& note);    // добавить на нужное место (номера с нуля)
    void remove(int index);                         // удалить по номеру (номера с нуля)
    void clear();                                   // удалить все записи
    int getCount() const;                           // сколько сейчас записей
    NOTE& get(int index) const;                     // взять запись по номеру
    void sortByBirthday();                          // упорядочить по дням рождения
    int printByPhone(const std::string& phone) const;   // показать записи с таким телефоном, вернёт сколько нашли
    void printAll() const;                          // показать все записи
};

#endif
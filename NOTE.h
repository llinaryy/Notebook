#ifndef NOTE_H   // чтобы файл не подключился два раза
#define NOTE_H

#include <string>     // для текста (std::string)
#include <iostream>   // для потоков ввода и вывода (cin, cout)

// Класс NOTE - одна запись в записной книжке: фамилия, имя, номер телефона и день рождения
class NOTE {
private:   // private - эти данные видно только внутри самого класса
    std::string surname_;   // фамилия (подчёркивание в конце - так мы помечаем поля класса)
    std::string name_;      // имя
    std::string phone_;     // номер телефона (строкой, потому что может быть плюс в начале)
    int birthday_[3];       // день рождения - массив из трёх чисел: [0] день, [1] месяц, [2] год

protected:   // protected - видно в классе и в наследниках
    // тут ничего нет

public:   // public - доступно отовсюду
    NOTE();                                                     // конструктор без параметров
    NOTE(const std::string& surname, const std::string& name,
        const std::string& phone, int day, int month, int year);   // конструктор с параметрами
    NOTE(const NOTE& other);                                    // конструктор копирования
    ~NOTE();                                                    // деструктор

    NOTE& operator=(const NOTE& other);         // оператор присваивания (a = b)
    bool operator==(const NOTE& other) const;   // оператор сравнения (a == b)
    bool operator<(const NOTE& other) const;    // оператор "меньше" (a < b), сравниваем по дню рождения

    // Операторы ввода и вывода. Слева у них стоит cin или cout, а не наш объект,
    // поэтому делаем их дружественными функциями (friend), как в методичке
    friend std::istream& operator>>(std::istream& in, NOTE& note);        // cin >> note
    friend std::ostream& operator<<(std::ostream& out, const NOTE& note); // cout << note

    void setSurname(const std::string& value);   // set-функции, чтобы записать значение
    void setName(const std::string& value);
    void setPhone(const std::string& value);
    void setBirthday(int day, int month, int year);

    std::string getSurname() const;              // get-функции, чтобы посмотреть значение
    std::string getName() const;
    std::string getPhone() const;
    int getBirthday(int index) const;            // index: 0 - день, 1 - месяц, 2 - год

    static void checkDate(int day, int month, int year);   // проверка даты, если неверная - ошибка
};

#endif
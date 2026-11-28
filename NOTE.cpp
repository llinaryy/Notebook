#include "NOTE.h"            // наш заголовочный файл
#include "NoteException.h"   // наш класс для ошибок
#include <cctype>            // нужен для isdigit (проверяем, что символ - цифра)

// Читаем одно целое число. Сначала читаем всю строку, потом делаем из неё число.
// Если ввели не число, выдаём ошибку с понятным текстом
int readNumber(std::istream& in, const std::string& prompt) {
    std::cout << prompt;            // выводим подсказку
    std::string line;               // сюда запишем строку
    std::getline(in, line);         // getline читает всю строку до Enter
    try {
        return std::stoi(line);     // stoi делает из строки число
    }
    catch (...) {                   // три точки значит "поймать любую ошибку"
        throw NoteException("Please enter a whole number");
    }
}

// ---------- Конструкторы и деструктор ----------

NOTE::NOTE() : surname_(""), name_(""), phone_("") {   // сразу задаём пустые строки
    birthday_[0] = 0;   // массив заполняем нулями, пока даты нет
    birthday_[1] = 0;
    birthday_[2] = 0;
    std::cout << "[Default constructor] NOTE" << std::endl;   // пишем, что вызвался конструктор
}

NOTE::NOTE(const std::string& surname, const std::string& name,
    const std::string& phone, int day, int month, int year) {
    birthday_[0] = 0;   // сначала нули, чтобы в массиве не было мусора
    birthday_[1] = 0;
    birthday_[2] = 0;
    setSurname(surname);             // записываем через set-функции, в них есть проверки
    setName(name);
    setPhone(phone);
    setBirthday(day, month, year);
    std::cout << "[Parameter constructor] NOTE: " << surname_ << " " << name_ << std::endl;
}

NOTE::NOTE(const NOTE& other)
    : surname_(other.surname_), name_(other.name_), phone_(other.phone_)   // строки просто копируем
{
    for (int i = 0; i < 3; i++) {
        birthday_[i] = other.birthday_[i];   // массив копируем по одному числу
    }
    std::cout << "[Copy constructor] NOTE: " << surname_ << " " << name_ << std::endl;
}

NOTE::~NOTE() {
    std::cout << "[Destructor] NOTE: " << surname_ << " " << name_ << std::endl;
}

// ---------- Операторы ----------

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {                    // проверка, что не присваиваем объект самому себе (a = a)
        surname_ = other.surname_;           // копируем все поля
        name_ = other.name_;
        phone_ = other.phone_;
        for (int i = 0; i < 3; i++) {
            birthday_[i] = other.birthday_[i];
        }
    }
    return *this;                            // возвращаем сам объект
}

bool NOTE::operator==(const NOTE& other) const {
    // считаем, что это одна и та же запись, если совпали фамилия, имя и телефон
    return surname_ == other.surname_ && name_ == other.name_ && phone_ == other.phone_;
}

bool NOTE::operator<(const NOTE& other) const {
    // сравниваем дни рождения как даты: сначала год, потом месяц, потом день
    if (birthday_[2] != other.birthday_[2]) {
        return birthday_[2] < other.birthday_[2];   // годы разные - решает год
    }
    if (birthday_[1] != other.birthday_[1]) {
        return birthday_[1] < other.birthday_[1];   // годы одинаковые, месяцы разные - решает месяц
    }
    return birthday_[0] < other.birthday_[0];       // иначе решает день
}

std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string surname, name, phone;       // сюда временно запишем то, что вводим
    std::cout << "Surname: ";
    std::getline(in, surname);              // getline читает строку целиком
    std::cout << "Name: ";
    std::getline(in, name);
    std::cout << "Phone number: ";
    std::getline(in, phone);
    int day = readNumber(in, "Birth day: ");        // число читаем нашей функцией сверху
    int month = readNumber(in, "Birth month: ");
    int year = readNumber(in, "Birth year: ");
    note.setSurname(surname);               // записываем через set-функции, в них есть проверки
    note.setName(name);
    note.setPhone(phone);
    note.setBirthday(day, month, year);
    return in;                              // возвращаем поток, чтобы можно было писать цепочкой
}

std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << "Surname: " << note.surname_ << std::endl;   // friend, поэтому видим private поля
    out << "Name: " << note.name_ << std::endl;
    out << "Phone number: " << note.phone_ << std::endl;
    out << "Birthday: ";
    if (note.birthday_[0] < 10) {
        out << "0";                                     // перед маленьким числом ставим ноль (05, а не 5)
    }
    out << note.birthday_[0] << ".";
    if (note.birthday_[1] < 10) {
        out << "0";
    }
    out << note.birthday_[1] << "." << note.birthday_[2] << std::endl;
    return out;                                         // возвращаем поток
}

// ---------- Проверка даты ----------

void NOTE::checkDate(int day, int month, int year) {
    if (year < 1900 || year > 2100 || month < 1 || month > 12 || day < 1) {
        throw NoteException("Wrong birth date. Year is from 1900 to 2100, month is from 1 to 12, day starts from 1");
    }
    int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };   // сколько дней в каждом месяце
    bool leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);    // проверка на високосный год
    if (leapYear) {
        daysInMonth[1] = 29;                // в високосный год в феврале 29 дней
    }
    if (day > daysInMonth[month - 1]) {     // month - 1, потому что в массиве нумерация с нуля
        throw NoteException("This date does not exist");   // например 31.02.2000
    }
}

// ---------- set / get ----------

void NOTE::setSurname(const std::string& value) {
    if (value.empty()) {                    // фамилия не должна быть пустой
        throw NoteException("Surname must not be empty");
    }
    surname_ = value;
}

void NOTE::setName(const std::string& value) {
    if (value.empty()) {
        throw NoteException("Name must not be empty");
    }
    name_ = value;
}

void NOTE::setPhone(const std::string& value) {
    int start = 0;                          // с какого символа проверяем цифры
    if (!value.empty() && value[0] == '+') {
        start = 1;                          // плюс в начале разрешён, его пропускаем
    }
    int length = value.length();            // длина строки
    bool phoneOk = (length - start >= 5 && length - start <= 15);   // цифр должно быть от 5 до 15
    for (int i = start; phoneOk && i < length; i++) {
        if (!isdigit((unsigned char)value[i])) {   // все остальные символы должны быть цифрами
            phoneOk = false;
        }
    }
    if (!phoneOk) {
        throw NoteException("Wrong phone number. Use only digits (a plus can be at the start), from 5 to 15 digits");
    }
    phone_ = value;
}

void NOTE::setBirthday(int day, int month, int year) {
    checkDate(day, month, year);            // если дата неправильная, тут будет ошибка и ничего не запишется
    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

std::string NOTE::getSurname() const { return surname_; }
std::string NOTE::getName() const { return name_; }
std::string NOTE::getPhone() const { return phone_; }

int NOTE::getBirthday(int index) const {
    if (index < 0 || index > 2) {           // в массиве только три числа
        throw NoteException("Birthday has only 3 parts: 0 - day, 1 - month, 2 - year");
    }
    return birthday_[index];
}
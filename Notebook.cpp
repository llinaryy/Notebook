#include "Notebook.h"
#include "NoteException.h"

// ---------- Конструкторы и деструктор ----------

Notebook::Notebook() : items_(nullptr), count_(0) {   // пустая книжка: массива нет, записей 0
    std::cout << "[Default constructor] Notebook" << std::endl;
}

Notebook::Notebook(const NOTE& first) : items_(nullptr), count_(0) {
    std::cout << "[Parameter constructor] Notebook" << std::endl;
    add(first);                                       // добавляем через уже написанную функцию add
}

Notebook::Notebook(const Notebook& other) : items_(nullptr), count_(other.count_) {
    if (count_ > 0) {
        items_ = new NOTE * [count_];                   // новый массив указателей
        for (int i = 0; i < count_; i++) {
            items_[i] = new NOTE(*other.items_[i]);   // для каждой записи делаем свою копию
        }
    }
    std::cout << "[Copy constructor] Notebook" << std::endl;
}

Notebook::~Notebook() {
    std::cout << "[Destructor] Notebook" << std::endl;
    clear();                                          // удаляем все записи и сам массив
}

// ---------- Операторы ----------

Notebook& Notebook::operator=(const Notebook& other) {
    if (this != &other) {                             // проверка, что не присваиваем самому себе
        clear();                                      // сначала очищаем то, что было
        count_ = other.count_;
        if (count_ > 0) {
            items_ = new NOTE * [count_];
            for (int i = 0; i < count_; i++) {
                items_[i] = new NOTE(*other.items_[i]);   // копируем каждую запись
            }
        }
    }
    return *this;
}

NOTE& Notebook::operator[](int index) const {
    return get(index);                                // get проверит номер, и если он неправильный, выдаст ошибку
}

// ---------- Работа с записями ----------

void Notebook::add(const NOTE& note) {
    insert(count_, note);                             // добавить в конец - это вставка на место после последней
}

void Notebook::insert(int position, const NOTE& note) {
    if (position < 0 || position > count_) {          // можно вставить от начала и до конца (включая конец)
        throw NoteException("There is no such position");
    }
    NOTE* copy = new NOTE(note);                      // делаем свою копию записи в динамической памяти
    NOTE** newItems = new NOTE * [count_ + 1];          // новый массив, на один элемент больше
    for (int i = 0; i < position; i++) {
        newItems[i] = items_[i];                      // всё, что стоит до нового места, переносим как есть
    }
    newItems[position] = copy;                        // на нужное место ставим новую запись
    for (int i = position; i < count_; i++) {
        newItems[i + 1] = items_[i];                  // остальные сдвигаем на одно место вправо
    }
    delete[] items_;                                  // удаляем только старый массив указателей, сами записи остаются
    items_ = newItems;                                // теперь указатель смотрит на новый массив
    count_++;                                         // записей стало на одну больше
}

void Notebook::remove(int index) {
    if (index < 0 || index >= count_) {               // проверяем, что такой номер есть
        throw NoteException("There is no note with this number");
    }
    delete items_[index];                             // удаляем саму запись (сработает её деструктор)
    if (count_ == 1) {                                // если запись была одна, массив больше не нужен
        delete[] items_;
        items_ = nullptr;
        count_ = 0;
        return;                                       // выходим из функции
    }
    NOTE** newItems = new NOTE * [count_ - 1];          // новый массив, на один элемент меньше
    int j = 0;                                        // j - номер места в новом массиве
    for (int i = 0; i < count_; i++) {
        if (i != index) {                             // удалённую пропускаем
            newItems[j] = items_[i];
            j++;
        }
    }
    delete[] items_;
    items_ = newItems;
    count_--;
}

void Notebook::clear() {
    for (int i = 0; i < count_; i++) {
        delete items_[i];                             // удаляем каждую запись
    }
    delete[] items_;                                  // удаляем массив указателей
    items_ = nullptr;
    count_ = 0;
}

int Notebook::getCount() const { return count_; }

NOTE& Notebook::get(int index) const {
    if (index < 0 || index >= count_) {
        throw NoteException("There is no note with this number");
    }
    return *items_[index];                            // звёздочка даёт саму запись, а не указатель на неё
}

void Notebook::sortByBirthday() {
    // сортировка пузырьком: сравниваем соседние записи и меняем местами, если они стоят неправильно
    for (int i = 0; i < count_ - 1; i++) {
        for (int j = 0; j < count_ - 1 - i; j++) {
            if (*items_[j + 1] < *items_[j]) {        // наш оператор <, у следующей день рождения раньше
                NOTE* temp = items_[j];               // меняем местами указатели, сами записи не копируем
                items_[j] = items_[j + 1];
                items_[j + 1] = temp;
            }
        }
    }
}

int Notebook::printByPhone(const std::string& phone) const {
    int found = 0;                                    // сколько записей нашли
    for (int i = 0; i < count_; i++) {
        if (items_[i]->getPhone() == phone) {         // стрелка -> вызывает функцию объекта по указателю
            std::cout << *items_[i] << std::endl;     // тут работает наш operator<<
            found++;
        }
    }
    return found;
}

void Notebook::printAll() const {
    if (count_ == 0) {
        std::cout << "The notebook is empty." << std::endl;
        return;
    }
    for (int i = 0; i < count_; i++) {
        std::cout << "Number " << i + 1 << std::endl;   // номера для нас начинаем с 1
        std::cout << *items_[i] << std::endl;
    }
}
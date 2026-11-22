#include "NoteException.h"   // подключаем наш заголовочный файл
#include <iostream>          // чтобы выводить на экран (cout)

// Конструктор: текст ошибки отдаём в runtime_error, он его запоминает. Потом через what() можно его получить
NoteException::NoteException(const std::string& message) : std::runtime_error(message) {
    std::cout << "[Parameter constructor] NoteException" << std::endl;   // пишем, что вызвался конструктор
}

// Конструктор копирования: делает копию ошибки
NoteException::NoteException(const NoteException& other) : std::runtime_error(other) {
    std::cout << "[Copy constructor] NoteException" << std::endl;
}

// Деструктор: срабатывает, когда ошибку уже обработали
NoteException::~NoteException() noexcept {
    std::cout << "[Destructor] NoteException" << std::endl;
}
#include <iostream>   // для ввода и вывода (cout, cin)
#include <string>     // для строк (std::string), stoi и to_string
#include "NOTE.h"     // наши классы (в кавычках - наши файлы из проекта)
#include "Notebook.h"
#include "NoteException.h"
#include "TextTools.h"

// Выводим подсказку и читаем всю строку целиком (с пробелами)
std::string inputString(const std::string& prompt) {
    std::cout << prompt;                 // выводим подсказку
    std::string line;                    // сюда запишем то, что введём
    std::getline(std::cin, line);        // getline читает всю строку до Enter
    return line;
}

// Читаем целое число. Если ввели не число, выдаём ошибку с понятным текстом
int inputInt(const std::string& prompt) {
    std::string line = inputString(prompt);
    try {
        return std::stoi(line);          // stoi делает из строки число
    }
    catch (...) {                        // три точки значит "поймать любую ошибку"
        throw NoteException("Please enter a whole number");
    }
}

// Вводим номер записи (мы считаем с 1, а программа с 0, поэтому отнимаем 1)
int inputIndex(const Notebook& notebook) {
    int number = inputInt("Enter the number of the note (1-" + std::to_string(notebook.getCount()) + "): ");
    return number - 1;
}

// Добавляем новую запись на любое место
void addNote(Notebook& notebook) {
    int position = inputInt("Position for the new note (1-" + std::to_string(notebook.getCount() + 1) + "): ") - 1;
    if (position < 0 || position > notebook.getCount()) {   // сначала проверяем место, чтобы зря не вводить данные
        throw NoteException("There is no such position");
    }
    NOTE note;                           // пустая запись
    std::cin >> note;                    // заполняем её нашим оператором >>
    notebook.insert(position, note);     // кладём в книжку (она сделает свою копию)
    std::cout << "Note added." << std::endl;
}

// Меню, где меняем данные одной записи
void editNote(NOTE& note) {
    std::cout << "1 - Surname\n2 - Name\n3 - Phone number\n4 - Birthday\n";
    int choice = inputInt("What to change: ");
    if (choice == 1) {
        note.setSurname(inputString("New surname: "));
    }
    else if (choice == 2) {
        note.setName(inputString("New name: "));
    }
    else if (choice == 3) {
        note.setPhone(inputString("New phone number: "));
    }
    else if (choice == 4) {
        int day = inputInt("New birth day: ");
        int month = inputInt("New birth month: ");
        int year = inputInt("New birth year: ");
        note.setBirthday(day, month, year);   // если дата неправильная, будет ошибка и старая дата останется
    }
    else {
        throw NoteException("There is no such menu item");
    }
    std::cout << "Data changed." << std::endl;
}

int main() {
    Notebook notebook;                   // наша записная книжка (обычная переменная, в конце программы удалится сама)

    bool running = true;                 // пока true, меню показывается снова и снова
    while (running) {
        std::cout << "\n===== NOTEBOOK =====\n"
            << "1 - Add a note\n"
            << "2 - Remove a note\n"
            << "3 - Show all notes\n"
            << "4 - Edit a note\n"
            << "5 - Sort notes by birthday\n"
            << "6 - Find a person by phone number\n"
            << "7 - Show sentences from a file that start with a dash\n"
            << "8 - Copy test (copy constructor of the whole notebook)\n"
            << "9 - Compare two notes (operator ==)\n"
            << "0 - Exit\n";

        try {                            // всё, что может выдать ошибку, находится внутри try
            int choice = inputInt("Your choice: ");

            if (choice == 1) {
                addNote(notebook);
            }
            else if (choice == 2) {
                notebook.printAll();     // сначала показываем все, чтобы выбрать номер
                if (notebook.getCount() > 0) {
                    notebook.remove(inputIndex(notebook));
                    std::cout << "Removed." << std::endl;
                }
            }
            else if (choice == 3) {
                notebook.printAll();
            }
            else if (choice == 4) {
                notebook.printAll();
                if (notebook.getCount() > 0) {
                    editNote(notebook[inputIndex(notebook)]);   // notebook[...] - это наш оператор []
                }
            }
            else if (choice == 5) {
                notebook.sortByBirthday();
                std::cout << "Sorted." << std::endl;
            }
            else if (choice == 6) {
                std::string phone = inputString("Phone number to find: ");
                if (notebook.printByPhone(phone) == 0) {        // если ничего не нашли
                    std::cout << "There is no person with this phone number." << std::endl;
                }
            }
            else if (choice == 7) {
                showDashSentences(inputString("File name (for example text.txt): "));
            }
            else if (choice == 8) {
                Notebook copy(notebook);   // тут вызывается конструктор копирования Notebook
                std::cout << "The copy is created. Its content:" << std::endl;
                copy.printAll();
            }                              // здесь copy удаляется сам, будут видны деструкторы
            else if (choice == 9) {
                if (notebook.getCount() < 2) {
                    throw NoteException("Two notes are needed for comparison");
                }
                notebook.printAll();
                NOTE& first = notebook[inputIndex(notebook)];
                NOTE& second = notebook[inputIndex(notebook)];
                if (first == second) {     // наш оператор ==
                    std::cout << "These notes are the same." << std::endl;
                }
                else {
                    std::cout << "These notes are different." << std::endl;
                }
            }
            else if (choice == 0) {
                running = false;           // цикл while закончится
            }
            else {
                std::cout << "There is no such menu item." << std::endl;
            }
        }
        catch (const std::exception& error) {   // ловим любую ошибку и выводим её текст
            std::cout << "Error: " << error.what() << std::endl;   // what() выдаёт текст ошибки
        }
    }

    std::cout << "Goodbye." << std::endl;
    return 0;                              // при выходе сработает деструктор notebook и удалит все записи
}
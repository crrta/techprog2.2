#define NOMINMAX
#include "Registry.h"
#include "Aeroflot.h"
#include "ExpressAeroflot.h"
#include "TextProcessor.h"
#include "Exceptions.h"
#include <iostream>
#include <string>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

static void enableRussianConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif
}

static int toInt(const std::string& s) {
    try { return std::stoi(s); }
    catch (...) { throw InputError("ожидалось целое число"); }
}

static int readInt(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return toInt(line);
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

static void showMainMenu() {
    std::cout << "\nМеню\n"
        << "1. Добавить запись\n"
        << "2. Показать все\n"
        << "3. Редактировать запись\n"
        << "4. Удалить запись\n"
        << "5. Сортировать по алфавиту пунктов\n"
        << "6. Найти по типу самолета\n"
        << "7. Задание 2 (файловые/строковые потоки)\n"
        << "0. Выход\n";
}

static void run() {
    enableRussianConsole();
    Registry reg;
    while (true) {
        try {
            showMainMenu();
            int choice = readInt("> ");
            if (choice == 0) break;
            switch (choice) {
            case 1: {
                int t = readInt("Тип (1 - Aeroflot, 2 - ExpressAeroflot): ");
                Record* rec = nullptr;
                if (t == 1) rec = new Aeroflot();
                else if (t == 2) rec = new ExpressAeroflot();
                else throw InputError("неизвестный тип записи");
                try {
                    rec->input(std::cin);
                    int pos = readInt("Позиция вставки (0.." + std::to_string(reg.getSize()) + "): ");
                    reg.insertAt(pos, rec);
                }
                catch (...) {
                    delete rec;
                    throw;
                }
                std::cout << "Запись добавлена.\n";
                break;
            }
            case 2: reg.printAll(std::cout); break;
            case 3: reg.editAt(readInt("Позиция для редактирования: ")); break;
            case 4: reg.removeAt(readInt("Позиция для удаления: ")); break;
            case 5: reg.sortByDestination(); std::cout << "Отсортировано.\n"; break;
            case 6: reg.findByAircraftType(readLine("Тип самолета: "), std::cout); break;
            case 7: {
                TextProcessor tp;
                tp.reverseThreeSentences(readLine("Путь к файлу: "), std::cout);
                break;
            }
            default: std::cout << "Нет такого пункта.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Исключение: " << e.what() << "\n";
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    run();
    return 0;
}
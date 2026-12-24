/*
 * Курсовая работа: Личный бюджет
 * Дисциплина: Основы программирования
 * Язык: C++
 *
 * Программа для учёта личных доходов и расходов.
 * Хранение данных в текстовом файле.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Структура одной транзакции (доход или расход)
struct Transaction {
    string date;         // Дата (например 15.12.2026)
    string type;         // "income" или "expense"
    string category;     // Категория (Зарплата, Еда и т.д.)
    double amount;       // Сумма
    string description;  // Описание
};

// Класс для работы с бюджетом
class Budget {
private:
    Transaction* data;   // Динамический массив транзакций
    int count;           // Текущее количество записей
    int capacity;        // Выделенная ёмкость массива
    string filename;     // Имя файла для хранения данных

    // Увеличение размера динамического массива
    void makeBigger() {
        int newCapacity = capacity * 2;
        Transaction* newData = new Transaction[newCapacity];

        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Конструктор
    Budget() {
        capacity = 5;
        count = 0;
        data = new Transaction[capacity];
        filename = "budget_data.txt";
    }

    // Деструктор — освобождение памяти
    ~Budget() {
        delete[] data;
    }

    // Добавление новой транзакции
    void add() {
        if (count >= capacity) {
            makeBigger();
        }

        cout << "\n--- Добавление транзакции ---\n";

        cout << "Дата (ДД.ММ.ГГГГ): ";
        getline(cin, data[count].date);

        cout << "Тип (1 - Доход, 2 - Расход): ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            data[count].type = "income";
        } else {
            data[count].type = "expense";
        }

        cout << "Категория: ";
        getline(cin, data[count].category);

        cout << "Сумма: ";
        cin >> data[count].amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Описание: ";
        getline(cin, data[count].description);

        count++;
        cout << "Транзакция успешно добавлена!\n";
    }

    // Вывод всех транзакций
    void showAll() {
        if (count == 0) {
            cout << "\nСписок транзакций пуст.\n";
            return;
        }

        cout << "\n===== Все транзакции =====\n";
        cout << "N  Дата         Тип      Категория      Сумма      Описание\n";
        cout << "---------------------------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            string typeRu = (data[i].type == "income") ? "Доход" : "Расход";

            cout << (i + 1) << "  "
                 << data[i].date << "  "
                 << typeRu << "   "
                 << data[i].category << "   "
                 << fixed << setprecision(2) << data[i].amount << "   "
                 << data[i].description << "\n";
        }
        cout << "---------------------------------------------------------------\n";
    }

    // Удаление транзакции по номеру
    void remove() {
        if (count == 0) {
            cout << "\nСписок пуст, удалять нечего.\n";
            return;
        }

        showAll();

        cout << "Номер транзакции для удаления: ";
        int num;
        cin >> num;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (num < 1 || num > count) {
            cout << "Ошибка: неверный номер.\n";
            return;
        }

        cout << "Вы уверены? (1 - Да, 0 - Нет): ";
        int confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (confirm != 1) {
            cout << "Удаление отменено.\n";
            return;
        }

        // Сдвиг элементов влево
        for (int i = num - 1; i < count - 1; i++) {
            data[i] = data[i + 1];
        }
        count--;

        cout << "Транзакция удалена.\n";
    }

    // Поиск по категории
    void searchByCategory() {
        cout << "\nВведите категорию: ";
        string cat;
        getline(cin, cat);

        bool found = false;
        cout << "\nРезультаты поиска:\n";

        for (int i = 0; i < count; i++) {
            if (data[i].category == cat) {
                string typeRu = (data[i].type == "income") ? "Доход" : "Расход";
                cout << (i + 1) << ". " << data[i].date << " | "
                     << typeRu << " | " << data[i].amount << " | "
                     << data[i].description << "\n";
                found = true;
            }
        }

        if (!found) {
            cout << "Транзакции с такой категорией не найдены.\n";
        }
    }

    // Поиск по дате
    void searchByDate() {
        cout << "\nВведите дату (ДД.ММ.ГГГГ): ";
        string d;
        getline(cin, d);

        bool found = false;
        cout << "\nРезультаты поиска:\n";

        for (int i = 0; i < count; i++) {
            if (data[i].date == d) {
                string typeRu = (data[i].type == "income") ? "Доход" : "Расход";
                cout << (i + 1) << ". " << typeRu << " | "
                     << data[i].category << " | " << data[i].amount << " | "
                     << data[i].description << "\n";
                found = true;
            }
        }

        if (!found) {
            cout << "Транзакции с такой датой не найдены.\n";
        }
    }

    // Расчёт и вывод баланса
    void showBalance() {
        double income = 0;
        double expense = 0;

        for (int i = 0; i < count; i++) {
            if (data[i].type == "income") {
                income = income + data[i].amount;
            } else {
                expense = expense + data[i].amount;
            }
        }

        cout << "\n===== Баланс =====\n";
        cout << "Доходы:   " << fixed << setprecision(2) << income << " руб.\n";
        cout << "Расходы:  " << expense << " руб.\n";
        cout << "Баланс:   " << (income - expense) << " руб.\n";
    }

    // Отчёт по категориям
    void report() {
        if (count == 0) {
            cout << "\nНет данных для отчёта.\n";
            return;
        }

        // Собираем уникальные категории
        string cats[100];
        int catCount = 0;

        for (int i = 0; i < count; i++) {
            bool exists = false;
            for (int j = 0; j < catCount; j++) {
                if (cats[j] == data[i].category) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                cats[catCount] = data[i].category;
                catCount++;
            }
        }

        cout << "\n===== Отчёт по категориям =====\n";
        cout << "Категория          Доходы      Расходы     Итого\n";
        cout << "------------------------------------------------\n";

        for (int c = 0; c < catCount; c++) {
            double inc = 0;
            double exp = 0;

            for (int i = 0; i < count; i++) {
                if (data[i].category == cats[c]) {
                    if (data[i].type == "income") {
                        inc = inc + data[i].amount;
                    } else {
                        exp = exp + data[i].amount;
                    }
                }
            }

            cout << left << setw(18) << cats[c]
                 << setw(12) << fixed << setprecision(2) << inc
                 << setw(12) << exp
                 << (inc - exp) << "\n";
        }
        cout << "------------------------------------------------\n";
    }

    // Сохранение данных в файл
    void save() {
        ofstream file(filename);

        if (!file.is_open()) {
            cout << "Ошибка: не удалось открыть файл для записи.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            file << data[i].date << ";"
                 << data[i].type << ";"
                 << data[i].category << ";"
                 << data[i].amount << ";"
                 << data[i].description << "\n";
        }

        file.close();
        cout << "Данные успешно сохранены в файл " << filename << "\n";
    }

    // Загрузка данных из файла
    void load() {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Файл данных не найден. Будет создан при сохранении.\n";
            return;
        }

        count = 0;
        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            // Разбор строки по разделителю ;
            string parts[5];
            int part = 0;
            string current = "";

            for (size_t i = 0; i < line.length(); i++) {
                if (line[i] == ';' && part < 4) {
                    parts[part] = current;
                    part++;
                    current = "";
                } else {
                    current = current + line[i];
                }
            }
            parts[part] = current;

            if (count >= capacity) {
                makeBigger();
            }

            data[count].date = parts[0];
            data[count].type = parts[1];
            data[count].category = parts[2];
            data[count].amount = atof(parts[3].c_str());
            data[count].description = parts[4];
            count++;
        }

        file.close();
        cout << "Загружено транзакций: " << count << "\n";
    }
};

// Вывод главного меню
void showMenu() {
    cout << "\n========== МЕНЮ ==========\n";
    cout << "1. Добавить транзакцию\n";
    cout << "2. Удалить транзакцию\n";
    cout << "3. Показать все транзакции\n";
    cout << "4. Поиск по категории\n";
    cout << "5. Поиск по дате\n";
    cout << "6. Показать баланс\n";
    cout << "7. Отчёт по категориям\n";
    cout << "8. Сохранить данные\n";
    cout << "9. Загрузить данные\n";
    cout << "0. Выход\n";
    cout << "==========================\n";
    cout << "Выберите пункт: ";
}

int main() {
    // Настройка кодировки консоли для Windows
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    cout << "========================================\n";
    cout << "     ПРОГРАММА «ЛИЧНЫЙ БЮДЖЕТ»\n";
    cout << "========================================\n";
    cout << "  Учёт доходов и расходов\n";
    cout << "  Курсовая работа по дисциплине\n";
    cout << "  «Основы программирования»\n";
    cout << "========================================\n";

    Budget budget;
    budget.load();

    bool work = true;

    while (work) {
        showMenu();

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            budget.add();
        }
        else if (choice == 2) {
            budget.remove();
        }
        else if (choice == 3) {
            budget.showAll();
        }
        else if (choice == 4) {
            budget.searchByCategory();
        }
        else if (choice == 5) {
            budget.searchByDate();
        }
        else if (choice == 6) {
            budget.showBalance();
        }
        else if (choice == 7) {
            budget.report();
        }
        else if (choice == 8) {
            budget.save();
        }
        else if (choice == 9) {
            budget.load();
        }
        else if (choice == 0) {
            cout << "Сохранить данные перед выходом? (1 - Да, 0 - Нет): ";
            int s;
            cin >> s;
            if (s == 1) {
                budget.save();
            }
            cout << "До свидания!\n";
            work = false;
        }
        else {
            cout << "Неверный пункт меню. Попробуйте снова.\n";
        }
    }

    return 0;
}

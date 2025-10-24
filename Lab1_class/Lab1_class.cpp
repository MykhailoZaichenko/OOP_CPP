#include <Windows.h>
#include "Rational.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(0, "");

    Rational r1, r2;
    bool haveR1 = false;
    int choice = -1;

    while (true) {
        showMenu();
        cout << "Виберіть опцію: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Невірний вибір. Спробуйте ще раз.\n";
            continue;
        }

        try {
            if (choice == 0) break;

            if (choice == 1) {
                r1 = inputRational("Введіть дріб у форматі a/b: ");
                haveR1 = true;
            }
            else if (choice == 2) {
                if (!checkHaveR1(haveR1)) continue;
                cout << "Дріб: " << r1 << endl;
            }
            else if (choice == 3) {
                if (!checkHaveR1(haveR1)) continue;
                r2 = inputRational("Введіть другий дріб у форматі a/b: ");
                r1 = r1 + r2;
                cout << "Результат (r1 = r1 + r2): " << r1 << endl;
            }
            else if (choice == 4) {
                if (!checkHaveR1(haveR1)) continue;
                r2 = inputRational("Введіть другий дріб у форматі a/b: ");
                r1 = r1 - r2;
                cout << "Результат (r1 = r1 - r2): " << r1 << endl;
            }
            else if (choice == 5) {
                if (!checkHaveR1(haveR1)) continue;
                r2 = inputRational("Введіть другий дріб у форматі a/b: ");
                r1 = r1 * r2;
                cout << "Результат (r1 = r1 * r2): " << r1 << endl;
            }
            else if (choice == 6) {
                if (!checkHaveR1(haveR1)) continue;
                r2 = inputRational("Введіть другий дріб у форматі a/b: ");
                r1 = r1 / r2;
                cout << "Результат (r1 = r1 / r2): " << r1 << endl;
            }
            else if (choice == 7) {
                if (!haveR1) { cout << "Спочатку введіть число (пункт 1).\n"; continue; }
                r1.saveToFile("rational.txt");
                cout << "Дріб: " << r1 << " збережено у файл rational.txt\n";
            }
            else if (choice == 8) {
                r1.loadFromFile("rational.txt");
                haveR1 = true;
                cout << "Завантажено з файлу: " << r1 << endl;
            }
            else if (choice == 9) {
                if (!haveR1) { cout << "Спочатку введіть число (пункт 1).\n"; continue; }
                cout << "Десяткове представлення дробу " << r1 << " : ";
                r1.printDecimal();
            }
            else if (choice == 10) {
                if (!checkHaveR1(haveR1)) continue;
                cout << "Демонстрація оператора [] для дробу " << r1 << ":\n";
                cout << "Чисельник (r1[0]): " << r1[0] << endl;
                cout << "Знаменник (r1[1]): " << r1[1] << endl;
                try {
                    cout << "r1[2] = " << r1[2] << endl;
                }
                catch (const exception& e) {
                    cout << "Очікувана помилка при r1[2]: " << e.what() << endl;
                }
            }
            else {
                cout << "Невідомий вибір. Спробуйте ще.\n";
            }
        }
        catch (const exception& e) {
            cerr << "Помилка: " << e.what() << endl;
        }
    }

    cout << "Вихід.\n";
    return 0;
}

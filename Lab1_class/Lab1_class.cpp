#include <iostream>
#include <fstream>
#include <stdexcept>
#include <Windows.h>

using namespace std;


// Індивідуальне завдання №9:
// Клас для збереження та опрацювання раціональних чисел (чисельник / знаменник).
// Передбачено скорочення дробів, точні обчислення та приведення типів.
class Rational {
private:
    int numerator;   // чисельник
    int denominator; // знаменник

    // Допоміжна функція для знаходження НСД (використовується для скорочення дробів)
    int gcd(int a, int b) const {
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while (b != 0) {
            int temp = a % b;
            a = b;
            b = temp;
        }
        return a == 0 ? 1 : a;
    }

    // Скорочення дробу до нескорочуваного вигляду
    void reduce() {
        int d = gcd(numerator, denominator);
        numerator /= d;
        denominator /= d;
        if (denominator < 0) { // знаменник завжди позитивний
            denominator = -denominator;
            numerator = -numerator;
        }
    }

public:
    // (1) Реалізація методів ініціалізації (конструктори)

    // Конструктор за замовчуванням
    Rational() : numerator(0), denominator(1) {}

    // Конструктор із параметрами
    Rational(int num, int den) {
        if (den == 0)
            throw invalid_argument("Знаменник не може бути нулем!");
        numerator = num;
        denominator = den;
        reduce(); // автоматичне скорочення дробу
    }

    // Конструктор копіювання
    Rational(const Rational& other)
        : numerator(other.numerator), denominator(other.denominator) {}

    // (3) Перевантаження оператора присвоєння (=)
    Rational& operator=(const Rational& other) {
        if (this != &other) {
            numerator = other.numerator;
            denominator = other.denominator;
        }
        return *this;
    }

    // (2) Перевантаження індексації ([])
    int operator[](int index) const {
        if (index == 0) return numerator;
        if (index == 1) return denominator;
        throw out_of_range("Індекс може бути тільки 0 (чисельник) або 1 (знаменник)");
    }

    // Індивідуальне завдання №9 — перевантаження арифметичних операторів
    Rational operator+(const Rational& other) const {
        int num = numerator * other.denominator + other.numerator * denominator;
        int den = denominator * other.denominator;
        return Rational(num, den);
    }

    Rational operator-(const Rational& other) const {
        int num = numerator * other.denominator - other.numerator * denominator;
        int den = denominator * other.denominator;
        return Rational(num, den);
    }

    Rational operator*(const Rational& other) const {
        int num = numerator * other.numerator;
        int den = denominator * other.denominator;
        return Rational(num, den);
    }

    Rational operator/(const Rational& other) const {
        if (other.numerator == 0)
            throw domain_error("Ділення на нульовий дріб!");
        int num = numerator * other.denominator;
        int den = denominator * other.numerator;
        return Rational(num, den);
    }

    // Індивідуальне завдання №9 — приведення типів

    explicit operator double() const {
        return static_cast<double>(numerator) / denominator;
    }

    explicit operator int() const {
        return numerator / denominator;
    }

    // (4) Перевантаження потокового введення/виведення

    // Введення з консолі або файлу
    friend istream& operator>>(istream& in, Rational& r) {
        char slash;
        in >> r.numerator >> slash >> r.denominator;
        if (!in || slash != '/' || r.denominator == 0)
            throw invalid_argument("Некоректне введення дробу!");
        r.reduce();
        return in;
    }

    // Виведення в консоль або файл
    friend ostream& operator<<(ostream& out, const Rational& r) {
        out << r.numerator << '/' << r.denominator;
        return out;
    }

    // Збереження об'єкта у файл
    void saveToFile(const char* filename) const {
        ofstream fout(filename);
        if (!fout)
            throw runtime_error("Не вдалося відкрити файл для запису!");
        fout << numerator << '/' << denominator;
        fout.close();
    }

    // Відновлення об'єкта з файлу
    void loadFromFile(const char* filename) {
        char slash;
        ifstream fin(filename);
        if (!fin)
            throw runtime_error("Не вдалося відкрити файл для читання!");
        fin >> numerator >> slash >> denominator;
        if (slash != '/')
            throw std::invalid_argument("Неправильний формат файлу (очікується '/').");
        if (denominator == 0)
            throw invalid_argument("Знаменник не може бути нулем!");
        reduce();
        fin.close();
    }

    // Індивідуальне завдання №9 — додатковий метод для виведення десяткового виду

    void printDecimal() const {
        cout << "" << static_cast<double>(*this) << endl;
    }
};

Rational inputRational(const string& prompt) {
    Rational r;
    while (true) {
        try {
            cout << prompt;
            cin >> r;
            cin.ignore(10000, '\n');
            return r;
        }
        catch (const exception& e) {
            cerr << "Помилка: " << e.what() << endl;
            cout << "Спробуйте ще раз.\n";
        }
    }
}

bool checkHaveR1(bool haveR1) {
    if (!haveR1) {
        cout << "Спочатку введіть перше число (пункт 1).\n";
        return false;
    }
    return true;
}

// (5) Застосування структури даних для розв’язання типової задачі.
// Демонстраційне меню: операції над раціональними числами.
void showMenu() {
    cout << "\n1. Ввести дріб з клавіатури\n";
    cout << "2. Вивести дріб\n";
    cout << "3. Додати два дроби\n";
	cout << "4. Відняти два дроби\n";\
	cout << "5. Помножити два дроби\n";
	cout << "6. Поділити два дроби\n";
    cout << "7. Зберегти дріб у файл\n";
    cout << "8. Завантажити дріб з файлу\n";
    cout << "9. Вивести десяткове представлення\n";
    cout << "0. Вихід\n";
}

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
            // некоректний ввід вибору -> очищуємо і продовжуємо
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
                r2 = inputRational("Введіть другий дріб у форматі a/b: ");;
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
                cout << "Збережено у файл rational.txt\n";
            }
            else if (choice == 8) {
                // При завантаженні використовуємо loadFromFile, яка валідовує формат і не залишає напівзаписаних полів
                r1.loadFromFile("rational.txt");
                haveR1 = true;
                cout << "Завантажено з файлу: " << r1 << endl;
            }
            else if (choice == 9) {
                if (!haveR1) { cout << "Спочатку введіть число (пункт 1).\n"; continue; }
                r1.printDecimal();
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
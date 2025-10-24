#include "Rational.h"

int Rational::gcd(int a, int b) const {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a == 0 ? 1 : a;
}

void Rational::reduce() {
    int d = gcd(numerator, denominator);
    numerator /= d;
    denominator /= d;
    if (denominator < 0) {
        denominator = -denominator;
        numerator = -numerator;
    }
}

Rational::Rational() : numerator(0), denominator(1) {}

Rational::Rational(int num, int den) {
    if (den == 0)
        throw invalid_argument("Знаменник не може бути нулем!");
    numerator = num;
    denominator = den;
    reduce();
}

Rational::Rational(const Rational& other)
    : numerator(other.numerator), denominator(other.denominator) {}

Rational& Rational::operator=(const Rational& other) {
    if (this != &other) {
        numerator = other.numerator;
        denominator = other.denominator;
    }
    return *this;
}

int Rational::operator[](int index) const {
    if (index == 0) return numerator;
    if (index == 1) return denominator;
    throw out_of_range("Індекс може бути тільки 0 (чисельник) або 1 (знаменник)");
}

Rational Rational::operator+(const Rational& other) const {
    int num = numerator * other.denominator + other.numerator * denominator;
    int den = denominator * other.denominator;
    return Rational(num, den);
}

Rational Rational::operator-(const Rational& other) const {
    int num = numerator * other.denominator - other.numerator * denominator;
    int den = denominator * other.denominator;
    return Rational(num, den);
}

Rational Rational::operator*(const Rational& other) const {
    int num = numerator * other.numerator;
    int den = denominator * other.denominator;
    return Rational(num, den);
}

Rational Rational::operator/(const Rational& other) const {
    if (other.numerator == 0)
        throw domain_error("Ділення на нульовий дріб!");
    int num = numerator * other.denominator;
    int den = denominator * other.numerator;
    return Rational(num, den);
}

Rational::operator double() const {
    return static_cast<double>(numerator) / denominator;
}

Rational::operator int() const {
    return numerator / denominator;
}

istream& operator>>(istream& in, Rational& r) {
    char slash;
    in >> r.numerator >> slash >> r.denominator;
    if (!in || slash != '/' || r.denominator == 0)
        throw invalid_argument("Некоректне введення дробу!");
    r.reduce();
    return in;
}

ostream& operator<<(ostream& out, const Rational& r) {
    out << r.numerator << '/' << r.denominator;
    return out;
}

void Rational::saveToFile(const char* filename) const {
    ofstream fout(filename);
    if (!fout)
        throw runtime_error("Не вдалося відкрити файл для запису!");
    fout << numerator << '/' << denominator;
    fout.close();
}

void Rational::loadFromFile(const char* filename) {
    char slash;
    ifstream fin(filename);
    if (!fin)
        throw runtime_error("Не вдалося відкрити файл для читання!");
    fin >> numerator >> slash >> denominator;
    if (slash != '/')
        throw invalid_argument("Неправильний формат файлу (очікується '/').");
    if (denominator == 0)
        throw invalid_argument("Знаменник не може бути нулем!");
    reduce();
    fin.close();
}

void Rational::printDecimal() const {
    cout << static_cast<double>(*this) << endl;
}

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

void showMenu() {
    cout << "\n1. Ввести дріб з клавіатури\n";
    cout << "2. Вивести дріб\n";
    cout << "3. Додати два дроби\n";
    cout << "4. Відняти два дроби\n";
    cout << "5. Помножити два дроби\n";
    cout << "6. Поділити два дроби\n";
    cout << "7. Зберегти дріб у файл\n";
    cout << "8. Завантажити дріб з файлу\n";
    cout << "9. Вивести десяткове представлення\n";
    cout << "10. Демонстрація оператора []\n";
    cout << "0. Вихід\n";
}

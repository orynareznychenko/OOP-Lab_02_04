#include "Matrix.h"
#include <sstream>
#include <cmath>
#include <algorithm>

// Ініціалізація матриці 3х3 за замовчуванням
Matrix::Matrix() : size(3) {
    data = new int* [size];
    for (int i = 0; i < size; i++) data[i] = new int[size] { 0 };
}

// Створення матриці розміром NxN з перевіркою
Matrix::Matrix(int n) {
    size = (n > 0 && n <= MAX_SIZE) ? n : 3;
    data = new int* [size];
    for (int i = 0; i < size; i++) data[i] = new int[size] { 0 };
}

// Копіювання об'єкта (створення нової ділянки пам'яті)
Matrix::Matrix(const Matrix& other) : size(other.size) {
    data = new int* [size];
    for (int i = 0; i < size; i++) {
        data[i] = new int[size];
        for (int j = 0; j < size; j++) data[i][j] = other.data[i][j];
    }
}

// Звільнення динамічної пам'яті
Matrix::~Matrix() {
    for (int i = 0; i < size; i++) delete[] data[i];
    delete[] data;
}

// Запис елемента з перевіркою індексів (необхідно за умовою)
void Matrix::setElement(int i, int j, int value) {
    if (i >= 0 && i < size && j >= 0 && j < size)
        data[i][j] = value;
    else
        std::cerr << "Error: Index out of bounds!" << std::endl;
}

// Читання елемента з перевіркою
int Matrix::getElement(int i, int j) const {
    if (i >= 0 && i < size && j >= 0 && j < size) return data[i][j];
    return 0;
}

// Обчислення норми матриці (Варіант 18)
int Matrix::calculateNorm() const {
    if (size == 0) return 0;
    int minVal = data[0][0], maxVal = data[0][0];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (data[i][j] < minVal) minVal = data[i][j];
            if (data[i][j] > maxVal) maxVal = data[i][j];
        }
    }
    return std::abs(maxVal - minVal);
}

// Оператор присвоєння (Deep Copy)
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) return *this;
    for (int i = 0; i < size; i++) delete[] data[i];
    delete[] data;
    size = other.size;
    data = new int* [size];
    for (int i = 0; i < size; i++) {
        data[i] = new int[size];
        for (int j = 0; j < size; j++) data[i][j] = other.data[i][j];
    }
    return *this;
}

// Доступ через квадратні дужки [row][col]
int* Matrix::operator[](int index) { return data[index]; }

// Перетворення інформації про об'єкт у рядок
Matrix::operator std::string() const {
    return "Matrix Object [" + std::to_string(size) + "x" + std::to_string(size) + "]";
}

// Збільшення всіх елементів на 1 (префіксний)
Matrix& Matrix::operator++() {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) data[i][j]++;
    return *this;
}

// Постфіксний інкремент
Matrix Matrix::operator++(int) {
    Matrix temp(*this);
    ++(*this);
    return temp;
}

// Множення на скаляр (дружня функція)
Matrix operator*(const Matrix& m, int scalar) {
    Matrix res(m.size);
    for (int i = 0; i < m.size; i++)
        for (int j = 0; j < m.size; j++)
            res.data[i][j] = m.data[i][j] * scalar;
    return res;
}

// Перевірка матриць на рівність
bool operator==(const Matrix& m1, const Matrix& m2) {
    if (m1.size != m2.size) return false;
    for (int i = 0; i < m1.size; i++)
        for (int j = 0; j < m1.size; j++)
            if (m1.data[i][j] != m2.data[i][j]) return false;
    return true;
}

// Вивід матриці у консоль
std::ostream& operator<<(std::ostream& out, const Matrix& m) {
    for (int i = 0; i < m.size; i++) {
        for (int j = 0; j < m.size; j++) out << m.data[i][j] << "\t";
        out << std::endl;
    }
    return out;
}

// Введення елементів з клавіатури
std::istream& operator>>(std::istream& in, Matrix& m) {
    for (int i = 0; i < m.size; i++)
        for (int j = 0; j < m.size; j++) in >> m.data[i][j];
    return in;
}
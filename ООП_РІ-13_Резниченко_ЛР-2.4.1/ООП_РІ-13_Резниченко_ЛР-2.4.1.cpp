#include <iostream>
#include <Windows.h>
#include "Matrix.h"

using namespace std;

// Структура для демонстрації впливу #pragma pack(1)
#pragma pack(push, 1)
struct PackedMatrix {
    int** data;
    int size;
};
#pragma pack(pop)

int main() {
    // Встановлення кодування для коректного відображення (якщо потрібно)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Enter the size of the square matrix N: ";
    cin >> n;

    // Створення об'єктів різними способами
    Matrix m1(n);
    cout << "Enter the matrix elements (" << n * n << " total):" << endl;
    cin >> m1;

    Matrix m2 = m1; // Виклик конструктора копіювання
    Matrix mDefault; // Виклик конструктора без аргументів

    // Демонстрація масиву об'єктів (вимога завдання)
    cout << "\n--- Creating an array of objects ---" << endl;
    Matrix objectArray[2] = { Matrix(2), Matrix(3) };
    cout << "Array created. First element size: " << objectArray[0].getSize() << "x" << objectArray[0].getSize() << endl;

    // Вивід результатів
    cout << "\nYour matrix m1:\n" << m1;
    cout << "Matrix norm (|max - min|): " << m1.calculateNorm() << endl;

    // Операції
    Matrix mScalar = m1 * 5;
    cout << "\nMatrix m1 * 5:\n" << mScalar;

    if (m1 == m2) cout << "Comparison result: m1 and m2 are equal." << endl;

    m1++; // Постфіксний інкремент
    cout << "\nMatrix m1 after m1++:\n" << m1;

    // Аналіз пам'яті (вимога завдання)
    cout << "\n--- Memory size analysis ---" << endl;
    cout << "Matrix class size: " << sizeof(Matrix) << " byte" << endl;
    cout << "Size of PackedMatrix (#pragma pack(1)): " << sizeof(PackedMatrix) << " byte" << endl;

    cout << "\nType conversion to string: " << string(m1) << endl;

    return 0;
}
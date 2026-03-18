#pragma once
#include <iostream>
#include <string>

class Matrix {
    int** data;
    int size; // Це наше N (розмірність NxN)
    static const int MAX_SIZE = 100;

public:
    // Конструктори та деструктор
    Matrix();                          // Без аргументів (3х3 за замовчуванням)
    Matrix(int n);                     // Ініціалізації (NxN)
    Matrix(const Matrix& other);       // Копіювання (Глибоке)
    ~Matrix();                         // Деструктор

    // Методи доступу з контролем (Вимога Частини 1)
    int getSize() const { return size; }
    void setElement(int i, int j, int value);
    int getElement(int i, int j) const;

    // Оператори - Методи класу
    Matrix& operator = (const Matrix& other);
    int* operator [] (int index);
    operator std::string() const;
    Matrix& operator ++ ();                   // Префіксний ++
    Matrix operator ++ (int);                 // Постфіксний ++

    // Бінарні оператори - Дружні функції
    friend Matrix operator * (const Matrix& m, int scalar);
    friend bool operator == (const Matrix& m1, const Matrix& m2);
    friend std::ostream& operator << (std::ostream& out, const Matrix& m);
    friend std::istream& operator >> (std::istream& in, Matrix& m);

    // Специфічний метод варіанту 18
    int calculateNorm() const; // |max - min|
};
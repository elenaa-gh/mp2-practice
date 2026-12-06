// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << " ВЕКТОРЫ \n\n";

    TDynamicVector<int> v1(3);
    TDynamicVector<int> v2(3);

    v1[0] = 1;
    v1[1] = 2;
    v1[2] = 3;

    v2[0] = 4;
    v2[1] = 5;
    v2[2] = 6;

    std::cout << "Вектор v1: " << v1 << '\n';
    std::cout << "Вектор v2: " << v2 << '\n';

    std::cout << "\n Арифметические операции \n";

    std::cout << "v1 + v2 = " << v1 + v2 << '\n';
    std::cout << "v1 - v2 = " << v1 - v2 << '\n';
    std::cout << "v1 * 2 = " << v1 * 2 << '\n';
    std::cout << "Скалярное произведение v1 * v2 = "
        << v1 * v2 << '\n';

    std::cout << "\n Сравнение векторов \n";

    std::cout << "v1 == v2: " << (v1 == v2) << '\n';
    std::cout << "v1 != v2: " << (v1 != v2) << '\n';

    std::cout << "\n Доступ к элементам \n";

    for (int i = 0; i < 3; i++)
        std::cout << "v1[" << i << "] = " << v1[i] << '\n';


    std::cout << "\n\n ТРЕУГОЛЬНЫЕ МАТРИЦЫ \n\n";

    TDynamicMatrix<int> m1(3);
    TDynamicMatrix<int> m2(3);

    m1[0][0] = 1;
    m1[0][1] = 2;
    m1[0][2] = 3;

    m1[1][0] = 4;
    m1[1][1] = 5;

    m1[2][0] = 6;

    m2[0][0] = 2;
    m2[0][1] = 1;
    m2[0][2] = 0;

    m2[1][0] = 3;
    m2[1][1] = 2;

    m2[2][0] = 4;

    std::cout << "Матрица m1:\n" << m1 << '\n';
    std::cout << "Матрица m2:\n" << m2 << '\n';

    std::cout << "\n Арифметические операции \n";

    std::cout << "m1 + m2:\n" << m1 + m2 << '\n';
    std::cout << "m1 - m2:\n" << m1 - m2 << '\n';
    std::cout << "m1 * 2:\n" << m1 * 2 << '\n';

    std::cout << "m1 * m2:\n" << m1 * m2 << '\n';

    std::cout << "\n Умножение матрицы на вектор \n";

    TDynamicVector<int> v3(3);

    v3[0] = 1;
    v3[1] = 2;
    v3[2] = 3;

    std::cout << "Вектор v3: " << v3 << '\n';
    std::cout << "m1 * v3 = " << m1 * v3 << '\n';

    std::cout << "\n Сравнение матриц \n";

    std::cout << "m1 == m2: " << (m1 == m2) << '\n';
    std::cout << "m1 != m2: " << !(m1 == m2) << '\n';

    return 0;
}



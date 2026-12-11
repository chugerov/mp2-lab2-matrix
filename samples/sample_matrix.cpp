#include <iostream>
#include "tmatrix.h"

using namespace std;

int main()
{
  setlocale(LC_ALL, "Russian");
  cout << "Тестирование класса работы с матрицами и векторами" << endl;

  try {
    cout << "\n1. Создание и инициализация матриц:" << endl;
    TDynamicMatrix<int> a(3), b(3), c(3);
    
    cout << "Введите элементы матрицы A (3x3, построчно):" << endl;
    cin >> a;
    
    cout << "Введите элементы матрицы B (3x3, построчно):" << endl;
    cin >> b;

    cout << "\nМатрица A:" << endl << a;
    cout << "Матрица B:" << endl << b;

    cout << "\n2. Операция сложения матриц (C = A + B):" << endl;
    c = a + b;
    cout << "Матрица C:" << endl << c;

    cout << "\n3. Операция вычитания матриц (A - B):" << endl;
    TDynamicMatrix<int> d = a - b;
    cout << "Результат:" << endl << d;

    cout << "\n4. Умножение матрицы на скаляр (A * 2):" << endl;
    TDynamicMatrix<int> e = a * 2;
    cout << "Результат:" << endl << e;

    cout << "\n5. Умножение матриц (A * B):" << endl;
    TDynamicMatrix<int> f = a * b;
    cout << "Результат:" << endl << f;

    cout << "\n6. Работа с векторами:" << endl;
    TDynamicVector<int> v1(3), v2(3);
    cout << "Введите элементы вектора V1 (3 элемента):" << endl;
    cin >> v1;
    cout << "Введите элементы вектора V2 (3 элемента):" << endl;
    cin >> v2;

    cout << "\nВектор V1: " << v1 << endl;
    cout << "Вектор V2: " << v2 << endl;

    cout << "\nСложение векторов (V1 + V2): " << (v1 + v2) << endl;
    cout << "Скалярное произведение (V1 * V2): " << (v1 * v2) << endl;

    cout << "\n7. Умножение матрицы на вектор (A * V1):" << endl;
    TDynamicVector<int> v3 = a * v1;
    cout << "Результат: " << v3 << endl;

    cout << "\n8. Проверка сравнения матриц:" << endl;
    if (a == c) {
      cout << "Матрицы A и C равны." << endl;
    } else {
      cout << "Матрицы A и C не равны." << endl;
    }

  } catch (const exception& e) {
    cerr << "Ошибка: " << e.what() << endl;
  }

  return 0;
}

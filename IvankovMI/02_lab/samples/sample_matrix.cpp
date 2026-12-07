// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
//---------------------------------------------------------------------------

void main()
{
  TDynamicMatrix<int> a(5), b(5), c(5);
  TDynamicVector<int> v(5), r(5);
  int i, j, val;

  setlocale(LC_ALL, "Russian");
  cout << "Тестирование класса работы с матрицами"
    << endl;

  cout << "\nматрица * число:"
      << endl;

  for (i = 0; i < 5; i++)
      for (j = i; j < 5; j++)
          a.at(i, j) = i * 10 + j;
  val = -10;
  c = a * val;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Number val = " << val << endl << endl;
  cout << "Matrix c = a * val" << endl << c << endl;
  
  
  cout << "\nматрица + матрица:"
      << endl;

  for (i = 0; i < 5; i++)
    for (j = i; j < 5; j++ )
    {
      a.at(i, j) =  i * 10 + j;
      b.at(i, j) = (i * 10 + j) * 100;
    }
  c = a + b;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Matrix b = " << endl << b << endl;
  cout << "Matrix c = a + b" << endl << c << endl;


  cout << "\nматрица * матрица:"
      << endl;

  for (i = 0; i < 5; i++)
      for (j = i; j < 5; j++)
      {
          a.at(i, j) = i * 10 + j;
          b.at(i, j) = (i * 10 + j) * 100;
      }
  c = a * b;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Matrix b = " << endl << b << endl;
  cout << "Matrix c = a * b" << endl << c << endl;


  cout << "\nматрица * вектор:"
      << endl;

  for (i = 0; i < 5; i++) {
      for (j = i; j < 5; j++)
          a.at(i, j) = i * 10 + j;
      v.at(i) = i * 10;
  }
  r = a * v;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Vector v = " << endl << v << endl << endl;
  cout << "Vector r = a * v" << endl << r << endl;
}
//---------------------------------------------------------------------------

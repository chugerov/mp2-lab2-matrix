#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <stdexcept>
#include <cassert>
#include <algorithm>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0 || sz > static_cast<size_t>(MAX_VECTOR_SIZE))
      throw out_of_range("Vector size should be greater than zero and less than MAX_VECTOR_SIZE");
    pMem = new T[sz]{}; 
  }
  
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    if (sz == 0 || sz > static_cast<size_t>(MAX_VECTOR_SIZE))
      throw out_of_range("Vector size should be greater than zero and less than MAX_VECTOR_SIZE");
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  
  TDynamicVector(const TDynamicVector& v) : sz(v.sz)
  {
    pMem = new T[sz];
    std::copy(v.pMem, v.pMem + sz, pMem);
  }
  
  TDynamicVector(TDynamicVector&& v) noexcept : sz(v.sz), pMem(v.pMem)
  {
    v.sz = 0;
    v.pMem = nullptr;
  }
  
  ~TDynamicVector()
  {
    delete[] pMem;
  }
  
  TDynamicVector& operator=(const TDynamicVector& v)
  {
    if (this != &v)
    {
      if (sz != v.sz)
      {
        delete[] pMem;
        sz = v.sz;
        pMem = new T[sz]{};
      }
      std::copy(v.pMem, v.pMem + sz, pMem);
    }
    return *this;
  }
  
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
    if (this != &v)
    {
      delete[] pMem;
      sz = v.sz;
      pMem = v.pMem;
      v.sz = 0;
      v.pMem = nullptr;
    }
    return *this;
  }

  size_t size() const noexcept { return sz; }

  T& operator[](size_t ind)
  {
    if (ind >= sz) throw out_of_range("Index out of range");
    return pMem[ind];
  }
  
  const T& operator[](size_t ind) const
  {
    if (ind >= sz) throw out_of_range("Index out of range");
    return pMem[ind];
  }
  
  T& at(size_t ind)
  {
    if (ind >= sz) throw out_of_range("Index out of range");
    return pMem[ind];
  }
  
  const T& at(size_t ind) const
  {
    if (ind >= sz) throw out_of_range("Index out of range");
    return pMem[ind];
  }

  bool operator==(const TDynamicVector& v) const noexcept
  {
    if (sz != v.sz) return false;
    for (size_t i = 0; i < sz; ++i)
      if (pMem[i] != v.pMem[i]) return false;
    return true;
  }
  
  bool operator!=(const TDynamicVector& v) const noexcept
  {
    return !(*this == v);
  }

  TDynamicVector operator+(T val) const
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] + val;
    return res;
  }
  
  TDynamicVector operator-(T val) const
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] - val;
    return res;
  }
  
  TDynamicVector operator*(T val) const
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] * val;
    return res;
  }

  TDynamicVector operator+(const TDynamicVector& v) const
  {
    if (sz != v.sz) throw invalid_argument("Vectors must have the same size");
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] + v.pMem[i];
    return res;
  }
  
  TDynamicVector operator-(const TDynamicVector& v) const
  {
    if (sz != v.sz) throw invalid_argument("Vectors must have the same size");
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] - v.pMem[i];
    return res;
  }
  
  T operator*(const TDynamicVector& v) const
  {
    if (sz != v.sz) throw invalid_argument("Vectors must have the same size");
    T res = T();
    for (size_t i = 0; i < sz; ++i) res = res + pMem[i] * v.pMem[i];
    return res;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  friend istream& operator>>(istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++) istr >> v.pMem[i];
    return istr;
  }
  
  friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++) ostr << v.pMem[i] << ' ';
    return ostr;
  }
};

template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s)
  {
    if (s > static_cast<size_t>(MAX_MATRIX_SIZE))
      throw out_of_range("Matrix size exceeds MAX_MATRIX_SIZE");
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];
  using TDynamicVector<TDynamicVector<T>>::size;

  bool operator==(const TDynamicMatrix& m) const noexcept
  {
    return TDynamicVector<TDynamicVector<T>>::operator==(m);
  }

  TDynamicMatrix operator*(const T& val) const
  {
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] * val;
    return res;
  }

  TDynamicVector<T> operator*(const TDynamicVector<T>& v) const
  {
    if (sz != v.size()) throw invalid_argument("Matrix columns must match vector size");
    TDynamicVector<T> res(sz);
    for (size_t i = 0; i < sz; ++i)
    {
      T sum = T();
      for (size_t j = 0; j < sz; ++j) sum = sum + pMem[i][j] * v[j];
      res[i] = sum;
    }
    return res;
  }

  TDynamicMatrix operator+(const TDynamicMatrix& m) const
  {
    if (sz != m.sz) throw invalid_argument("Matrices must have the same size");
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] + m.pMem[i];
    return res;
  }
  
  TDynamicMatrix operator-(const TDynamicMatrix& m) const
  {
    if (sz != m.sz) throw invalid_argument("Matrices must have the same size");
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; ++i) res.pMem[i] = res.pMem[i] - m.pMem[i];
    return res;
  }
  
  TDynamicMatrix operator*(const TDynamicMatrix& m) const
  {
    if (sz != m.sz) throw invalid_argument("Matrices must have the same size for multiplication");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; ++i)
    {
      for (size_t j = 0; j < sz; ++j)
      {
        T sum = T();
        for (size_t k = 0; k < sz; ++k) sum = sum + pMem[i][k] * m.pMem[k][j];
        res.pMem[i][j] = sum;
      }
    }
    return res;
  }

  friend istream& operator>>(istream& istr, TDynamicMatrix& m)
  {
    for (size_t i = 0; i < m.sz; i++) istr >> m.pMem[i];
    return istr;
  }
  
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& m)
  {
    for (size_t i = 0; i < m.sz; i++) ostr << m.pMem[i] << endl;
    return ostr;
  }
};

#endif

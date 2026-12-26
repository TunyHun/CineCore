#pragma once
#include <stdexcept>
#include <utility>

template <typename T>
class CMyMatrix {
private:
	T** m_pGrid;
	int m_nRows;
	int m_nCols;

public:
	CMyMatrix(int rows, int cols);
	CMyMatrix(const CMyMatrix& other);

	~CMyMatrix();

	CMyMatrix<T>& operator=(const CMyMatrix<T>& other);

	int GetRows() const;
	int GetCols() const;

	T GetAt(int r, int c) const;
	void SetAt(int r, int c, const T& val);

	void Resize(int newRows, int newCols);
};



template<typename T>
CMyMatrix<T>::CMyMatrix(int rows, int cols)
{
	if (rows <= 0 || cols <= 0) {
		throw std::invalid_argument("Invalid size");
	}

	m_nRows = rows;
	m_nCols = cols;

	m_pGrid = new T * [rows]();

	try {
		for (int i = 0; i < rows; i++) {
			m_pGrid[i] = new T[cols]();
		}
	}
	catch (...) {
		for (int i = 0; i < rows; i++) {
			delete[] m_pGrid[i];
		}

		delete[] m_pGrid;
		throw;
	}
}

template<typename T>
CMyMatrix<T>::CMyMatrix(const CMyMatrix<T>& other)
	: CMyMatrix(other.m_nRows, other.m_nCols)
{
	for (int i = 0; i < m_nRows; i++) {
		for (int j = 0; j < m_nCols; j++) {
			m_pGrid[i][j] = other.m_pGrid[i][j];
		}
	}
}

template<typename T>
CMyMatrix<T>::~CMyMatrix()
{
	for (int i = 0; i < m_nRows; i++) delete[] m_pGrid[i];
	delete[] m_pGrid;
	m_nCols = m_nRows = 0;
}

template<typename T>
inline CMyMatrix<T>& CMyMatrix<T>::operator=(const CMyMatrix<T>& other)
{
	if (this == &other) return *this;

	CMyMatrix<T> tmp(other);

	std::swap(m_pGrid, tmp.m_pGrid);
	std::swap(m_nCols, tmp.m_nCols);
	std::swap(m_nRows, tmp.m_nRows);

	return *this;
}

template<typename T>
int CMyMatrix<T>::GetRows() const
{
	return m_nRows;
}

template<typename T>
int CMyMatrix<T>::GetCols() const
{
	return m_nCols;
}

template<typename T>
T CMyMatrix<T>::GetAt(int r, int c) const
{
	if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols) {
		throw std::out_of_range("Idx out of range");
	}

	return m_pGrid[r][c];
}

template<typename T>
void CMyMatrix<T>::SetAt(int r, int c, const T& val)
{
	if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols) {
		throw std::out_of_range("Idx out of range");
	}

	m_pGrid[r][c] = val;
}

template<typename T>
void CMyMatrix<T>::Resize(int newRows, int newCols)
{
	if (newRows <= 0 || newCols <= 0) {
		throw std::invalid_argument("Invalid size");
	}

	if (newRows == m_nRows && newCols == m_nCols) return;

	CMyMatrix<T> tmp(newRows, newCols);

	int r = (m_nRows < newRows) ? m_nRows : newRows;
	int c = (m_nCols < newCols) ? m_nCols : newCols;

	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			tmp.m_pGrid[i][j] = m_pGrid[i][j];
		}
	}

	std::swap(m_pGrid, tmp.m_pGrid);
	std::swap(m_nRows, tmp.m_nRows);
	std::swap(m_nCols, tmp.m_nCols);
}











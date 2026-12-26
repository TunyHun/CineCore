#pragma once
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <climits>

template<typename T>
class CMyArray {
private:
	T* m_pItems;
	int m_nSize;
	int m_nCapacity;

	void ExpandCapacity();

public:
	CMyArray();

	// tranh TH C++ chuyen doi ngam thanh CMyArray<int> a = 5;
	explicit CMyArray(int capacity);

	CMyArray(const CMyArray<T>& other);

	CMyArray<T>& operator=(const CMyArray<T>& other);

	~CMyArray();

	T& operator[](int index);
	const T& operator[](int index) const;

	int GetSize() const;
	bool IsEmpty() const;

	void Swap(CMyArray<T>& other) noexcept;

	void PushBack(const T& item);
	void PopBack();

	void InsertAt(int index, const T& item);
	void RemoveAt(int index);

	void Clear();

	void Sort(bool (*cmp)(const T&, const T&));

};



template<typename T>
void CMyArray<T>::ExpandCapacity()
{
	if (m_nCapacity > INT_MAX / 2) {
		throw std::length_error("Capacity overflow");
	}

	int newCapacity;
	if (m_nCapacity == 0) newCapacity = 1;
	else newCapacity = m_nCapacity * 2;

	T* newData = new T[newCapacity];

	try {
		for (int i = 0; i < m_nSize; i++) {
			newData[i] = m_pItems[i];
		}
	}
	catch (...) {
		delete[] newData;
		throw;
	}

	delete[] m_pItems;
	m_pItems = newData;
	m_nCapacity = newCapacity;
}

template <typename T>
CMyArray<T>::CMyArray()
{
	m_pItems = nullptr;
	m_nSize = 0;
	m_nCapacity = 0;
}

template<typename T>
CMyArray<T>::CMyArray(int capacity)
{
	if (capacity < 0) {
		throw std::invalid_argument("Invalid capacity");
	}

	m_nSize = 0;
	m_nCapacity = capacity;

	if (capacity == 0) m_pItems = nullptr;
	else m_pItems = new T[capacity];
}

template<typename T>
CMyArray<T>::CMyArray(const CMyArray<T>& other)
{
	m_nSize = other.m_nSize;
	m_nCapacity = other.m_nCapacity;

	if (m_nCapacity == 0) m_pItems = nullptr;
	else m_pItems = new T[m_nCapacity];

	try {
		for (int i = 0; i < m_nSize; i++) {
			m_pItems[i] = other.m_pItems[i];
		}
	}
	catch (...) {
		delete[] m_pItems;
		throw;
	}
}

template<typename T>
CMyArray<T>& CMyArray<T>::operator=(const CMyArray<T>& other)
{
	if (this == &other) return *this;

	CMyArray<T> tmp(other);

	Swap(tmp);

	return *this;
}

template<typename T>
CMyArray<T>::~CMyArray()
{
	delete[] m_pItems;
}

template<typename T>
T& CMyArray<T>::operator[](int index) {
	if (index < 0 || index >= m_nSize) {
		throw std::out_of_range("Idx out of range");
	}

	return m_pItems[index];
}

template<typename T>
const T& CMyArray<T>::operator[](int index) const {
	if (index < 0 || index >= m_nSize) {
		throw std::out_of_range("Idx out of range");
	}

	return m_pItems[index];
}

template<typename T>
int CMyArray<T>::GetSize() const
{
	return m_nSize;
}

template<typename T>
bool CMyArray<T>::IsEmpty() const
{
	return m_nSize == 0;
}

template<typename T>
void CMyArray<T>::Swap(CMyArray<T>& other) noexcept
{
	std::swap(m_pItems, other.m_pItems);
	std::swap(m_nSize, other.m_nSize);
	std::swap(m_nCapacity, other.m_nCapacity);
}

template<typename T>
void CMyArray<T>::PushBack(const T& item)
{
	if (m_nSize == m_nCapacity) {
		T tmp = item;
		ExpandCapacity();
		m_pItems[m_nSize] = tmp;
	}
	else m_pItems[m_nSize] = item;

	m_nSize++;
}

template<typename T>
inline void CMyArray<T>::PopBack()
{
	if (m_nSize == 0) {
		throw std::out_of_range("Array Is Empty");
	}

	m_pItems[m_nSize - 1] = T();
	m_nSize--;
}

template<typename T>
void CMyArray<T>::InsertAt(int index, const T& item)
{
	if (index < 0 || index > m_nSize) {
		throw std::out_of_range("Idx out of range");
	}

	if (index == m_nSize) {
		PushBack(item);
		return;
	}

	int capacity = m_nCapacity;

	if (m_nSize == capacity) {
		if (capacity > INT_MAX / 2) {
			throw std::length_error("Capacity Overflow");
		}

		capacity = (capacity == 0) ? 1 : capacity * 2;
	}

	CMyArray<T> tmp(capacity);

	for (int i = 0; i < index; i++) {
		tmp.PushBack(m_pItems[i]);
	}

	tmp.PushBack(item);

	for (int i = index; i < m_nSize; i++) {
		tmp.PushBack(m_pItems[i]);
	}

	Swap(tmp);
}

template<typename T>
void CMyArray<T>::RemoveAt(int index)
{
	if (index < 0 || index >= m_nSize) {
		throw std::out_of_range("Idx out of range");
	}

	CMyArray<T> temp(m_nCapacity);

	for (int i = 0; i < m_nSize; i++) {
		if (i != index) {
			temp.PushBack(m_pItems[i]);
		}
	}

	Swap(temp);
}

template<typename T>
void CMyArray<T>::Clear()
{
	delete[] m_pItems;

	m_pItems = nullptr;
	m_nSize = 0;
	m_nCapacity = 0;
}



template<typename T>
bool cmpAscend(const T& a, const T& b) { 
	return a < b;
}

template<typename T>
bool cmpDescend(const T& a, const T& b) {
	return a > b;
}

template<typename T>
void CMyArray<T>::Sort(bool (*cmp)(const T&, const T&))
{
	if (cmp == nullptr) {
		throw std::invalid_argument("Invalid comparator");
	}

	if (m_nSize <= 1) return;

	std::sort(m_pItems, m_pItems + m_nSize, cmp);
}





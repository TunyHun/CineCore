#pragma once
#include <iostream>
#include "CMyArray.h"



class CMyString {
private:
	char* m_pData;
	int m_nLength;

public:
	CMyString();
	CMyString(const char* str);
	CMyString(const CMyString& other);

	~CMyString();

	CMyString& operator=(const CMyString& other);
	CMyString operator+(const CMyString& other) const;
	CMyString& operator+=(const CMyString& other);

	//return char&
	//dc sua char qua kq
	char& operator[](int index);

	//const 1 ko cho sua kq tra ve, const 2 cho phep goi tu doi tuong const
	//return const char&
	//ko dc sua char qua kq
	const char& operator[](int index) const;

	bool operator==(const CMyString& other) const;
	bool operator!=(const CMyString& other) const;

	bool operator<(const CMyString& other) const;
	bool operator>(const CMyString& other) const;

	friend std::ostream& operator<<(std::ostream& out, const CMyString& str);
	friend std::istream& operator>>(std::istream& in, CMyString& str);

	bool HasEmbeddedNull() const;

	int Length() const;
	CMyString SubString(int start, int count) const;

	CMyString ToUpper() const;
	CMyString ToLower() const;

	CMyString Trim() const;
	int Find(const CMyString& sub) const;

	CMyArray<CMyString> Split(char delimeter) const;

	static CMyString FromInt(int value);
	int ToInt() const;

	static CMyString FromDouble(double value);
	double ToDouble() const;

};
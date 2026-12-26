#include "CMyString.h"
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <climits>
#include <limits>

// Xu li double
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cerrno>

CMyString::CMyString()
{
	m_nLength = 0;
	m_pData = new char[1];
	m_pData[0] = '\0';
}

CMyString::CMyString(const char* str)
{
	m_nLength = 0;

	if (str != nullptr) {
		while (str[m_nLength] != '\0') {
			if (m_nLength == INT_MAX - 1) {
				throw std::length_error("String Length Overflow");
			}
			m_nLength++;
		}
	}

	m_pData = new char[m_nLength + 1];

	for (int i = 0; i < m_nLength; i++) m_pData[i] = str[i];

	m_pData[m_nLength] = '\0';
}

CMyString::CMyString(const CMyString& other)
{
	m_nLength = other.m_nLength;

	m_pData = new char[m_nLength + 1];

	for (int i = 0; i < m_nLength; i++) {
		m_pData[i] = other.m_pData[i];
	}

	m_pData[m_nLength] = '\0';
}

CMyString::~CMyString()
{
	delete[] m_pData;
}

CMyString& CMyString::operator=(const CMyString& other)
{
	if (this == &other) return *this;

	char* newData = new char[other.m_nLength + 1];

	for (int i = 0; i < other.m_nLength; i++) {
		newData[i] = other.m_pData[i];
	}
	newData[other.m_nLength] = '\0';

	delete[] m_pData;
	m_pData = newData;
	m_nLength = other.m_nLength;

	return *this;
}

CMyString CMyString::operator+(const CMyString& other) const
{
	CMyString result;

	if (other.m_nLength > INT_MAX - 1 - m_nLength) {
		throw std::length_error("String Length Overflow");
	}
	int newLength = m_nLength + other.m_nLength;

	char* newData = new char[newLength + 1];

	for (int i = 0; i < m_nLength; i++) {
		newData[i] = m_pData[i];
	}

	for (int i = 0; i < other.m_nLength; i++) {
		newData[m_nLength + i] = other.m_pData[i];
	}

	newData[newLength] = '\0';

	delete[] result.m_pData;

	result.m_nLength = newLength;
	result.m_pData = newData;

	return result;
}


CMyString& CMyString::operator+=(const CMyString& other)
{
	*this = *this + other;
	return *this;
}

//return char&
//dc sua char qua kq
char& CMyString::operator[](int index)
{
	if (index < 0 || index >= m_nLength) {
		throw std::out_of_range("Index out of range");
	}

	return m_pData[index];
}

//const 1 ko cho sua kq tra ve, const 2 cho phep goi tu doi tuong const
//return const char&
//ko dc sua char qua kq
const char& CMyString::operator[](int index) const
{
	if (index < 0 || index >= m_nLength) {
		throw std::out_of_range("Index out of range");
	}

	return m_pData[index];
}

bool CMyString::operator==(const CMyString& other) const
{
	if (m_nLength != other.m_nLength) return false;

	for (int i = 0; i < m_nLength; i++) {
		if (m_pData[i] != other.m_pData[i]) return false;
	}

	return true;
}

bool CMyString::operator!=(const CMyString& other) const
{
	return !(*this == other);
}

bool CMyString::operator<(const CMyString& other) const
{
	int minLength;

	if (m_nLength < other.m_nLength) {
		minLength = m_nLength;
	}
	else minLength = other.m_nLength;

	for (int i = 0; i < minLength; i++) {
		if (m_pData[i] < other.m_pData[i]) return true;
		if (m_pData[i] > other.m_pData[i]) return false;
	}

	return m_nLength < other.m_nLength;
}

bool CMyString::operator>(const CMyString& other) const
{
	return other < *this;
}

bool CMyString::HasEmbeddedNull() const
{
	for (int i = 0; i < m_nLength; i++) {
		if (m_pData[i] == '\0') {
			return true;
		}
	}

	return false;
}

int CMyString::Length() const
{
	return m_nLength;
}

CMyString CMyString::SubString(int start, int count) const
{
	if (start < 0 || start > m_nLength) {
		throw std::out_of_range("Invalid start position");
	}

	if (count < 0) throw std::out_of_range("Invalid count");

	if (count > m_nLength - start) {
		count = m_nLength - start;
	}

	CMyString result;

	char* newData = new char[count + 1];

	for (int i = 0; i < count; i++) {
		newData[i] = m_pData[i + start];
	}
	newData[count] = '\0';
	
	delete[] result.m_pData;
	result.m_pData = newData;
	result.m_nLength = count;

	return result;
}

CMyString CMyString::ToUpper() const
{
	CMyString res = *this;
	for (int i = 0; i < m_nLength; i++) {
		if (res.m_pData[i] >= 97 && res.m_pData[i] <= 122) {
			res.m_pData[i] -= 32;
		}
	}
	return res;
}

CMyString CMyString::ToLower() const
{
	CMyString res = *this;
	for (int i = 0; i < m_nLength; i++) {
		if (res.m_pData[i] >= 65 && res.m_pData[i] <= 90) {
			res.m_pData[i] += 32;
		}
	}
	return res;
}

CMyString CMyString::Trim() const
{
	int start = 0;
	int end = m_nLength - 1;

	while (start < m_nLength && std::isspace(static_cast<unsigned char>(m_pData[start]))) {
		start++;
	}

	while (end >= start && std::isspace(static_cast<unsigned char>(m_pData[end]))) {
		end--;
	}

	return SubString(start, end - start + 1);
}

int CMyString::Find(const CMyString& sub) const
{
	if (sub.m_nLength == 0) return 0;

	if (sub.m_nLength > m_nLength) return -1;

	for (int i = 0; i <= m_nLength - sub.m_nLength; i++) {
		bool found = true;

		for (int j = 0; j < sub.m_nLength; j++) {
			if (m_pData[i + j] != sub.m_pData[j]) {
				found = false;
				break;
			}
		}

		if (found) return i;
	}

	return -1;
}

CMyArray<CMyString> CMyString::Split(char delimeter) const
{
	CMyArray<CMyString>res;

	int start = 0, end = 0;

	while (end < m_nLength) {
		if (m_pData[end] == delimeter) {
			CMyString tmp = SubString(start, end - start);
			res.PushBack(tmp);

			start = end + 1;
		}
		end++;
	}

	CMyString tmp = SubString(start, m_nLength - start);
	res.PushBack(tmp);

	return res;
}

CMyString CMyString::FromInt(int value)
{
	char buffer[sizeof(int) * CHAR_BIT + 2];

	int length = 0;

	bool negative = (value < 0);

	do {
		int digit = value % 10;

		if (digit < 0) {
			digit = -digit;
		}

		buffer[length++] = static_cast<char>('0' + digit);

		value /= 10;

	} while (value != 0);

	if (negative) {
		buffer[length++] = '-';
	}

	int left = 0;
	int right = length - 1;

	while (left < right) {

		char temp = buffer[left];

		buffer[left] = buffer[right];

		buffer[right] = temp;

		left++;
		right--;
	}

	buffer[length] = '\0';

	return CMyString(buffer);
}

int CMyString::ToInt() const
{
	if (m_nLength == 0) {
		throw std::invalid_argument("Empty string");
	}

	int start = 0;

	bool negative = false;

	if (m_pData[0] == '-' || m_pData[0] == '+') {
		negative = (m_pData[0] == '-');
		start = 1;
	}

	if (start == m_nLength) {
		throw std::invalid_argument("Invalid integer");
	}

	unsigned int positiveLimit = INT_MAX;
	unsigned int negativeLimit = static_cast<unsigned int>(-(INT_MIN + 1)) + 1u;

	unsigned int limit = negative ? negativeLimit : positiveLimit;

	unsigned int result = 0;

	for (int i = start; i < m_nLength; i++) {
		if (m_pData[i] < '0' || m_pData[i] > '9') {
			throw std::invalid_argument("Invalid integer");
		}

		unsigned int digit = m_pData[i] - '0';

		if (result > (limit - digit) / 10) {
			throw std::overflow_error("Integer overflow");
		}

		result = result * 10 + digit;
	}

	if (negative) {
		if (result == negativeLimit) {
			return INT_MIN;
		}
		return -static_cast<int>(result);
	}

	return static_cast<int>(result);
}

CMyString CMyString::FromDouble(double value)
{
	if (!std::isfinite(value)) {
		throw std::invalid_argument("Invalid double");
	}

	char buffer[128];

	int length = std::snprintf(
		buffer,
		sizeof(buffer),
		"%.*g",
		std::numeric_limits<double>::max_digits10,
		value
	);

	if (length < 0 || static_cast<std::size_t>(length) >= sizeof(buffer)) {
		throw std::runtime_error("Conversion failed");
	}

	return CMyString(buffer);
}

double CMyString::ToDouble() const
{
	if (m_nLength == 0) {
		throw std::invalid_argument("Empty string");
	}

	if (std::isspace(static_cast<unsigned char>(m_pData[0]))) {
		throw std::invalid_argument("Invalid double");
	}

	char* end = nullptr;

	errno = 0;

	double value = std::strtod(m_pData, &end);

	if (end == m_pData || end != m_pData + m_nLength || !std::isfinite(value)) {
		throw std::invalid_argument("Invalid double");
	}

	if (errno == ERANGE && value == 0.0) {
		throw std::out_of_range("Double out of range");
	}

	return value;
}

std::ostream& operator<<(std::ostream& out, const CMyString& str)
{
	out << str.m_pData;
	return out;
}

std::istream& operator>>(std::istream& in, CMyString& str)
{
	std::istream::sentry sentry(in);
	if (!sentry) return in;

	CMyString result;
	int capacity = 1;

	while (true) {
		int next = in.peek();

		if (next == std::istream::traits_type::eof()) break;

		if (std::isspace(static_cast<unsigned char>(next))) break;

		char ch;

		if (!in.get(ch)) break;

		if (result.m_nLength + 1 == capacity) {

			if (capacity > INT_MAX / 2) {
				throw std::length_error("String Capacity Overflow");
			}

			int newCapacity = 2 * capacity;

			char* newData = new char[newCapacity];

			for (int i = 0; i <= result.m_nLength; i++) {
				newData[i] = result.m_pData[i];
			}

			delete[] result.m_pData;

			result.m_pData = newData;
			capacity = newCapacity;
		}

		result.m_pData[result.m_nLength] = ch;
		result.m_nLength++;
		result.m_pData[result.m_nLength] = '\0';
	}

	if (result.m_nLength == 0) {
		in.setstate(std::ios::failbit);
	}
	else if (!in.fail()) str = result;

	return in;
}



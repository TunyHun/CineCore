#include "CPerson.h"
#include <iostream>
#include <stdexcept>

CPerson::CPerson()
{
}

CPerson::CPerson(const CMyString& fullName, const CMyString& phone)
{
	SetFullName(fullName);
	SetPhone(phone);
}

const CMyString& CPerson::GetFullName() const
{
	return m_FullName;
}

const CMyString& CPerson::GetPhone() const
{
	return m_Phone;
}

void CPerson::SetFullName(const CMyString& fullName)
{
	CMyString tmp = fullName.Trim();

	if (tmp.Length() == 0) {
		throw std::invalid_argument("Empty Full Name");
	}

	if (tmp.HasEmbeddedNull() || 
		tmp.Find("|") != -1 ||
		tmp.Find("\n") != -1 ||
		tmp.Find("\r") != -1) 
	{
		throw std::invalid_argument("Invalid FullName");
	}

	m_FullName = tmp;
}

void CPerson::SetPhone(const CMyString& phone)
{
	CMyString tmp = phone.Trim();

	if (tmp.Length() == 0) {
		throw std::invalid_argument("Empty Phone Number");
	}

	for (int i = 0; i < tmp.Length(); i++) {
		if (tmp[i] < '0' || tmp[i] > '9') {
			throw std::invalid_argument("Invalid Phone Number");
		}
	}

	m_Phone = tmp;
}

void CPerson::PrintInfo() const
{
	std::cout << "Full Name: " << m_FullName << '\n';
	std::cout << "Phone: " << m_Phone << "\n";
}





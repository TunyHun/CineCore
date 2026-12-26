#include "CCustomer.h"
#include <stdexcept>
#include <climits>
#include <iostream>
#include "CMyArray.h"

void CCustomer::SetId(const CMyString& id)
{
	CMyString tmp = id.Trim();

	if (tmp.Length() == 0) {
		throw std::invalid_argument("Empty ID");
	}

	for (int i = 0; i < tmp.Length(); i++) {
		char ch = tmp[i];
		bool isDigit = (ch >= '0' && ch <= '9');
		bool isUpper = (ch >= 'A' && ch <= 'Z');
		bool isLower = (ch >= 'a' && ch <= 'z');

		if (!isDigit && !isUpper && !isLower) {
			throw std::invalid_argument("Invalid Customer ID");
		}
	}

	m_Id = tmp.ToUpper();
}

CCustomer::CCustomer() : m_LoyaltyPoints(0)
{
}

CCustomer::CCustomer(const CMyString& id, const CMyString& fullname, const CMyString& phone, int points)
	: CPerson(fullname, phone), m_LoyaltyPoints(0)
{
	SetId(id);
	AddPoints(points);
}

const CMyString& CCustomer::GetId() const
{
	return m_Id;
}

int CCustomer::GetPoints() const
{
	return m_LoyaltyPoints;
}

CMyString CCustomer::GetMembershipRank() const
{
	if (m_LoyaltyPoints >= 1000) {
		return "Platinum";
	}

	if (m_LoyaltyPoints >= 500) {
		return "Gold";
	}

	if (m_LoyaltyPoints >= 100) {
		return "Silver";
	}

	return "Bronze";
}

void CCustomer::AddPoints(int points)
{
	if (points < 0) {
		throw std::invalid_argument("Invalid Points");
	}

	if (points > INT_MAX - m_LoyaltyPoints) {
		throw std::overflow_error("Points Overflow");
	}

	m_LoyaltyPoints += points;
}

void CCustomer::RemovePoints(int points)
{
	if (points < 0) {
		throw std::invalid_argument("Invalid Points");
	}

	if (points > m_LoyaltyPoints) {
		throw std::logic_error("Insufficient Loyalty Points");
	}

	m_LoyaltyPoints -= points;
}

void CCustomer::PrintInfo() const
{
	std::cout << "Customer ID: " << m_Id << '\n';
	CPerson::PrintInfo();
	std::cout << "Loyalty Points: " << m_LoyaltyPoints << '\n';
	std::cout << "Membership Rank: " << GetMembershipRank() << '\n';
}

CMyString CCustomer::ToFileString() const
{
	if (m_Id.Length() == 0) {
		throw std::logic_error("Customer Has Not Been Initialized");
	}

	return m_Id + "|" + GetFullName() + "|" + GetPhone() + "|" + CMyString::FromInt(m_LoyaltyPoints);

	// Implicit Conversion: Compiler tự chuyển đổi kiểu nhờ Constructor
	// tmp + "Hello" ~ tmp.operator+(CMyString("Hello"))
}

void CCustomer::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 4) {
		throw std::invalid_argument("Invalid Customer Data");
	}

	int points = fields[3].ToInt();

	CCustomer tmp(fields[0], fields[1], fields[2], points);

	*this = tmp;
}







#include "CStaff.h"
#include "CMyArray.h"
#include <iostream>
#include <stdexcept>

void CStaff::SetStaffId(const CMyString& id)
{
	CMyString tmp = id.Trim();

	if (tmp.Length() == 0) {
		throw std::invalid_argument("Empty Staff ID");
	}

	for (int i = 0; i < tmp.Length(); i++) {
		char ch = tmp[i];
		bool isDigit = (ch >= '0' && ch <= '9');
		bool isUpper = (ch >= 'A' && ch <= 'Z');
		bool isLower = (ch >= 'a' && ch <= 'z');

		if (!isDigit && !isUpper && !isLower) {
			throw std::invalid_argument("Invalid Staff ID");
		}
	}

	m_StaffId = tmp.ToUpper();
}

CStaff::CStaff() : m_Shift(Shift::Morning)
{
}

CStaff::CStaff(const CMyString& id, const CMyString& fullname, const CMyString& phone, Shift shift)
	: CPerson(fullname, phone), m_Shift(Shift::Morning)
{
	SetStaffId(id);
	SetShift(shift);
}

const CMyString& CStaff::GetStaffId() const
{
	return m_StaffId;
}

Shift CStaff::GetShift() const
{
	return m_Shift;
}

void CStaff::SetShift(Shift shift)
{
	switch (shift) {

	case Shift::Morning:
	case Shift::Afternoon:
	case Shift::Evening:
		m_Shift = shift;
		break;

	default:
		throw std::invalid_argument("Invalid Shift");
	}
}

CMyString CStaff::ShiftToString(Shift shift)
{
	switch (shift) {

	case Shift::Morning:
		return "Morning";

	case Shift::Afternoon:
		return "Afternoon";

	case Shift::Evening:
		return "Evening";

	default:
		throw std::invalid_argument("Invalid Shift");
	}
}

Shift CStaff::StringToShift(const CMyString& str)
{
	CMyString tmp = str.Trim().ToLower();

	// Implicit Conversion: Compiler tự chuyển đổi kiểu nhờ Constructor
	// tmp == "morning" ~ temp.operator==(CMyString("morning"));

	if (tmp == "morning") return Shift::Morning;
	if (tmp == "afternoon") return Shift::Afternoon;
	if (tmp == "evening") return Shift::Evening;

	throw std::invalid_argument("Invalid Shift");
}

void CStaff::PrintInfo() const
{
	std::cout << "Staff ID: " << m_StaffId << '\n';
	CPerson::PrintInfo();
	std::cout << "Shift: " << ShiftToString(m_Shift) << '\n';
}

CMyString CStaff::ToFileString() const
{
	if (m_StaffId.Length() == 0) {
		throw std::logic_error("Staff Has Not Been Initialized");
	}

	return m_StaffId + "|" + GetFullName() + "|" + GetPhone() + "|" + ShiftToString(m_Shift);
}

void CStaff::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 4) {
		throw std::invalid_argument("Invalid Staff Data");
	}

	Shift shift = StringToShift(fields[3]);

	CStaff tmp(fields[0], fields[1], fields[2], shift);

	*this = tmp;
}




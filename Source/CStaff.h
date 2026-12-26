#pragma once

#include "CPerson.h"


enum class Shift
{
	Morning,
	Afternoon,
	Evening
};

class CStaff : public CPerson {
private:
	CMyString m_StaffId;
	Shift m_Shift;

	void SetStaffId(const CMyString& id);

public:
	CStaff();
	CStaff(const CMyString& id, const CMyString& fullname, const CMyString& phone, Shift shift);

	~CStaff() = default;

	const CMyString& GetStaffId() const;
	Shift GetShift() const;

	void SetShift(Shift shift);

	static CMyString ShiftToString(Shift shift);
	static Shift StringToShift(const CMyString& str);

	void PrintInfo() const override;

	CMyString ToFileString() const override;

	void FromFileString(const CMyString& data) override;
};


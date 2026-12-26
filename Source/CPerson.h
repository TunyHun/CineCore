#pragma once

#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CPerson : public IPrintable, public ISerializable
{
private:
	CMyString m_FullName;
	CMyString m_Phone;

protected:
	CPerson(const CPerson& other) = default;
	CPerson& operator=(const CPerson& other) = default;

public:
	CPerson();
	CPerson(const CMyString& fullName, const CMyString& phone);

	virtual ~CPerson() = default;

	const CMyString& GetFullName() const;
	const CMyString& GetPhone() const;

	void SetFullName(const CMyString& fullName);
	void SetPhone(const CMyString& phone);

	void PrintInfo() const override;
};
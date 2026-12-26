#pragma once

#include "CPerson.h"

class CCustomer : public CPerson {
private:
	CMyString m_Id;
	int m_LoyaltyPoints;

	void SetId(const CMyString& id);

public:
	CCustomer();
	CCustomer(const CMyString& id, const CMyString& fullname,
		const CMyString& phone, int points = 0);

	~CCustomer() = default;

	const CMyString& GetId() const;
	int GetPoints() const;
	CMyString GetMembershipRank() const;

	void AddPoints(int points);
	void RemovePoints(int points);

	void PrintInfo() const override;

	CMyString ToFileString() const override;

	void FromFileString(const CMyString& data) override;
};

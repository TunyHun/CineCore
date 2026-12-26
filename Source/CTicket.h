#pragma once
#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CTicket : public IPrintable, public ISerializable
{
private:
	CMyString m_Id;
	CMyString m_CustomerId;
	CMyString m_ShowtimeId;

	int m_Row;
	int m_Col;

	double m_BasePrice;
	double m_GlassesFee;

	bool m_IsCancelled;

	static CMyString NormalizeId(const CMyString& id);
	static int ValidateIndex(int idx, int limit);
	

protected:
	static double ValidatePrice(double price);

	CTicket();
	CTicket(
		const CMyString& id,
		const CMyString& customerId,
		const CMyString& showtimeId,
		int row,
		int col,
		double basePrice,
		double glassesFee
	);

	CTicket(const CTicket& other) = default;
	CTicket& operator=(const CTicket& other) = default;

	CMyString SerializeCommonFields() const;

public:
	virtual ~CTicket() = default;

	const CMyString& GetId() const;
	const CMyString& GetCustomerId() const;
	const CMyString& GetShowtimeId() const;
	int GetRow() const;
	int GetCol() const;
	double GetBasePrice() const;
	double GetGlassesFee() const;
	bool IsCancelled() const;
	CMyString GetSeatLabel() const;


	void Cancel();
	virtual double CalculatePrice() const = 0;
	virtual CMyString GetType() const = 0;

	void PrintInfo() const override;
};
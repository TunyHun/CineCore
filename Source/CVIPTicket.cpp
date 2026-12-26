#include "CVIPTicket.h"
#include "CMyArray.h"
#include "MoneyUtils.h"

#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

CVIPTicket::CVIPTicket()
	: CTicket(), m_VIPFee(0.0)
{
}

CVIPTicket::CVIPTicket(const CMyString& id, const CMyString& customerId, const CMyString& showtimeId, int row, int col, double basePrice, double glassesFee, double vipFee)
	: CTicket(id, customerId, showtimeId, row, col, basePrice, glassesFee),
		m_VIPFee(ValidatePrice(vipFee))
{
	CalculatePrice();
}

double CVIPTicket::GetVIPFee() const
{
	return m_VIPFee;
}

double CVIPTicket::CalculatePrice() const
{
	double total = GetBasePrice() + GetGlassesFee() + m_VIPFee;

	if (!std::isfinite(total)) {
		throw std::overflow_error("Ticket Price Overflow");
	}

	return total;
}

CMyString CVIPTicket::GetType() const
{
	return "VIP";
}

void CVIPTicket::PrintInfo() const
{
	CTicket::PrintInfo();

	cout << "VIP Fee: ";
	PrintUSD(cout, m_VIPFee);

	cout << "Total price: ";
	PrintUSD(cout, CalculatePrice());

	cout << "Status: " << (IsCancelled() ? "Cancelled" : "Active") << '\n';
}

CMyString CVIPTicket::ToFileString() const
{
	// Type|ID|CustomerID|ShowtimeID|Row|Col|BasePrice|GlassesFee|IsCancelled|VIPFee
	
	return GetType() + "|" + SerializeCommonFields() + "|" + CMyString::FromDouble(m_VIPFee);
}

void CVIPTicket::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 10) {
		throw invalid_argument("Invalid Ticket Data");
	}

	if (fields[0] != "VIP") {
		throw invalid_argument("Invalid Ticket Type");
	}

	int row = fields[4].ToInt();
	int col = fields[5].ToInt();

	double basePrice = fields[6].ToDouble();
	double glassesFee = fields[7].ToDouble();
	double vipFee = fields[9].ToDouble();

	if (fields[8] != "1" && fields[8] != "0") {
		throw invalid_argument("Invalid Cancellation Status");
	}

	bool isCancelled = (fields[8] == "1");

	CVIPTicket tmp(
		fields[1],
		fields[2],
		fields[3],
		row,
		col,
		basePrice,
		glassesFee,
		vipFee
	);

	if (isCancelled) tmp.Cancel();

	*this = tmp;
}


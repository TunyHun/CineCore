#include "CStudentTicket.h"
#include "CMyArray.h"
#include "MoneyUtils.h"

#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

CStudentTicket::CStudentTicket()
	: CTicket()
{
}

CStudentTicket::CStudentTicket(const CMyString& id, const CMyString& customerId, const CMyString& showtimeId, int row, int col, double basePrice, double glassesFee)
	: CTicket(id, customerId, showtimeId, row, col, basePrice, glassesFee)
{
	CalculatePrice();
}

double CStudentTicket::GetDiscountRate()
{
	return DISCOUNT_RATE;
}

double CStudentTicket::GetDiscountAmount() const
{
	return GetBasePrice() * DISCOUNT_RATE;
}

double CStudentTicket::CalculatePrice() const
{
	double total = GetBasePrice() - GetDiscountAmount() + GetGlassesFee();

	if (!std::isfinite(total)) {
		throw std::overflow_error("Ticket Price Overflow");
	}

	return total;
}

CMyString CStudentTicket::GetType() const
{
	return "STUDENT";
}

void CStudentTicket::PrintInfo() const
{
    CTicket::PrintInfo();

    cout << "Discount rate: " << GetDiscountRate() * 100 << "%\n";
    cout << "Discount amount: ";
	PrintUSD(cout, GetDiscountAmount());

	cout << "Total price: ";
	PrintUSD(cout, CalculatePrice());

	cout << "Status: " << (IsCancelled() ? "Cancelled" : "Active") << '\n';
}

CMyString CStudentTicket::ToFileString() const
{
	// TYPE|ID|CustomerID|ShowtimeID|Row|Col|BasePrice|GlassesFee|IsCancelled

	return GetType() + "|" + SerializeCommonFields();
}

void CStudentTicket::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 9) {
		throw invalid_argument("Invalid Student Ticket Data");
	}

	if (fields[0] != "STUDENT") {
		throw invalid_argument("Invalid Ticket Type");
	}

	int row = fields[4].ToInt();
	int col = fields[5].ToInt();

	double basePrice = fields[6].ToDouble();
	double glassesFee = fields[7].ToDouble();

	if (fields[8] != "1" && fields[8] != "0") {
		throw invalid_argument("Invalid Cancellation status");
	}

	bool isCancelled = (fields[8] == "1");

	CStudentTicket tmp(
		fields[1],
		fields[2],
		fields[3],
		row,
		col,
		basePrice,
		glassesFee
	);

	if (isCancelled) tmp.Cancel();

	*this = tmp;
}

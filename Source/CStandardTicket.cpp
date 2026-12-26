#include "CStandardTicket.h"
#include "CMyArray.h"
#include "MoneyUtils.h"

#include <stdexcept>
#include <cmath>

CStandardTicket::CStandardTicket() : CTicket()
{
}

CStandardTicket::CStandardTicket(const CMyString& id, const CMyString& customerId, const CMyString& showtimeId, int row, int col, double basePrice, double glassesFee)
	: CTicket(id, customerId, showtimeId, row, col, basePrice, glassesFee)
{
	CalculatePrice();
}

double CStandardTicket::CalculatePrice() const
{
	double total = GetBasePrice() + GetGlassesFee();

	if (!std::isfinite(total)) {
		throw std::overflow_error("Ticket Price Overflow");
	}

	return total;
}

CMyString CStandardTicket::GetType() const
{
	return "STANDARD";
}

void CStandardTicket::PrintInfo() const
{
	CTicket::PrintInfo();

	std::cout << "Total price: ";
	PrintUSD(std::cout, CalculatePrice());

	std::cout << "Status: " << (IsCancelled() ? "Cancelled" : "Active") << '\n';
}

CMyString CStandardTicket::ToFileString() const
{
	// Type|ID|CustomerID|ShowtimeID|Row|Col|BasePrice|GlassesFee|IsCancelled
	
	return GetType() + "|" + SerializeCommonFields();
}

void CStandardTicket::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 9) {
		throw std::invalid_argument("Invalid Standard Ticket Data");
	}

	if (fields[0] != "STANDARD") {
		throw std::invalid_argument("Invalid Ticket Type");
	}

	int row = fields[4].ToInt();
	int col = fields[5].ToInt();

	double basePrice = fields[6].ToDouble();
	double glassesFee = fields[7].ToDouble();

	if (fields[8] != "0" && fields[8] != "1") {
		throw std::invalid_argument("Invalid Cancellation Status");
	}

	bool isCancelled = (fields[8] == "1");

	CStandardTicket tmp(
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


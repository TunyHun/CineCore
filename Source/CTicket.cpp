#include "CTicket.h"
#include "MoneyUtils.h"

#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

CMyString CTicket::NormalizeId(const CMyString& id)
{
    CMyString temp = id.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty ID");
    }

    for (int i = 0; i < temp.Length(); i++) {

        char ch = temp[i];

        bool isDigit = ch >= '0' && ch <= '9';
        bool isUpper = ch >= 'A' && ch <= 'Z';
        bool isLower = ch >= 'a' && ch <= 'z';

        if (!isDigit && !isUpper && !isLower) {
            throw std::invalid_argument("Invalid ID");
        }
    }

    return temp.ToUpper();
}

int CTicket::ValidateIndex(int idx, int limit)
{
    if (idx < 0 || idx >= limit) {
        throw std::invalid_argument("Invalid Index");
    }
    return idx;
}

double CTicket::ValidatePrice(double price)
{
    if (!std::isfinite(price) || price < 0) {
        throw std::invalid_argument("Invalid Price");
    }
    return price;
}

CTicket::CTicket()
	: m_Row(-1), m_Col(-1),
	  m_BasePrice(0.0), m_GlassesFee(0.0),
	  m_IsCancelled(false)
{
}

CTicket::CTicket(
    const CMyString& id,
    const CMyString& customerId,
    const CMyString& showtimeId,
    int row,
    int col,
    double basePrice,
    double glassesFee
)
    : m_Id(NormalizeId(id)),
    m_CustomerId(NormalizeId(customerId)),
    m_ShowtimeId(NormalizeId(showtimeId)),
    m_Row(ValidateIndex(row, 26)),
    m_Col(ValidateIndex(col, 99)),
    m_BasePrice(ValidatePrice(basePrice)),
    m_GlassesFee(ValidatePrice(glassesFee)),
    m_IsCancelled(false)
{
}

CMyString CTicket::SerializeCommonFields() const
{
    // ID|CustomerID|ShowtimeID|Row|Col|BasePrice|GlassesFee|IsCancelled

    if (m_Id.Length() == 0) {
        throw std::logic_error("Ticket Has Not Been Initialized");
    }

    return m_Id + "|"
         + m_CustomerId + "|"
         + m_ShowtimeId + "|"
         + CMyString::FromInt(m_Row) + "|"
         + CMyString::FromInt(m_Col) + "|"
         + CMyString::FromDouble(m_BasePrice) + "|"
         + CMyString::FromDouble(m_GlassesFee) + "|"
         + CMyString::FromInt(m_IsCancelled ? 1 : 0);
}

const CMyString& CTicket::GetId() const
{
    return m_Id;
}

const CMyString& CTicket::GetCustomerId() const
{
    return m_CustomerId;
}

const CMyString& CTicket::GetShowtimeId() const
{
    return m_ShowtimeId;
}

int CTicket::GetRow() const
{
    return m_Row;
}

int CTicket::GetCol() const
{
    return m_Col;
}

double CTicket::GetBasePrice() const
{
    return m_BasePrice;
}


double CTicket::GetGlassesFee() const
{
    return m_GlassesFee;
}

bool CTicket::IsCancelled() const {
    return m_IsCancelled;
}

CMyString CTicket::GetSeatLabel() const
{
    if (m_Row < 0 || m_Row >= 26 || m_Col < 0 || m_Col >= 99) {
        throw std::logic_error("Invalid Seat Coordinates");
    }

    CMyString rowLabel("A");

    rowLabel[0] = static_cast<char>('A' + m_Row);

    return rowLabel + CMyString::FromInt(m_Col + 1);
}

void CTicket::Cancel()
{
    if (m_Id.Length() == 0) {
        throw std::logic_error("Ticket Has Not Been Initialized");
    }

    if (m_IsCancelled) {
        throw std::logic_error("Ticket Is Already Cancelled");
    }

    m_IsCancelled = true;
}

void CTicket::PrintInfo() const
{
    cout << "Ticket ID: " << GetId() << '\n';
    cout << "Ticket type: " << GetType() << '\n';

    cout << "Customer ID: " << GetCustomerId() << '\n';

    cout << "Showtime ID: " << GetShowtimeId() << '\n';
    cout << "Seat: " << GetSeatLabel() << '\n';

    cout << "Base price: ";
    PrintUSD(cout, GetBasePrice());

    cout << "3D glasses fee: ";
    PrintUSD(cout, GetGlassesFee());
}







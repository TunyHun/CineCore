#include "CSeat.h"
#include <stdexcept>

CSeat::CSeat() : m_IsVIP(false), m_IsBooked(false)
{
}

CSeat::CSeat(bool isVIP) : m_IsVIP(isVIP), m_IsBooked(false)
{
}

bool CSeat::IsVIP() const
{
	return m_IsVIP;
}

bool CSeat::IsBooked() const
{
	return m_IsBooked;
}

void CSeat::SetVIP(bool isVIP)
{
	if (m_IsBooked && m_IsVIP != isVIP) {
		throw std::logic_error("Cannot Change Booked Seat Type");
	}

	m_IsVIP = isVIP;
}

void CSeat::Book()
{
	if (m_IsBooked) {
		throw std::logic_error("Seat Already Booked");
	}

	m_IsBooked = true;
}

void CSeat::CancelBook()
{
	if (!m_IsBooked) {
		throw std::logic_error("Seat Is Not Booked");
	}

	m_IsBooked = false;
}

char CSeat::GetSymbol() const
{
	if (m_IsBooked) return 'X';
	if (m_IsVIP) return 'V';
	return 'O';
}




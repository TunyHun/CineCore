#include "TicketFactory.h"

#include "CStandardTicket.h"
#include "CVIPTicket.h"
#include "CStudentTicket.h"

#include "CMyArray.h"
#include <stdexcept>


CTicket* CreateTicket(const CMyString& type)
{
	if (type == "STANDARD") return new CStandardTicket();

	if (type == "VIP") return new CVIPTicket();

	if (type == "STUDENT") return new CStudentTicket();

	throw std::invalid_argument("Invalid Ticket Type");
}

CTicket* CreateTicketFromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() == 0 || fields[0].Trim().Length() == 0) {
		throw std::invalid_argument("Empty Ticket Data");
	}

	CTicket* pTicket = CreateTicket(fields[0]);

	try {
		pTicket->FromFileString(data);
	}
	catch (...) {
		delete pTicket;
		throw;
	}

	return pTicket;
}

void ClearTickets(CMyArray<CTicket*>& tickets)
{
	for (int i = 0; i < tickets.GetSize(); i++) {
		delete tickets[i];
		tickets[i] = nullptr;
	}

	tickets.Clear();
}
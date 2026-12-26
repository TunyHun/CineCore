#pragma once

#include "CTicket.h"

CTicket* CreateTicket(const CMyString& type);

CTicket* CreateTicketFromFileString(const CMyString& data);

void ClearTickets(CMyArray<CTicket*>& tickets);
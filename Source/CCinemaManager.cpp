#include "CCinemaManager.h"
#include "MovieFactory.h"
#include "TicketFactory.h"
#include "MoneyUtils.h"
#include "FileUtils.h"

#include "CStandardTicket.h"
#include "CVIPTicket.h"
#include "CStudentTicket.h"

#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <cmath>

#include <filesystem>
#include <system_error>
namespace fs = std::filesystem;

namespace
{
    double AddRevenue(double total, double price)
    {
        if (!std::isfinite(price) || price < 0) {
            throw std::logic_error("Invalid Ticket Price");
        }

        double res = total + price;

        if (!std::isfinite(res)) {
            throw std::overflow_error("Revenue Overflow");
        }

        return res;
    }

    template<typename T> 
    void CheckOwnedPointers(const CMyArray<T*>& items)
    {   // ValidateOwnerShip()
        for (int i = 0; i < items.GetSize(); i++) {
            if (items[i] == nullptr) {
                throw std::logic_error("Null Owned Pointers");
            }

            for (int j = i + 1; j < items.GetSize(); j++) {
                if (items[i] == items[j]) {
                    throw std::logic_error("Duplicate Owned Pointers");
                }
            }
        }
    }

    template<typename T, typename Getter>
    void CheckUniqueId( // ValidateUniqueId()
        const CMyArray<T>& items,
        Getter getId,
        const char* errorMsg
    ) 
    {
        for (int i = 0; i < items.GetSize(); i++) {
            CMyString id = getId(items[i]);
            if (id.Length() == 0 || id != id.Trim().ToUpper()) {
                throw std::logic_error(errorMsg);
            }

            for (int j = i + 1; j < items.GetSize(); j++) {
                if (id == getId(items[j])) {
                    throw std::logic_error(errorMsg);
                }
            }
        }
    }
}

CCustomer* CCinemaManager::FindCustomerMutableById(const CMyString& id)
{
    int idx = FindCustomerIndexById(id);

    if (idx == -1) return nullptr;

    return &m_Customers[idx];
}

CStaff* CCinemaManager::FindStaffMutableById(const CMyString& id)
{
    int index = FindStaffIndexById(id);

    if (index == -1) {
        return nullptr;
    }

    return &m_Staffs[index];
}

CMovie* CCinemaManager::FindMovieMutableById(const CMyString& id)
{
    int index = FindMovieIndexById(id);

    if (index == -1) {
        return nullptr;
    }

    return m_Movies[index];
}

CRoom* CCinemaManager::FindRoomMutableById(const CMyString& id)
{
    int index = FindRoomIndexById(id);

    if (index == -1) {
        return nullptr;
    }

    return &m_Rooms[index];
}

CShowtime* CCinemaManager::FindShowtimeMutableById(const CMyString& id)
{
    int index = FindShowtimeIndexById(id);

    if (index == -1) {
        return nullptr;
    }

    return &m_Showtimes[index];
}

CTicket* CCinemaManager::FindTicketMutableById(const CMyString& id)
{
    int index = FindTicketIndexById(id);

    if (index == -1) {
        return nullptr;
    }

    return m_Tickets[index];
}

bool CCinemaManager::HasCustomerTickets(const CMyString& customerId) const
{
    CMyString key = customerId.Trim().ToUpper();

    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        if (m_Tickets[i] != nullptr && m_Tickets[i]->GetCustomerId() == key) {
            return true;
        }
    }

    return false;
}

bool CCinemaManager::HasMovieShowtimes(const CMyString& movieId) const
{
    CMyString key = movieId.Trim().ToUpper();

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        if (m_Showtimes[i].GetMovieId() == key) {
            return true;
        }
    }

    return false;
}

bool CCinemaManager::HasRoomShowtimes(const CMyString& roomId) const
{
    CMyString key = roomId.Trim().ToUpper();

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        if (m_Showtimes[i].GetRoomId() == key) {
            return true;
        }
    }

    return false;
}

bool CCinemaManager::HasShowtimeConflict(const CShowtime& showtime, int ignoreIndex) const
{
    // A = [S1, E1), B = [S2, E2)
    // Dk ko trung: E1 <= S2 || E2 <= S1
    // ignoreIndex dung trong UpdateShowtime de bo qua chinh no khi dag duyet mang

    long long newStart = showtime.GetStartMinutes();
    long long newEnd = showtime.GetEndMinutes();

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        if (i == ignoreIndex) continue;

        const CShowtime& current = m_Showtimes[i];

        if (current.GetRoomId() != showtime.GetRoomId()) continue;

        long long curStart = current.GetStartMinutes();
        long long curEnd = current.GetEndMinutes();

        if (newStart < curEnd && curStart < newEnd) {
            return true;
        }
    }

    return false;
}

bool CCinemaManager::HasShowtimeTickets(const CMyString& showtimeId) const
{
    CMyString key = showtimeId.Trim().ToUpper();

    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        if (m_Tickets[i] != nullptr && m_Tickets[i]->GetShowtimeId() == key) {
            return true;
        }
    }

    return false;
}

bool CCinemaManager::CompareCustomersByPoints(const CCustomer& a, const CCustomer& b)
{
    if (a.GetPoints() != b.GetPoints()) {
        return a.GetPoints() > b.GetPoints();
    }

    return a.GetId() < b.GetId();
}

bool CCinemaManager::CompareMoviesByTitle(CMovie* const& a,CMovie* const& b)
{
    const CMovie* pA = a;
    const CMovie* pB = b;

    if (pA->GetTitle() != pB->GetTitle()) {
        return pA->GetTitle() < pB->GetTitle();
    }

    return pA->GetId() < pB->GetId();
}

bool CCinemaManager::CompareShowtimesByStartTime(const CShowtime& a, const CShowtime& b)
{
    long long startA = a.GetStartMinutes();
    long long startB = b.GetStartMinutes();

    if (startA != startB) return startA < startB;

    return a.GetId() < b.GetId();
}

void CCinemaManager::ValidateOwnerShip() const
{
    CheckOwnedPointers(m_Movies);
    CheckOwnedPointers(m_Tickets);
}

void CCinemaManager::ValidateUniqueId() const
{
    CheckUniqueId(
        m_Customers,
        [](const CCustomer& x) { return x.GetId(); },
        "Invalid Or Duplicate Customer ID"
    );

    CheckUniqueId(
        m_Staffs,
        [](const CStaff& x) { return x.GetStaffId(); },
        "Invalid Or Duplicate Staff ID"
    );

    CheckUniqueId(
        m_Movies,
        [](const CMovie* x) { return x->GetId(); },
        "Invalid Or Duplicate Movie ID"
    );

    CheckUniqueId(
        m_Rooms,
        [](const CRoom& x) { return x.GetRoomId(); },
        "Invalid Or Duplicate Room ID"
    );

    CheckUniqueId(
        m_Showtimes,
        [](const CShowtime& x) { return x.GetId(); },
        "Invalid Or Duplicate Showtime ID"
    );

    CheckUniqueId(
        m_Tickets,
        [](const CTicket* x) { return x->GetId(); },
        "Invalid Or Duplicate Ticket ID"
    );
}

void CCinemaManager::ValidateMasterData() const
{
    // Customer Points
    // Staff Shift
    // Movie duration + surcharge
    // Room row + col + bookedSeat?

    for (int i = 0; i < m_Customers.GetSize(); i++) {
        if (m_Customers[i].GetPoints() < 0) {
            throw std::logic_error("Negative Loyalty Points");
        }
    }

    for (int i = 0; i < m_Staffs.GetSize(); i++) {
        Shift shift = m_Staffs[i].GetShift();

        if (shift != Shift::Morning &&
            shift != Shift::Afternoon &&
            shift != Shift::Evening) 
        {
            throw std::logic_error("Invalid Staff Shift");
        }
    }

    for (int i = 0; i < m_Movies.GetSize(); i++) {
        const CMovie* movie = m_Movies[i];

        if (movie->GetDuration() <= 0) {
            throw std::logic_error("Invalid Movie Duration");
        }
        
        double surcharge = movie->GetSurcharge();

        if (!std::isfinite(surcharge) || surcharge < 0) {
            throw std::logic_error("Invalid Movie Surcharge");
        }
    }

    for (int i = 0; i < m_Rooms.GetSize(); i++) {
        const CRoom& room = m_Rooms[i];

        if (room.GetCols() <= 0 || room.GetRows() <= 0) {
            throw std::logic_error("Invalid Room Dimensions");
        }

        for (int r = 0; r < room.GetRows(); r++) {
            for (int c = 0; c < room.GetCols(); c++) {
                if (room.GetSeat(r, c).IsBooked()) {
                    throw std::logic_error("Room Template Contains Booked Seat");
                }
            }
        }
    }
}

void CCinemaManager::ValidateShowtimes() const
{
    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        const CShowtime& cur = m_Showtimes[i];
        const CMovie* movie = FindMovieById(cur.GetMovieId());

        if (movie == nullptr) {
            throw std::logic_error("Referenced Movie Not Found");
        }

        const CRoom* room = FindRoomById(cur.GetRoomId());
        if (room == nullptr) {
            throw std::logic_error("Referenced Room Not Found");
        }

        if (cur.GetScheduledDuration() <= 0 ||
            cur.GetScheduledDuration() < movie->GetDuration())
        {
            throw std::logic_error("Invalid Scheduled Duration");
        }

        double price = cur.GetBasePrice();
        if (!std::isfinite(price) || price < 0.0) {
            throw std::logic_error("Invalid Showtime Base Price");
        }

        if (cur.GetRows() != room->GetRows() ||
            cur.GetCols() != room->GetCols())
        {
            throw std::logic_error("Showtime And Room Dimensions Not Match");
        }

        if (cur.GetEndMinutes() <= cur.GetStartMinutes()) {
            throw std::logic_error("Invalid Showtime Time Interval");
        }

        for (int j = i + 1; j < m_Showtimes.GetSize(); j++) {
            const CShowtime& other = m_Showtimes[j];

            if (cur.GetRoomId() != other.GetRoomId()) continue;

            if (cur.GetStartMinutes() < other.GetEndMinutes() &&
                other.GetStartMinutes() < cur.GetEndMinutes())
            {
                throw std::logic_error("Showtime Schedule Conflict");
            }
        }
    }
}

void CCinemaManager::ValidateTickets() const
{
    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        const CTicket* ticket = m_Tickets[i];

        const CCustomer* customer = FindCustomerById(ticket->GetCustomerId());
        if (customer == nullptr) {
            throw std::logic_error("Referenced Customer Not Found");
        }

        const CShowtime* showtime = FindShowtimeById(ticket->GetShowtimeId());
        if (showtime == nullptr) {
            throw std::logic_error("Referenced Showtime Not Found");
        }

        int row = ticket->GetRow();
        int col = ticket->GetCol();

        if (row < 0 || row >= showtime->GetRows() ||
            col < 0 || col >= showtime->GetCols())
        {
            throw std::logic_error("Invalid Ticket Seat Coordinates");
        }

        CSeat seat = showtime->GetSeat(row, col);

        CMyString type = ticket->GetType();
        if (type != "STANDARD" &&
            type != "VIP" &&
            type != "STUDENT")
        {
            throw std::logic_error("Invalid Ticket Type");
        }

        if ((type == "VIP") != seat.IsVIP()) {
            throw std::logic_error("Ticket Seat Type Not Mactch");
        }

        double basePrice = ticket->GetBasePrice();
        double glassesPrice = ticket->GetGlassesFee();
        double totalPrice = ticket->CalculatePrice();

        if (!std::isfinite(basePrice) || basePrice < 0.0 ||
            !std::isfinite(glassesPrice) || glassesPrice < 0.0 ||
            !std::isfinite(totalPrice) || totalPrice < 0.0)
        {
            throw std::logic_error("Invalid Ticket Price");
        }

        const CMovie* movie = FindMovieById(showtime->GetMovieId());

        if (movie == nullptr) {
            throw std::logic_error("Referenced Movie Not Found");
        }

        if (basePrice != showtime->GetBasePrice()) {
            throw std::logic_error("Ticket Base Price Not Match Showtime");
        }

        if (glassesPrice != movie->GetSurcharge()) {
            throw std::logic_error("Ticket Glasses Fee Not Match Movie");
        }

        if (ticket->IsCancelled()) continue;

        if (!seat.IsBooked()) {
            throw std::logic_error("Active Ticket Has Unbooked Seat");
        }

        for (int j = 0; j < i; j++) {
            const CTicket* other = m_Tickets[j];

            if (other->IsCancelled()) continue;

            if (ticket->GetShowtimeId() == other->GetShowtimeId() &&
                ticket->GetRow() == other->GetRow() &&
                ticket->GetCol() == other->GetCol())
            {
                throw std::logic_error("Duplicate Active Ticket For Seat");
            }
        }
    }
}

void CCinemaManager::ValidateSeatConsistency() const
{
    // N(ActiveTickets) = N(BookedSeats)

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        const CShowtime& showtime = m_Showtimes[i];
        int activeCnt = 0;

        for (int j = 0; j < m_Tickets.GetSize(); j++) {
            const CTicket* ticket = m_Tickets[j];

            if (!ticket->IsCancelled() &&
                ticket->GetShowtimeId() == showtime.GetId())
            {
                activeCnt++;
            }
        }

        if (activeCnt != showtime.GetBookedSeatCount()) {
            throw std::logic_error("Booked Seat Count Not Match");
        }
    }
}

void CCinemaManager::ValidateLoyaltyPoints() const
{
    // Do Points(cur) = Points(initial) + 10*N(ActiveTickets)
    // => Points(cur) >= 10*N(ActiveTickets)

    for (int i = 0; i < m_Customers.GetSize(); i++) {
        const CCustomer& customer = m_Customers[i];
        long long activeCnt = 0;

        for (int j = 0; j < m_Tickets.GetSize(); j++) {
            const CTicket* ticket = m_Tickets[j];
            if (!ticket->IsCancelled() &&
                ticket->GetCustomerId() == customer.GetId())
            {
                activeCnt++;
            }
        }

        long long requiredPoints = activeCnt * POINTS_PER_TICKET;

        if (customer.GetPoints() < requiredPoints) {
            throw std::logic_error("Inconsistent Customer Loyalty Points");
        }
    }
}

void CCinemaManager::SaveCustomers(const fs::path& folder) const
{
    SaveRecords(folder / "customers.txt", m_Customers);
}

void CCinemaManager::SaveStaffs(const fs::path& folder) const
{
    SaveRecords(folder / "staffs.txt", m_Staffs);
}

void CCinemaManager::SaveMovies(const fs::path& folder) const
{
    SaveRecords(folder / "movies.txt", m_Movies);
}

void CCinemaManager::SaveRooms(const fs::path& folder) const
{
    SaveRecords(folder / "rooms.txt", m_Rooms);
}

void CCinemaManager::SaveShowtimes(const fs::path& folder) const
{
    SaveRecords(folder / "showtimes.txt", m_Showtimes);
}

void CCinemaManager::SaveTickets(const fs::path& folder) const
{
    SaveRecords(folder / "tickets.txt", m_Tickets);
}

void CCinemaManager::LoadCustomers()
{
    LoadRecords("data/customers.txt", m_Customers);
}

void CCinemaManager::LoadStaffs()
{
    LoadRecords("data/staffs.txt", m_Staffs);
}

void CCinemaManager::LoadMovies()
{
    LoadRecords("data/movies.txt", m_Movies, CreateMovieFromString);
}

void CCinemaManager::LoadRooms()
{
    LoadRecords("data/rooms.txt", m_Rooms);
}

void CCinemaManager::LoadShowtimes()
{
    LoadRecords("data/showtimes.txt", m_Showtimes);
}

void CCinemaManager::LoadTickets()
{
    LoadRecords("data/tickets.txt", m_Tickets, CreateTicketFromFileString);
}

void CCinemaManager::Swap(CCinemaManager& other) noexcept
{
    m_Customers.Swap(other.m_Customers);
    m_Staffs.Swap(other.m_Staffs);
    m_Movies.Swap(other.m_Movies);
    m_Rooms.Swap(other.m_Rooms);
    m_Showtimes.Swap(other.m_Showtimes);
    m_Tickets.Swap(other.m_Tickets);
}

CCinemaManager::~CCinemaManager()
{
	ClearMovies(m_Movies);
	ClearTickets(m_Tickets);
}

int CCinemaManager::GetCustomerCount() const
{
    return m_Customers.GetSize();
}

int CCinemaManager::GetStaffCount() const
{
    return m_Staffs.GetSize();
}

int CCinemaManager::GetMovieCount() const
{
    return m_Movies.GetSize();
}

int CCinemaManager::GetRoomCount() const
{
    return m_Rooms.GetSize();
}

int CCinemaManager::GetShowtimeCount() const
{
    return m_Showtimes.GetSize();
}

int CCinemaManager::GetTicketCount() const
{
    return m_Tickets.GetSize();
}

int CCinemaManager::FindCustomerIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Customers.GetSize(); i++) {
        if (m_Customers[i].GetId() == key) return i;
    }

    return -1;
}

const CCustomer* CCinemaManager::FindCustomerById(const CMyString& id) const
{
    int idx = FindCustomerIndexById(id);

    if (idx == -1) return nullptr;

    return &m_Customers[idx];
}

int CCinemaManager::FindStaffIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Staffs.GetSize(); i++) {
        if (m_Staffs[i].GetStaffId() == key) return i;
    }

    return -1;
}

const CStaff* CCinemaManager::FindStaffById(const CMyString& id) const
{
    int idx = FindStaffIndexById(id);

    if (idx == -1) return nullptr;

    return &m_Staffs[idx];
}

int CCinemaManager::FindMovieIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Movies.GetSize(); i++) {
        if (m_Movies[i] != nullptr && m_Movies[i]->GetId() == key) {
            return i;
        }
    }

    return -1;
}

const CMovie* CCinemaManager::FindMovieById(const CMyString& id) const
{
    int idx = FindMovieIndexById(id);

    if (idx == -1) return nullptr;

    return m_Movies[idx];
}

int CCinemaManager::FindRoomIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Rooms.GetSize(); i++) {
        if (m_Rooms[i].GetRoomId() == key) return i;
    }

    return -1;
}

const CRoom* CCinemaManager::FindRoomById(const CMyString& id) const
{
    int idx = FindRoomIndexById(id);

    if (idx == -1) return nullptr;

    return &m_Rooms[idx];
}

int CCinemaManager::FindShowtimeIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        if (m_Showtimes[i].GetId() == key) return i;
    }

    return -1;
}

const CShowtime* CCinemaManager::FindShowtimeById(const CMyString& id) const
{
    int idx = FindShowtimeIndexById(id);

    if (idx == -1) return nullptr;

    return &m_Showtimes[idx];
}

int CCinemaManager::FindTicketIndexById(const CMyString& id) const
{
    CMyString key = id.Trim().ToUpper();

    if (key.Length() == 0) return -1;

    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        if (m_Tickets[i] != nullptr && m_Tickets[i]->GetId() == key) {
            return i;
        }
    }

    return -1;
}

const CTicket* CCinemaManager::FindTicketById(const CMyString& id) const
{
    int idx = FindTicketIndexById(id);

    if (idx == -1) return nullptr;

    return m_Tickets[idx];
}

void CCinemaManager::AddCustomer(const CCustomer& customer)
{
    if (customer.GetId().Length() == 0) {
        throw std::invalid_argument("Customer Has Not Been Initialized");
    }

    if (FindCustomerIndexById(customer.GetId()) != -1) {
        throw std::invalid_argument("Customer ID Already Exists");
    }

    CCustomer tmp(customer.GetId(), customer.GetFullName(), customer.GetPhone(), customer.GetPoints());

    m_Customers.PushBack(tmp);
}

void CCinemaManager::RemoveCustomer(const CMyString& id)
{
    //Chi xoa khi customer chua mua ticket
    //Do ticket co luu customerID de truy xuat lich su giao dich

    int idx = FindCustomerIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Customer Not Found");
    }

    if (HasCustomerTickets(m_Customers[idx].GetId())) {
        throw std::logic_error("Cannot Remove Customer With Existing Tickets");
    }

    CMyArray<CCustomer> tmp(m_Customers);
    tmp.RemoveAt(idx);
    m_Customers = tmp;
}

void CCinemaManager::UpdateCustomer(const CMyString& id, const CMyString& fullName, const CMyString& phone)
{
    // ko dung ham Mutable do change 2 attribute, cai sau bi loi nma cai trc da change roi

    int idx = FindCustomerIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Customer Not Found");
    }

    CMyArray<CCustomer> tmp(m_Customers);

    tmp[idx].SetFullName(fullName);
    tmp[idx].SetPhone(phone);

    m_Customers = tmp;
}

void CCinemaManager::PrintAllCustomers() const
{
    if (m_Customers.IsEmpty()) {
        std::cout << "No Customers Found.\n";
        return;
    }

    std::cout << "\n===== CUSTOMER LIST =====\n\n";

    for (int i = 0; i < m_Customers.GetSize(); i++) {
        m_Customers[i].PrintInfo();
        std::cout << "--------------------\n\n";
    }
}

void CCinemaManager::AddStaff(const CStaff& staff)
{
    if (staff.GetStaffId().Length() == 0) {
        throw std::invalid_argument("Staff Has Not Been Initialized");
    }

    if (FindStaffIndexById(staff.GetStaffId()) != -1) {
        throw std::invalid_argument("Staff ID Already Exists");
    }

    CStaff tmp(
        staff.GetStaffId(),
        staff.GetFullName(),
        staff.GetPhone(),
        staff.GetShift()
    );

    m_Staffs.PushBack(tmp);
}

void CCinemaManager::RemoveStaff(const CMyString& id)
{
    int idx = FindStaffIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Staff Not Found");
    }

    CMyArray<CStaff> tmp(m_Staffs);
    tmp.RemoveAt(idx);
    m_Staffs = tmp;
}

void CCinemaManager::UpdateStaff(const CMyString& id, const CMyString& fullName, const CMyString& phone)
{
    int idx = FindStaffIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Staff Not Found");
    }

    CMyArray<CStaff> tmp(m_Staffs);

    tmp[idx].SetFullName(fullName);
    tmp[idx].SetPhone(phone);
    
    m_Staffs = tmp;
}

void CCinemaManager::UpdateStaffShift(const CMyString& id, Shift shift)
{
    CStaff* pStaff = FindStaffMutableById(id);

    if (pStaff == nullptr) {
        throw std::invalid_argument("Staff Not Found");
    }

    pStaff->SetShift(shift);
}

void CCinemaManager::PrintAllStaffs() const
{
    if (m_Staffs.IsEmpty()) {
        std::cout << "No Staff Found.\n";
        return;
    }

    std::cout << "\n===== STAFF LIST =====\n\n";

    for (int i = 0; i < m_Staffs.GetSize(); i++) {

        m_Staffs[i].PrintInfo();
        std::cout << "--------------------\n\n";
    }
}

void CCinemaManager::AddMovie(const CMyString& data)
{
    CMovie* pMovie = CreateMovieFromString(data);
    
    try {
        if (FindMovieIndexById(pMovie->GetId()) != -1) {
            throw std::invalid_argument("Movie ID Already Exists");
        }

        m_Movies.PushBack(pMovie);
    }
    catch (...) {
        delete pMovie;
        throw;
    }
}

void CCinemaManager::RemoveMovie(const CMyString& id)
{
    int idx = FindMovieIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Movie Not Found");
    }

    if (HasMovieShowtimes(m_Movies[idx]->GetId())) {
        throw std::logic_error("Cannot Remove Movie With Existing Showtimes");
    }

    CMovie* pMovie = m_Movies[idx];
    m_Movies.RemoveAt(idx);
    delete pMovie;
}

void CCinemaManager::UpdateMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration)
{
    int idx = FindMovieIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Movie Not Found");
    }

    CMovie* oldMovie = m_Movies[idx];
    CMovie* newMovie = CreateMovieFromString(oldMovie->ToFileString());

    try {
        newMovie->SetTitle(title);
        newMovie->SetGenre(genre);
        newMovie->SetDuration(duration);

        for (int i = 0; i < m_Showtimes.GetSize(); i++) {
            if (m_Showtimes[i].GetMovieId() == newMovie->GetId() &&
                m_Showtimes[i].GetScheduledDuration() < newMovie->GetDuration())
            {
                throw std::logic_error("Movie Duration Exceeds Scheduled Duration");
            }
        }
    }
    catch (...) {
        delete newMovie;
        throw;
    }

    m_Movies[idx] = newMovie;
    delete oldMovie;
}

void CCinemaManager::PrintAllMovies() const
{
    if (m_Movies.IsEmpty()) {
        std::cout << "No Movies Found";
        return;
    }

    std::cout << "\n===== MOVIE LIST =====\n\n";
    for (int i = 0; i < m_Movies.GetSize(); i++) {
        m_Movies[i]->PrintInfo();
        std::cout << "--------------------\n\n";
    }
}

void CCinemaManager::SearchMoviesByTitle(const CMyString& keyword) const
{
    CMyString key = keyword.Trim().ToUpper();

    if (key.Length() == 0 || key.HasEmbeddedNull()) {
        throw std::invalid_argument("Invalid Keyword");
    }

    bool found = false;
    for (int i = 0; i < m_Movies.GetSize(); i++) {
        const CMovie* movie = m_Movies[i];
        if (movie->GetTitle().ToUpper().Find(key) != -1) {
            movie->PrintInfo();
            std::cout << "--------------------\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No Matching Movies Found.\n";
    }
}

void CCinemaManager::AddRoom(const CRoom& room)
{
    if (room.GetRoomId().Length() == 0) {
        throw std::invalid_argument("Room Has Not Been Initialized");
    }

    if (FindRoomIndexById(room.GetRoomId()) != -1)  {
        throw std::invalid_argument("Room ID Already Existed");
    }

    m_Rooms.PushBack(room);
}

void CCinemaManager::RemoveRoom(const CMyString& id)
{
    int idx = FindRoomIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Room Not Found");
    }

    if (HasRoomShowtimes(m_Rooms[idx].GetRoomId())) {
        throw std::logic_error("Cannot Remove Room With Existing Showtimes");
    }

    CMyArray<CRoom> tmp(m_Rooms);
    tmp.RemoveAt(idx);
    m_Rooms = tmp;
}

void CCinemaManager::SetRoomVIPSeat(const CMyString& id, int row, int col, bool isVIP)
{
    CRoom* pRoom = FindRoomMutableById(id);

    if (pRoom == nullptr) {
        throw std::invalid_argument("Room Not Found");
    }

    pRoom->SetVIPSeat(row, col, isVIP);
}

void CCinemaManager::PrintAllRooms() const
{
    if (m_Rooms.IsEmpty()) {
        std::cout << "No Rooms Found.\n";
        return;
    }

    std::cout << "\n===== ROOM LIST =====\n\n";

    for (int i = 0; i < m_Rooms.GetSize(); i++) {
        m_Rooms[i].PrintInfo();
        std::cout << "--------------------\n\n";
    }
}

void CCinemaManager::AddShowtime(const CMyString& id, const CMyString& movieId, const CMyString& roomId, const CMyString& date, const CMyString& startTime, int scheduledDuration, double basePrice)
{
    if (FindShowtimeIndexById(id) != -1) {
        throw std::invalid_argument("Showtime ID Already Exists");
    }

    const CMovie* pMovie = FindMovieById(movieId);
    if (pMovie == nullptr) {
        throw std::invalid_argument("Movie Not Found");
    }

    const CRoom* pRoom = FindRoomById(roomId);
    if (pRoom == nullptr) {
        throw std::invalid_argument("Room Not Found");
    }

    if (scheduledDuration < pMovie->GetDuration()) {
        throw std::invalid_argument("Scheduled Duration Is Too Short");
    }

    CShowtime tmp(
        id,
        pMovie->GetId(),
        *pRoom,
        date,
        startTime,
        scheduledDuration,
        basePrice
    );

    if (HasShowtimeConflict(tmp)) {
        throw std::logic_error("Showtime Conflict");
    }

    m_Showtimes.PushBack(tmp);
}

void CCinemaManager::RemoveShowtime(const CMyString& id)
{
    int idx = FindShowtimeIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Showtime Not Found");
    }

    if (HasShowtimeTickets(m_Showtimes[idx].GetId())) {
        throw std::logic_error("Cannot Remove Showtime With Existing Tickets");
    }

    if (m_Showtimes[idx].GetBookedSeatCount() > 0) {
        throw std::logic_error("Cannot Remove Showtime With Booked Seat");
    }

    CMyArray<CShowtime> tmp(m_Showtimes);
    tmp.RemoveAt(idx);
    m_Showtimes = tmp;
}

void CCinemaManager::UpdateShowtime(const CMyString& id, const CMyString& movieId, const CMyString& roomId, const CMyString& date, const CMyString& startTime, int scheduledDuration, double basePrice)
{
    int idx = FindShowtimeIndexById(id);

    if (idx == -1) {
        throw std::invalid_argument("Showtime Not Found");
    }

    const CShowtime& cur = m_Showtimes[idx];

    if (HasShowtimeTickets(cur.GetId()) || cur.GetBookedSeatCount() > 0) {
        throw std::logic_error("Cannot Update Showtime With Ticket History Or Booked Seat");
    }

    const CMovie* movie = FindMovieById(movieId);
    const CRoom* room = FindRoomById(roomId);

    if (movie == nullptr) {
        throw std::invalid_argument("Movie Not Found");
    }

    if (room == nullptr) {
        throw std::invalid_argument("Room Not Found");
    }

    if (scheduledDuration < movie->GetDuration()) {
        throw std::invalid_argument("Scheduled Duration Is Too Short");
    }

    CShowtime replace(cur.GetId(), movie->GetId(), *room, date, startTime, scheduledDuration, basePrice);

    if (HasShowtimeConflict(replace, idx)) {
        throw std::logic_error("Showtime Conflict");
    }

    CMyArray<CShowtime> tmp(m_Showtimes);
    tmp[idx] = replace;
    m_Showtimes.Swap(tmp);
}

void CCinemaManager::PrintAllShowtimes() const
{
    if (m_Showtimes.IsEmpty()) {
        std::cout << "No Showtimes Found.\n";
        return;
    }

    std::cout << "\n===== SHOWTIME LIST =====\n\n";
    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        m_Showtimes[i].PrintInfo();
        std::cout << "--------------------\n\n";
    }
}

bool CCinemaManager::PrintAvailableShowtimesByMovie(const CMyString& movieId)
{
    const CMovie* movie = FindMovieById(movieId);

    if (movie == nullptr) {
        throw std::invalid_argument("Movie Not Found");
    }

    bool found = false;

    std::cout << "\n===== AVAILABLE SHOWTIMES =====\n\n";

    std::cout << "Movie: " << movie->GetTitle() << '\n';
    std::cout << "Duration: " << movie->GetDuration() << '\n';
    std::cout << "Format: " << movie->GetFormat() << "\n\n";

    for (int i = 0; i < m_Showtimes.GetSize(); i++) {
        const CShowtime& showtime = m_Showtimes[i];

        if (showtime.GetMovieId() != movie->GetId() || showtime.IsFull()) {
            continue;
        }

        std::cout << "------------------------------\n";
        std::cout << "Showtime ID: " << showtime.GetId() << '\n';
        std::cout << "Date: " << showtime.GetDate() << '\n';
        std::cout << "Start Time: " << showtime.GetStartTime() << '\n';
        std::cout << "Room: " << showtime.GetRoomId() << '\n';
        std::cout << "Available Seats: " << showtime.GetAvailableSeatCount() << '\n';

        std::cout << "Base Price: ";
        PrintUSD(std::cout, showtime.GetBasePrice());

        found = true;
    }

    if (!found) {
        std::cout << "No Available Showtimes Found.\n";
    }

    return found;
}

void CCinemaManager::PrintShowtimeSeatMap(const CMyString& id) const
{
    const CShowtime* pShowtime = FindShowtimeById(id);

    if (pShowtime == nullptr) {
        throw std::invalid_argument("Showtime Not Found");
    }

    std::cout << '\n';
    pShowtime->PrintSeatMap();
}

const CTicket* CCinemaManager::BookTicket(const CMyString& ticketId, const CMyString& customerId, const CMyString& showTimeId, int row, int col, const CMyString& type, double VIPFee, bool studentVerified)
{
    if (FindTicketIndexById(ticketId) != -1) {
        throw std::invalid_argument("Ticket ID Already Exists");
    }

    CCustomer* pCustomer = FindCustomerMutableById(customerId);

    if (pCustomer == nullptr) {
        throw std::invalid_argument("Customer Not Found");
    }

    CShowtime* pShowtime = FindShowtimeMutableById(showTimeId);

    if (pShowtime == nullptr) {
        throw std::invalid_argument("Showtime Not Found");
    }

    CSeat seat = pShowtime->GetSeat(row, col);

    if (seat.IsBooked()) {
        throw std::logic_error("Seat Already Booked");
    }

    CMyString ticketType = type.Trim().ToUpper();

    if (ticketType != "STANDARD" && ticketType != "VIP" && ticketType != "STUDENT") {
        throw std::invalid_argument("Invalid Ticket Type");
    }

    if (ticketType == "VIP" && !seat.IsVIP()) {
        throw std::logic_error("VIP Ticket Requires VIP Seat");
    }

    if (ticketType != "VIP" && seat.IsVIP()) {
        throw std::logic_error("Standard or Student Ticket Requires Standard Seat");
    }

    if (ticketType == "STUDENT" && !studentVerified) {
        throw std::logic_error("Student Verification Required");
    }

    if (ticketType != "VIP" && VIPFee != 0.0) {
        throw std::invalid_argument("VIP Fee Is Only Allowed For VIP Tickets");
    }

    const CMovie* pMovie = FindMovieById(pShowtime->GetMovieId());

    if (pMovie == nullptr) {
        throw std::logic_error("Referenced Movie Not Found");
    }

    double basePrice = pShowtime->GetBasePrice();
    double glassesFee = pMovie->GetSurcharge();

    CTicket* pTicket = nullptr;

    if (ticketType == "STANDARD") {

        pTicket = new CStandardTicket(
            ticketId,
            pCustomer->GetId(),
            pShowtime->GetId(),
            row,
            col,
            basePrice,
            glassesFee
        );
    }
    else if (ticketType == "VIP") {

        pTicket = new CVIPTicket(
            ticketId,
            pCustomer->GetId(),
            pShowtime->GetId(),
            row,
            col,
            basePrice,
            glassesFee,
            VIPFee
        );
    }
    else {

        pTicket = new CStudentTicket(
            ticketId,
            pCustomer->GetId(),
            pShowtime->GetId(),
            row,
            col,
            basePrice,
            glassesFee
        );
    }

    bool seatBooked = false;
    bool ticketAdded = false;

    try {
        double totalPrice = pTicket->CalculatePrice();

        if (!std::isfinite(totalPrice) || totalPrice < 0) {
            throw std::logic_error("Invalid Total Ticket Price");
        }

        pShowtime->BookSeat(row, col);
        seatBooked = true;

        m_Tickets.PushBack(pTicket);
        ticketAdded = true;

        pCustomer->AddPoints(POINTS_PER_TICKET);
    }
    catch (...) {
        if (ticketAdded) {
            m_Tickets.PopBack();
        }

        if (seatBooked) {
            pShowtime->CancelBooking(row, col);
        }

        delete pTicket;
        throw;
    }

    return pTicket;
}

void CCinemaManager::CancelTicket(const CMyString& ticketId)
{
    CTicket* pTicket = FindTicketMutableById(ticketId);

    if (pTicket == nullptr) {
        throw std::invalid_argument("Ticket Not Found");
    }

    if (pTicket->IsCancelled()) {
        throw std::logic_error("Ticket Already Cancelled");
    }

    CCustomer* pCustomer = FindCustomerMutableById(pTicket->GetCustomerId());

    if (pCustomer == nullptr) {
        throw std::logic_error("Referenced Customer Not Found");
    }

    CShowtime* pShowtime = FindShowtimeMutableById(pTicket->GetShowtimeId());

    if (pShowtime == nullptr) {
        throw std::logic_error("Referenced Showtime Not Found");
    }

    int row = pTicket->GetRow();
    int col = pTicket->GetCol();
    CSeat seat = pShowtime->GetSeat(row, col);

    if (!seat.IsBooked()) {
        throw std::logic_error("Ticket Seat Is Not Booked");
    }

    if (pCustomer->GetPoints() < POINTS_PER_TICKET) {
        throw std::logic_error("Insufficient Loyalty Points");
    }

    bool seatReleased = false;
    bool pointsRemoved = false;

    try {
        pShowtime->CancelBooking(row, col);
        seatReleased = true;

        pCustomer->RemovePoints(POINTS_PER_TICKET);
        pointsRemoved = true;

        pTicket->Cancel();
    }
    catch (...) {
        if (pointsRemoved) {
            pCustomer->AddPoints(POINTS_PER_TICKET);
        }

        if (seatReleased) {
            pShowtime->BookSeat(row, col);
        }

        throw;
    }
}

void CCinemaManager::PrintTicket(const CTicket& ticket, bool isPreview) const
{
    const CCustomer* customer = FindCustomerById(ticket.GetCustomerId());
    const CShowtime* showtime = FindShowtimeById(ticket.GetShowtimeId());

    if (customer == nullptr || showtime == nullptr) {
        throw std::logic_error("Invalid Ticket Information");
    }

    const CMovie* movie = FindMovieById(showtime->GetMovieId());

    if (movie == nullptr) {
        throw std::logic_error("Movie Not Found");
    }

    std::cout << "Ticket ID: " << ticket.GetId() << '\n';

    std::cout << "Customer : " << customer->GetFullName()
        << " (" << customer->GetId() << ")\n";

    std::cout << "Movie    : " << movie->GetTitle()
        << " (" << movie->GetFormat() << ")\n";

    std::cout << "Date     : " << showtime->GetDate() << '\n';
    std::cout << "Time     : " << showtime->GetStartTime() << '\n';
    std::cout << "Room     : " << showtime->GetRoomId() << '\n';
    std::cout << "Seat     : " << ticket.GetSeatLabel() << '\n';
    std::cout << "Type     : " << ticket.GetType() << '\n';

    std::cout << "Price    : ";
    PrintUSD(std::cout, ticket.CalculatePrice());

    std::cout << "Status   : ";

    if (isPreview) {
        std::cout << "Pending Confirmation\n";
    }
    else {
        std::cout << (ticket.IsCancelled() ? "Cancelled" : "Active") << '\n';
    }
}

void CCinemaManager::PrintAllTickets() const
{
    if (m_Tickets.IsEmpty()) {
        std::cout << "No Tickets Found.\n";
        return;
    }

    std::cout << "\n===== TICKET LIST =====\n\n";
    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        PrintTicket(*m_Tickets[i]);
        std::cout << "--------------------\n\n";
    }
}

int CCinemaManager::GetActiveTicketCount() const
{
    int cnt = 0;
    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        if (!m_Tickets[i]->IsCancelled()) cnt++;
    }
    return cnt;
}

int CCinemaManager::GetCancelledTicketCount() const
{
    return GetTicketCount() - GetActiveTicketCount();
}

double CCinemaManager::CalculateTotalRevenue() const
{
    double revenue = 0.0;
    
    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        const CTicket* pTicket = m_Tickets[i];
        
        if (pTicket->IsCancelled()) continue;

        revenue = AddRevenue(revenue, pTicket->CalculatePrice());
    }

    return revenue;
}

double CCinemaManager::CalculateCancelledRevenue() const
{
    double revenue = 0.0;

    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        const CTicket* pTicket = m_Tickets[i];

        if (!pTicket->IsCancelled()) continue;

        revenue = AddRevenue(revenue, pTicket->CalculatePrice());
    }

    return revenue;
}

double CCinemaManager::CalculateShowtimeRevenue(const CMyString& showtimeId) const
{
    const CShowtime* pShowtime = FindShowtimeById(showtimeId);

    if (pShowtime == nullptr) {
        throw std::invalid_argument("Showtime Not Found");
    }

    double revenue = 0.0;

    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        const CTicket* pTicket = m_Tickets[i];

        if (!pTicket->IsCancelled() &&
            pTicket->GetShowtimeId() == pShowtime->GetId())
        {
            revenue = AddRevenue(revenue, pTicket->CalculatePrice());
        }
    }

    return revenue;
}

double CCinemaManager::CalculateMovieRevenue(const CMyString& movieId) const
{
    const CMovie* pMovie = FindMovieById(movieId);

    if (pMovie == nullptr) {
        throw std::invalid_argument("Movie Not Found");
    }

    double revenue = 0.0;
    
    for (int i = 0; i < m_Tickets.GetSize(); i++) {
        const CTicket* pTicket = m_Tickets[i];

        if (pTicket->IsCancelled()) continue;

        const CShowtime* pShowtime = FindShowtimeById(pTicket->GetShowtimeId());

        if (pShowtime == nullptr) {
            throw std::logic_error("Referenced Showtime Not Found");
        }

        if (pShowtime->GetMovieId() == pMovie->GetId()) {
            revenue = AddRevenue(revenue, pTicket->CalculatePrice());
        }
    }

    return revenue;
}

void CCinemaManager::PrintRevenueReport() const
{
    int totalTickets = GetTicketCount();
    int activeTickets = GetActiveTicketCount();
    int cancelledTickets = totalTickets - activeTickets;
    
    double netRevenue = CalculateTotalRevenue();
    double cancelledRevenue = CalculateCancelledRevenue();
    double grossRevenue = AddRevenue(netRevenue, cancelledRevenue);

    std::cout << "\n===== REVENUE REPORT =====\n\n";
    std::cout << "Total Tickets: " << totalTickets << '\n';
    std::cout << "Active Tickets: " << activeTickets << '\n';
    std::cout << "Cancelled Tickets: " << cancelledTickets << "\n\n";

    std::cout << "Gross Revenue: ";
    PrintUSD(std::cout, grossRevenue);

    std::cout << "Cancelled Revenue: ";
    PrintUSD(std::cout, cancelledRevenue);

    std::cout << "Net Revenue: ";
    PrintUSD(std::cout, netRevenue);
}

void CCinemaManager::SortCustomersByPoints()
{
    if (m_Customers.GetSize() <= 1) return;

    CMyArray<CCustomer> tmp(m_Customers);
    tmp.Sort(CompareCustomersByPoints);
    m_Customers = tmp;
}

void CCinemaManager::SortMoviesByTitle()
{
    if (m_Movies.GetSize() <= 1) return;

    CMyArray<CMovie*> tmp(m_Movies);
    tmp.Sort(CompareMoviesByTitle);
    m_Movies = tmp;
}

void CCinemaManager::SortShowtimesByStartTime()
{
    if (m_Showtimes.GetSize() <= 1) return;

    CMyArray<CShowtime> tmp(m_Showtimes);
    tmp.Sort(CompareShowtimesByStartTime);
    m_Showtimes = tmp;
}

void CCinemaManager::ValidateConsistency() const
{
    ValidateOwnerShip();
    ValidateUniqueId();
    ValidateMasterData();
    ValidateShowtimes();
    ValidateTickets();
    ValidateSeatConsistency();
    ValidateLoyaltyPoints();
}

void CCinemaManager::SaveAll() const
{
    ValidateConsistency();

    const fs::path mainPath = "data";
    const fs::path tempPath = "data_tmp";
    const fs::path backupPath = "data_backup";

    if (fs::exists(tempPath) || fs::exists(backupPath)) {
        throw std::runtime_error("Unresolved File Transaction");
    }

    if (fs::exists(mainPath) && !fs::is_directory(mainPath)) {
        throw std::runtime_error("Invalid Data Directory");
    }

    bool backedUp = false;

    if (!fs::create_directory(tempPath)) {
        throw std::runtime_error("Cannot Create Temporary Directory");
    }

    try {
        SaveCustomers(tempPath);
        SaveStaffs(tempPath);
        SaveMovies(tempPath);
        SaveRooms(tempPath);
        SaveShowtimes(tempPath);
        SaveTickets(tempPath);

        if (fs::exists(mainPath)) {
            fs::rename(mainPath, backupPath);
            backedUp = true;
        }

        fs::rename(tempPath, mainPath);
    }
    catch (...) {
        std::error_code ec;

        if (backedUp) {
            fs::rename(backupPath, mainPath, ec);

            if (ec) {
                throw std::runtime_error("Rollback Failed");
            }
        }

        fs::remove_all(tempPath, ec);

        if (ec) {
            throw std::runtime_error("Temporary Cleanup Failed");
        }

        throw;
    }

    if (backedUp) {
        std::error_code ec;

        fs::remove_all(backupPath, ec);

        if (ec) {
            std::cerr << "Warning: Backup Cleanup Failed\n";
        }
    }
}

void CCinemaManager::LoadAll()
{
    if (fs::exists("data_tmp") || fs::exists("data_backup")) {
        throw std::runtime_error("Unresolved File Transaction");
    }

    if (!fs::is_directory("data")) {
        throw std::runtime_error("No Saved Data Found");
    }

    CCinemaManager tmp;

    tmp.LoadCustomers();
    tmp.LoadStaffs();
    tmp.LoadMovies();
    tmp.LoadRooms();
    tmp.LoadShowtimes();
    tmp.LoadTickets();

    tmp.ValidateConsistency();

    Swap(tmp);
}






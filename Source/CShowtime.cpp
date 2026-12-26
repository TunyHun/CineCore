#include "CShowtime.h"
#include "DateTimeUtils.h"
#include "SeatMapUtils.h"
#include "CMyArray.h"
#include "MoneyUtils.h"

#include <iostream>
#include <stdexcept>
#include <cmath>

using namespace std;

CMyString CShowtime::NormalizeId(const CMyString& id)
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

void CShowtime::SetId(const CMyString& id)
{
	m_Id = NormalizeId(id);
}


void CShowtime::SetMovieId(const CMyString& movieId)
{
	m_MovieId = NormalizeId(movieId);
}


void CShowtime::SetRoomId(const CMyString& roomId)
{
	m_RoomId = NormalizeId(roomId);
}

void CShowtime::SetDate(const CMyString& date)
{
	if (!IsValidDate(date)) {
		throw std::invalid_argument("Invalid Showtime Date");
	}

	m_Date = date;
}

void CShowtime::SetStartTime(const CMyString& startTime)
{
	if (!IsValidTime(startTime)) {
		throw std::invalid_argument("Invalid Showtime Start Time");
	}

	m_StartTime = startTime;
}

void CShowtime::SetScheduledDuration(int duration)
{
	if (duration <= 0) {
		throw std::invalid_argument("Invalid Scheduled Duration");
	}

	m_ScheduledDuration = duration;
}

void CShowtime::SetBasePrice(double basePrice)
{
	if (!std::isfinite(basePrice) || basePrice < 0) {
		throw std::invalid_argument("Invalid Base Price");
	}

	m_BasePrice = basePrice;
}

CShowtime::CShowtime()
	: m_ScheduledDuration(0), m_BasePrice(0.0), m_SeatGrid(1, 1)
{
}

CShowtime::CShowtime(const CMyString& id, const CMyString& movieId, const CRoom& room, const CMyString& date, const CMyString& startTime, int scheduledDuration, double basePrice)
	: m_ScheduledDuration(0), m_BasePrice(0.0), m_SeatGrid(room.GetSeatGrid())
{
	SetId(id);
	SetMovieId(movieId);
	SetRoomId(room.GetRoomId());

	SetDate(date);
	SetStartTime(startTime);

	SetScheduledDuration(scheduledDuration);
	SetBasePrice(basePrice);
}

const CMyString& CShowtime::GetId() const
{
	return m_Id;
}

const CMyString& CShowtime::GetMovieId() const
{
	return m_MovieId;
}

const CMyString& CShowtime::GetRoomId() const
{
	return m_RoomId;
}

const CMyString& CShowtime::GetDate() const
{
	return m_Date;
}

const CMyString& CShowtime::GetStartTime() const
{
	return m_StartTime;
}

int CShowtime::GetScheduledDuration() const
{
	return m_ScheduledDuration;
}

double CShowtime::GetBasePrice() const
{
	return m_BasePrice;
}

int CShowtime::GetRows() const{
	return m_SeatGrid.GetRows();
}

int CShowtime::GetCols() const {
	return m_SeatGrid.GetCols();
}

CSeat CShowtime::GetSeat(int row, int col) const
{
	return m_SeatGrid.GetAt(row, col);
}

const CMyMatrix<CSeat>& CShowtime::GetSeatGrid() const
{
	return m_SeatGrid;
}

long long CShowtime::GetStartMinutes() const
{
	return DateTimeToMinutes(m_Date, m_StartTime);
}

long long CShowtime::GetEndMinutes() const
{
	return GetStartMinutes() + m_ScheduledDuration;
}

bool CShowtime::IsSeatAvailable(int row, int col) const
{
	if (m_Id.Length() == 0) {
		throw std::logic_error("Showtime Has Not Been Initialized");
	}

	return !GetSeat(row, col).IsBooked();
}

void CShowtime::BookSeat(int row, int col)
{
	if (m_Id.Length() == 0) {
		throw std::logic_error("Showtime Has Not Been Initialized");
	}

	CSeat seat = GetSeat(row, col);
	seat.Book();
	m_SeatGrid.SetAt(row, col, seat);
}

void CShowtime::CancelBooking(int row, int col)
{
	if (m_Id.Length() == 0) {
		throw std::logic_error("Showtime Has Not Been Initialized");
	}

	CSeat seat = GetSeat(row, col);
	seat.CancelBook();
	m_SeatGrid.SetAt(row, col, seat);
}

int CShowtime::GetTotalSeats() const {
	return GetRows() * GetCols();
}

int CShowtime::GetBookedSeatCount() const
{
	int cnt = 0;
	
	for (int i = 0; i < GetRows(); i++) {
		for (int j = 0; j < GetCols(); j++) {
			if (GetSeat(i, j).IsBooked()) cnt++;
		}
	}

	return cnt;
}

int CShowtime::GetAvailableSeatCount() const
{
	return GetTotalSeats() - GetBookedSeatCount();
}

bool CShowtime::IsFull() const
{
	return GetAvailableSeatCount() == 0;
}

void CShowtime::PrintSeatMap() const {
	PrintSeatGrid(m_SeatGrid);
}

void CShowtime::PrintInfo() const
{
	cout << "Showtime ID: " << m_Id << '\n';
	cout << "Movie ID: " << m_MovieId << '\n';
	cout << "Room ID: " << m_RoomId << '\n';
	cout << "Date: " << m_Date << '\n';
	cout << "Start time: " << m_StartTime << '\n';
	cout << "Scheduled duration: " << m_ScheduledDuration << " minutes\n";

	std::cout << "Base price: ";
	PrintUSD(std::cout, m_BasePrice);

	cout << "Total seats: " << GetTotalSeats() << '\n';
	cout << "Booked seats: " << GetBookedSeatCount() << '\n';
	cout << "Available seats: " << GetAvailableSeatCount() << '\n';

	PrintSeatMap();
}

static char EncodeSeat(const CSeat& seat)
{
	int code = 2 * seat.IsVIP() + seat.IsBooked();

	return static_cast<char>('0' + code);
}

static CSeat DecodeSeat(char symbol)
{
	if (symbol < '0' || symbol > '3') {
		throw std::invalid_argument("Invalid Seat Code");
	}

	int code = symbol - '0';

	bool isVIP = code / 2;
	bool isBooked = code % 2;

	CSeat seat(isVIP);

	if (isBooked) {
		seat.Book();
	}

	return seat;
}

CMyString CShowtime::ToFileString() const
{
	// ID|MovieID|RoomID|Date|StartTime|Duration|BasePrice|Rows|Cols|SeatLayout

	if (m_Id.Length() == 0) {
		throw std::logic_error("Showtime Has Not Been Initialized");
	}

	CMyString layout;

	for (int r = 0; r < GetRows(); r++) {
		for (int c = 0; c < GetCols(); c++) {
			char symbol = EncodeSeat(GetSeat(r, c));

			layout += CMyString::FromInt(symbol - '0');
		}
	}

	return m_Id + "|"
		+ m_MovieId + "|"
		+ m_RoomId + "|"
		+ m_Date + "|"
		+ m_StartTime + "|"
		+ CMyString::FromInt(m_ScheduledDuration) + "|"
		+ CMyString::FromDouble(m_BasePrice) + "|"
		+ CMyString::FromInt(GetRows()) + "|"
		+ CMyString::FromInt(GetCols()) + "|"
		+ layout;
}

void CShowtime::FromFileString(const CMyString& data)
{
	CMyArray<CMyString> fields = data.Split('|');

	if (fields.GetSize() != 10) {
		throw std::invalid_argument("Invalid Showtime Data");
	}


	int duration = fields[5].ToInt();
	double basePrice = fields[6].ToDouble();
	int rows = fields[7].ToInt();
	int cols = fields[8].ToInt();

	if (rows <= 0 || rows > 26 || cols <= 0 || cols > 99) {
		throw std::invalid_argument("Invalid Showtime Grid Size"
		);
	}

	const CMyString& layout = fields[9];

	if (layout.Length() != rows * cols) {
		throw std::invalid_argument("Invalid Seat Layout Length");
	}

	CShowtime temp;
	temp.SetId(fields[0]);
	temp.SetMovieId(fields[1]);
	temp.SetRoomId(fields[2]);
	temp.SetDate(fields[3]);
	temp.SetStartTime(fields[4]);
	temp.SetScheduledDuration(duration);
	temp.SetBasePrice(basePrice);
	temp.m_SeatGrid = CMyMatrix<CSeat>(rows, cols);

	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {

			int index = r * cols + c;
			char symbol = layout[index];

			CSeat seat = DecodeSeat(symbol);
			temp.m_SeatGrid.SetAt(r, c, seat);
		}
	}

	*this = temp;
}

#include "CRoom.h"
#include "SeatMapUtils.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>
using namespace std;

void CRoom::SetRoomId(const CMyString& id)
{
    CMyString temp = id.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty Room ID");
    }

    for (int i = 0; i < temp.Length(); i++) {
        char ch = temp[i];

        bool isDigit = (ch >= '0' && ch <= '9');
        bool isUpper = (ch >= 'A' && ch <= 'Z');
        bool isLower = (ch >= 'a' && ch <= 'z');

        if (!isDigit && !isUpper && !isLower) {
            throw std::invalid_argument("Invalid Room ID");
        }
    }

    m_RoomId = temp.ToUpper();
}

int CRoom::ValidateRows(int rows)
{
	if (rows <= 0 || rows > 26) {
		throw std::invalid_argument("Invalid Number Of Rows");
	}
	return rows;
}

int CRoom::ValidateCols(int cols)
{
	if (cols <= 0 || cols > 99) {
		throw std::invalid_argument("Invalid Number Of Cols");
	}
	return cols;
}

CRoom::CRoom() : m_SeatGrid(1, 1)
{
}

CRoom::CRoom(const CMyString& id, int rows, int cols)
	: m_SeatGrid(ValidateRows(rows), ValidateCols(cols))
{
	SetRoomId(id);
}

const CMyString& CRoom::GetRoomId() const
{
	return m_RoomId;
}

int CRoom::GetRows() const 
{
    return m_SeatGrid.GetRows();
}

int CRoom::GetCols() const
{
    return m_SeatGrid.GetCols();
}

int CRoom::GetTotalSeats() const
{
    return GetRows() * GetCols();
}

int CRoom::GetVIPSeatCount() const
{
    int cnt = 0;
    for (int i = 0; i < GetRows(); i++) {
        for (int j = 0; j < GetCols(); j++) {
            if (GetSeat(i, j).IsVIP()) cnt++;
        }
    }
    return cnt;
}

int CRoom::GetStandardSeatCount() const
{
    return GetTotalSeats() - GetVIPSeatCount();
}

CSeat CRoom::GetSeat(int row, int col) const
{
    return m_SeatGrid.GetAt(row, col);
}

const CMyMatrix<CSeat>& CRoom::GetSeatGrid() const
{
    return m_SeatGrid;
}

void CRoom::SetVIPSeat(int row, int col, bool isVip)
{
    if (m_RoomId.Length() == 0) {
        throw std::logic_error("Room Has Not Been Initialized");
    }

    CSeat seat = GetSeat(row, col);

    seat.SetVIP(isVip);

    m_SeatGrid.SetAt(row, col, seat);
}

void CRoom::PrintSeatMap() const
{
    PrintSeatGrid(m_SeatGrid);
}

void CRoom::PrintInfo() const
{
    cout << "Room ID: " << m_RoomId << '\n';
    cout << "Rows :" << GetRows() << '\n';
    cout << "Columns :" << GetCols() << '\n';
    cout << "Total Seats :" << GetTotalSeats() << '\n';
    cout << "VIP Seats :" << GetVIPSeatCount() << '\n';
    cout << "Standard Seats :" << GetStandardSeatCount() << '\n';

    PrintSeatMap();
}

CMyString CRoom::ToFileString() const
{
    if (m_RoomId.Length() == 0) {
        throw std::logic_error("Room Has Not Been Initialized");
    }

    CMyString layout;

    for (int i = 0; i < GetRows(); i++) {
        for (int j = 0; j < GetCols(); j++) {
            if (GetSeat(i, j).IsVIP()) layout += "V";
            else layout += "O";
        }
    }

    return m_RoomId + "|"
        + CMyString::FromInt(GetRows()) + "|"
        + CMyString::FromInt(GetCols()) + "|"
        + layout;
}

void CRoom::FromFileString(const CMyString& data)
{
    CMyArray<CMyString> fields = data.Split('|');
    
    if (fields.GetSize() != 4) {
        throw std::invalid_argument("Invalid Room Data");
    }

    int rows = ValidateRows(fields[1].ToInt());
    int cols = ValidateCols(fields[2].ToInt());

    const CMyString& layout = fields[3];

    if (layout.Length() != rows * cols) {
        throw std::invalid_argument("Invalid Seat Layout Length");
    }

    CRoom tmp(fields[0], rows, cols);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int idx = r * cols + c;
            char symbol = layout[idx];

            if (symbol == 'V') {
                tmp.SetVIPSeat(r, c, true);
            }
            else if (symbol != 'O') {
                throw std::invalid_argument("Invalid Seat Symbol");
            }

        }
    }
    *this = tmp;
}




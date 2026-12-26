#pragma once
#include "CMyString.h"
#include"CMyMatrix.h"
#include "CSeat.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CRoom : public IPrintable, public ISerializable {
private:
	CMyString m_RoomId;
	CMyMatrix<CSeat> m_SeatGrid;

	void SetRoomId(const CMyString& id);

	static int ValidateRows(int rows);
	static int ValidateCols(int cols);

public:
	CRoom();
	CRoom(const CMyString& id, int rows, int cols);

	virtual ~CRoom() = default;

	const CMyString& GetRoomId() const;

	int GetRows() const;
	int GetCols() const;

	int GetTotalSeats() const;
	int GetVIPSeatCount() const;
	int GetStandardSeatCount() const;

	CSeat GetSeat(int row, int col) const;
	const CMyMatrix<CSeat>& GetSeatGrid() const;

	void SetVIPSeat(int row, int col, bool isVip);

	void PrintSeatMap() const;
	void PrintInfo() const override;

	CMyString ToFileString() const override;
	void FromFileString(const CMyString& data) override;
};
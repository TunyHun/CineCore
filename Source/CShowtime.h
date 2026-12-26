#pragma once
#include "CMyString.h"
#include "CMyMatrix.h"
#include "CSeat.h"
#include "CRoom.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CShowtime : public IPrintable, public ISerializable
{
private:
	CMyString m_Id;
	CMyString m_MovieId;
	CMyString m_RoomId;

	CMyString m_Date;
	CMyString m_StartTime;
	int m_ScheduledDuration;

	double m_BasePrice;

	CMyMatrix<CSeat> m_SeatGrid;

	static CMyString NormalizeId(const CMyString& id);

	void SetId(const CMyString& id);
	void SetMovieId(const CMyString& movieId);
	void SetRoomId(const CMyString& roomId);

	void SetDate(const CMyString& date);
	void SetStartTime(const CMyString& startTime);

	void SetScheduledDuration(int duration);
	void SetBasePrice(double basePrice);

public:
	CShowtime();

	CShowtime(const CShowtime& other) = default;
	CShowtime& operator=(const CShowtime& other) = default;

	CShowtime(
		const CMyString& id,
		const CMyString& movieId,
		const CRoom& room,
		const CMyString& date,
		const CMyString& startTime,
		int scheduledDuration,
		double basePrice
		);
	virtual ~CShowtime() = default;

	

	const CMyString& GetId() const;
	const CMyString& GetMovieId() const;
	const CMyString& GetRoomId() const;

	const CMyString& GetDate() const;
	const CMyString& GetStartTime() const;

	int GetScheduledDuration() const;
	double GetBasePrice() const;

	int GetRows() const;
	int GetCols() const;

	CSeat GetSeat(int row, int col) const;

	const CMyMatrix<CSeat>& GetSeatGrid() const;

	long long GetStartMinutes() const;
	long long GetEndMinutes() const;


	bool IsSeatAvailable(int row, int col) const;
	void BookSeat(int row, int col);
	void CancelBooking(int row, int col);

	int GetTotalSeats() const;
	int GetBookedSeatCount() const;
	int GetAvailableSeatCount() const;
	bool IsFull() const;

	void PrintSeatMap() const;

	void PrintInfo() const override;

	CMyString ToFileString() const override;

	void FromFileString(const CMyString& data) override;
};
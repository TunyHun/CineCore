#pragma once
#include <filesystem>

#include "CMyArray.h"
#include "CCustomer.h"
#include "CStaff.h"
#include "CMovie.h"
#include "CRoom.h"
#include "CShowtime.h"
#include "CTicket.h"

class CCinemaManager {
private:
	static constexpr int POINTS_PER_TICKET = 10;

	CMyArray<CCustomer> m_Customers;
	CMyArray<CStaff> m_Staffs;
	
	CMyArray<CMovie*> m_Movies;

	CMyArray<CRoom> m_Rooms;
	CMyArray<CShowtime> m_Showtimes;

	CMyArray<CTicket*> m_Tickets;



	CCustomer* FindCustomerMutableById(const CMyString& id);
	CStaff* FindStaffMutableById(const CMyString& id);
	CMovie* FindMovieMutableById(const CMyString& id);
	CRoom* FindRoomMutableById(const CMyString& id);
	CShowtime* FindShowtimeMutableById(const CMyString& id);
	CTicket* FindTicketMutableById(const CMyString& id);



	bool HasCustomerTickets(const CMyString& customerId) const;

	bool HasMovieShowtimes(const CMyString& movieId) const;
	bool HasRoomShowtimes(const CMyString& roomId) const;

	bool HasShowtimeConflict(const CShowtime& showtime,int ignoreIndex = -1) const;
	bool HasShowtimeTickets(const CMyString& showtimeId) const;



	static bool CompareCustomersByPoints(const CCustomer& a, const CCustomer& b);
	static bool CompareMoviesByTitle(CMovie* const& a, CMovie* const& b);
	static bool CompareShowtimesByStartTime(const CShowtime& a, const CShowtime& b);



	void ValidateOwnerShip() const;
	void ValidateUniqueId() const;
	void ValidateMasterData() const;
	void ValidateShowtimes() const;
	void ValidateTickets() const;
	void ValidateSeatConsistency() const;
	void ValidateLoyaltyPoints() const;



	void SaveCustomers(const std::filesystem::path& folder) const;
	void SaveStaffs(const std::filesystem::path& folder) const;
	void SaveMovies(const std::filesystem::path& folder) const;
	void SaveRooms(const std::filesystem::path& folder) const;
	void SaveShowtimes(const std::filesystem::path& folder) const;
	void SaveTickets(const std::filesystem::path& folder) const;



	void LoadCustomers();
	void LoadStaffs();
	void LoadMovies();
	void LoadRooms();
	void LoadShowtimes();
	void LoadTickets();

	void Swap(CCinemaManager& other) noexcept;



public:
	CCinemaManager() = default;

	CCinemaManager(const CCinemaManager& other) = delete;
	CCinemaManager& operator=(const CCinemaManager& other) = delete;

	~CCinemaManager();

	int GetCustomerCount() const;
	int GetStaffCount() const;
	int GetMovieCount() const;
	int GetRoomCount() const;
	int GetShowtimeCount() const;
	int GetTicketCount() const;



	int FindCustomerIndexById(const CMyString& id) const;
	const CCustomer* FindCustomerById(const CMyString& id) const;

	int FindStaffIndexById(const CMyString& id) const;
	const CStaff* FindStaffById(const CMyString& id) const;

	int FindMovieIndexById(const CMyString& id) const;
	const CMovie* FindMovieById(const CMyString& id) const;

	int FindRoomIndexById(const CMyString& id) const;
	const CRoom* FindRoomById(const CMyString& id) const;

	int FindShowtimeIndexById(const CMyString& id) const;
	const CShowtime* FindShowtimeById(const CMyString& id) const;

	int FindTicketIndexById(const CMyString& id) const;
	const CTicket* FindTicketById(const CMyString& id) const;



	void AddCustomer(const CCustomer& customer);
	void RemoveCustomer(const CMyString& id);
	void UpdateCustomer(
		const CMyString& id, 
		const CMyString& fullName, 
		const CMyString& phone
	);
	void PrintAllCustomers() const;



	void AddStaff(const CStaff& staff);
	void RemoveStaff(const CMyString& id);
	void UpdateStaff(
		const CMyString& id, 
		const CMyString& fullName, 
		const CMyString& phone
	);
	void UpdateStaffShift(const CMyString& id, Shift shift);
	void PrintAllStaffs() const;



	void AddMovie(const CMyString& data);
	void RemoveMovie(const CMyString& id);
	void UpdateMovie(
		const CMyString& id,
		const CMyString& title,
		const CMyString& genre,
		int duration
	);
	void PrintAllMovies() const;
	void SearchMoviesByTitle(const CMyString& keyword) const;



	void AddRoom(const CRoom& room);
	void RemoveRoom(const CMyString& id);
	void SetRoomVIPSeat(
		const CMyString& id,
		int row,
		int col,
		bool isVIP
	);
	void PrintAllRooms() const;



	void AddShowtime(
		const CMyString& id,
		const CMyString& movieId,
		const CMyString& roomId,
		const CMyString& date,
		const CMyString& startTime,
		int scheduledDuration,
		double basePrice
	);
	void RemoveShowtime(const CMyString& id);
	void UpdateShowtime(
		const CMyString& id,
		const CMyString& movieId,
		const CMyString& roomId,
		const CMyString& date,
		const CMyString& startTime,
		int scheduledDuration,
		double basePrice
	);
	void PrintAllShowtimes() const;
	bool PrintAvailableShowtimesByMovie(const CMyString& movieId);
	void PrintShowtimeSeatMap(const CMyString& id) const;



	const CTicket* BookTicket(
		const CMyString& ticketId,
		const CMyString& customerId,
		const CMyString& showTimeId,
		int row,
		int col,
		const CMyString& type,
		double VIPFee = 0.0,
		bool studentVerified = false
	);
	void CancelTicket(const CMyString& ticketId);
	void PrintTicket(const CTicket& ticket, bool isPreview = false) const;
	void PrintAllTickets() const;



	int GetActiveTicketCount() const;
	int GetCancelledTicketCount() const;

	double CalculateTotalRevenue() const;
	double CalculateCancelledRevenue() const;

	double CalculateShowtimeRevenue(const CMyString& showtimeId) const;
	double CalculateMovieRevenue(const CMyString& movieId) const;

	void PrintRevenueReport() const;

	void SortCustomersByPoints();
	void SortMoviesByTitle();
	void SortShowtimesByStartTime();

	void ValidateConsistency() const;

	void SaveAll() const;

	void LoadAll();
};
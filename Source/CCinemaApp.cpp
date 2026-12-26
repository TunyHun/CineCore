#include "CCinemaApp.h"
#include "InputUtils.h"
#include "C2DMovie.h"
#include "C3DMovie.h"
#include "DateTimeUtils.h"
#include "CStandardTicket.h"
#include "CVIPTicket.h"
#include "CStudentTicket.h"
#include "MoneyUtils.h"

#include <iostream>
#include <filesystem>
#include <stdexcept>
#include <cstdlib>
#include <new>
#include <climits>

using namespace std;

namespace fs = std::filesystem;




bool CCinemaApp::HandleSave()
{
	try {
		m_Manager.SaveAll();
		m_IsDirty = false;
	}
	catch (const exception& e) {
		cerr << "Save Failed: " << e.what() << '\n';
		return false;
	}

	cout << "Data Saved Successfully.\n";
	return true;
}

bool CCinemaApp::HandleLoad()
{
	if (m_IsDirty) {
		cout << "Warning You Have Unsaved Changes.\n";

		if (!InputYesNo("Discard Changes And Load Data? (Y/N): ")) {
			cout << "Load Cancelled.\n";
			return false;
		}
	}

	try {
		m_Manager.LoadAll();
		m_IsDirty = false;
	}
	catch (const exception& e) {
		cerr << "Load Failed: " << e.what() << '\n';
		return false;
	}

	cout << "Data Loaded Successfully.\n";
	return true;
}

CCinemaApp::CCinemaApp() : m_IsDirty(false)
{
}

void CCinemaApp::Run()
{
	ClearScreen();

	if (!Initialize()) {
		return;
	}

	try {

		Pause();

		while (true) {

			ClearScreen();

			PrintMainMenu();

			int choice = InputInt("Enter Your Choice: ", 0, 9);

			switch (choice) {

			case 1:
				CustomerMenu();
				break;

			case 2:
				StaffMenu();
				break;

			case 3:
				MovieMenu();
				break;

			case 4:
				RoomMenu();
				break;

			case 5:
				ShowtimeMenu();
				break;

			case 6:
				TicketMenu();
				break;

			case 7:
				RevenueMenu();
				break;

			case 8:
				ClearScreen();
				HandleSave();
				Pause();
				break;

			case 9:
				ClearScreen();
				HandleLoad();
				Pause();
				break;

			case 0:

				if (HandleExit()) {
					ClearScreen();

					cout << "\n!!! Thank You For Using CineCore !!!\n";

					cout << "\n#25CTT3_25120190\n";
					cout << "#FromTunyWithLove\n";
					return;
				}

				Pause();
				break;

			}
		}
	}
	catch (const InputEnded&) {
		cout << "\nInput Stream Ended.\n";

		if (m_IsDirty) {
			cerr << "Warning: Unsaved Changes Will Be Lost.\n";
		}

		cout << "Cincore Closed.\n";
	}
}

void CCinemaApp::ClearScreen() const
{
#ifdef _WIN32
	std::system("cls");
#else
	std::system("clear");
#endif
}

bool CCinemaApp::Initialize()
{
	try {
		if (fs::exists("data_tmp") || fs::exists("data_backup")) {
			throw runtime_error("Unresolved File Transaction");
		}

		if (!fs::exists("data")) {
			cout << "No Saved Data Found.\n";
			cout << "Starting A New Cinema System.\n";

			m_IsDirty = false;
			return true;
		}

		if (!fs::is_directory("data")) {
			throw runtime_error("Invalid Data Directory");
		}

		m_Manager.LoadAll();

		m_IsDirty = false;

		cout << "Data Loaded Successfully.\n";

		return true;
	}
	catch (const exception& e) {
		cerr << "Initialization Failed: " << e.what() << '\n';
		return false;
	}
}

void CCinemaApp::PrintMainMenu() const
{
	cout << "\n====================================\n";
	cout << "             CINECORE\n";
	cout << "     CINEMA MANAGEMENT SYSTEM\n";
	cout << "====================================\n";

	if (m_IsDirty) {
		cout << "Data Status: Unsaved Changes\n";
	}
	else {
		cout << "Data Status: Saved\n";
	}

	cout << "------------------------------------\n";

	cout << "1. Customer Management\n";
	cout << "2. Staff Management\n";
	cout << "3. Movie Management\n";
	cout << "4. Room Management\n";
	cout << "5. Showtime Management\n";
	cout << "6. Ticket Management\n";
	cout << "7. Revenue & Statistics\n";
	cout << "8. Save Data\n";
	cout << "9. Load Data\n";
	cout << "0. Exit\n";

	cout << "====================================\n";
}

bool CCinemaApp::HandleExit()
{
	if (!m_IsDirty) {
		return true;
	}

	cout << "\nWarning: You Have Unsaved Changes.\n";
	cout << "1. Save And Exit\n";
	cout << "2. Exit Without Saving\n";
	cout << "0. Back To Main Menu\n";

	int choice = InputInt("Enter Your Choice: ", 0, 2);

	switch (choice) {
	case 1:
		return HandleSave();
	case 2:
		return true;
	default:
		return false;
	}
}



void CCinemaApp::CustomerMenu()
{
	while (true) {
		ClearScreen();

		cout << "\n===== CUSTOMER MANAGEMENT =====\n";
		cout << "1. Add Customer\n";
		cout << "2. Update Customer\n";
		cout << "3. Remove Customer\n";
		cout << "4. Find Customer By ID\n";
		cout << "5. Print All Customers\n";
		cout << "6. Sort Customers By Points\n";
		cout << "0. Back To Main Menu\n";
		cout << "===============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 6);

		if (choice == 0) return;

		ClearScreen();

		try {
			switch (choice) {
			case 1:
				HandleAddCustomer();
				break;

			case 2:
				HandleUpdateCustomer();
				break;

			case 3:
				HandleRemoveCustomer();
				break;

			case 4:
				HandleFindCustomer();
				break;

			case 5:
				m_Manager.PrintAllCustomers();
				break;

			case 6:
				HandleSortCustomers();
				break;

			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const bad_alloc&) {
			throw;
		}
		catch (const exception& e) {
			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::StaffMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== STAFF MANAGEMENT =====\n";
		cout << "1. Add Staff\n";
		cout << "2. Update Staff\n";
		cout << "3. Remove Staff\n";
		cout << "4. Update Staff Shift\n";
		cout << "5. Find Staff By ID\n";
		cout << "6. Print All Staffs\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 6);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {
			switch (choice) {
			case 1:
				HandleAddStaff();
				break;
			case 2:
				HandleUpdateStaff();
				break;
			case 3:
				HandleRemoveStaff();
				break;
			case 4:
				HandleUpdateStaffShift();
				break;
			case 5:
				HandleFindStaff();
				break;
			case 6:
				m_Manager.PrintAllStaffs();
				break;
			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const bad_alloc&) {
			throw;
		}
		catch (const exception& e) {
			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::MovieMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== MOVIE MANAGEMENT =====\n";
		cout << "1. Add Movie\n";
		cout << "2. Update Movie\n";
		cout << "3. Remove Movie\n";
		cout << "4. Find Movie By ID\n";
		cout << "5. Search Movies By Title\n";
		cout << "6. Print All Movies\n";
		cout << "7. Sort Movies By Title\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 7);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {
			switch (choice) {
			case 1:
				HandleAddMovie();
				break;
			case 2:
				HandleUpdateMovie();
				break;
			case 3:
				HandleRemoveMovie();
				break;
			case 4:
				HandleFindMovie();
				break;
			case 5:
				HandleSearchMovie();
				break;
			case 6:
				m_Manager.PrintAllMovies();
				break;
			case 7:
				HandleSortMovie();
				break;
			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const bad_alloc&) {
			throw;
		}
		catch (const exception& e) {
			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::RoomMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== ROOM MANAGEMENT =====\n";
		cout << "1. Add Room\n";
		cout << "2. Remove Room\n";
		cout << "3. Set VIP Seat\n";
		cout << "4. Find Room By ID\n";
		cout << "5. Print All Rooms\n";
		cout << "6. Print Room Seat Map\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 6);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {
			switch (choice) {
			case 1:
				HandleAddRoom();
				break;
			case 2:
				HandleRemoveRoom();
				break;
			case 3:
				HandleSetVIPSeat();
				break;
			case 4:
				HandleFindRoom();
				break;
			case 5:
				m_Manager.PrintAllRooms();
				break;
			case 6:
				HandlePrintRoomSeatMap();
				break;
			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const bad_alloc&) {
			throw;
		}
		catch (const exception& e) {
			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::ShowtimeMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== SHOWTIME MANAGEMENT =====\n";
		cout << "1. Add Showtime\n";
		cout << "2. Update Showtime\n";
		cout << "3. Remove Showtime\n";
		cout << "4. Find Showtime By ID\n";
		cout << "5. Print All Showtimes\n";
		cout << "6. Print Showtime Seat Map\n";
		cout << "7. Sort Showtimes By Start Time\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 7);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {
			switch (choice) {
			case 1:
				HandleAddOrUpdateShowtime(false);
				break;

			case 2:
				HandleAddOrUpdateShowtime(true);
				break;

			case 3:
				HandleRemoveShowtime();
				break;

			case 4:
				HandleFindShowtime();
				break;

			case 5:
				m_Manager.PrintAllShowtimes();
				break;

			case 6:
				HandlePrintShowtimeSeatMap();
				break;

			case 7:
				HandleSortShowtimes();
				break;
			}
			
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const bad_alloc&) {
			throw;
		}
		catch (const exception& e) {
			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::TicketMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== TICKET MANAGEMENT =====\n";
		cout << "1. Book Ticket\n";
		cout << "2. Cancel Ticket\n";
		cout << "3. Find Ticket By ID\n";
		cout << "4. Print All Tickets\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 4);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {

			switch (choice) {

			case 1:
				HandleBookTicket();
				break;

			case 2:
				HandleCancelTicket();
				break;

			case 3:
				HandleFindTicket();
				break;

			case 4:
				m_Manager.PrintAllTickets();
				break;
			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const std::bad_alloc&) {
			throw;
		}
		catch (const std::exception& e) {

			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::RevenueMenu()
{
	while (true) {

		ClearScreen();

		cout << "\n===== REVENUE & STATISTICS =====\n";
		cout << "1. Print Revenue Report\n";
		cout << "2. Revenue By Movie\n";
		cout << "3. Revenue By Showtime\n";
		cout << "0. Back To Main Menu\n";
		cout << "============================\n";

		int choice = InputInt("Enter Your Choice: ", 0, 3);

		if (choice == 0) {
			return;
		}

		ClearScreen();

		try {

			switch (choice) {

			case 1:
				m_Manager.PrintRevenueReport();
				break;

			case 2:
				HandleRevenueByMovie();
				break;

			case 3:
				HandleRevenueByShowtime();
				break;
			}
		}
		catch (const InputEnded&) {
			throw;
		}
		catch (const std::bad_alloc&) {
			throw;
		}
		catch (const std::exception& e) {

			if (!cin) {
				throw;
			}

			cerr << "Error: " << e.what() << '\n';
		}

		Pause();
	}
}

void CCinemaApp::HandleAddCustomer()
{
	cout << "\n===== ADD CUSTOMER =====\n\n";

	CMyString id = InputString("Enter Customer ID: ");
	CMyString name = InputString("Enter Full Name: ");
	CMyString phone = InputString("Enter Phone Number: ");

	CCustomer customer(id, name, phone);
	m_Manager.AddCustomer(customer);

	m_IsDirty = true;

	cout << "\nCustomer Added Successfully.\n";
}

void CCinemaApp::HandleUpdateCustomer()
{
	cout << "\n===== UPDATE CUSTOMER =====\n\n";

	CMyString id = InputString("Enter Customer ID: ");

	const CCustomer* customer = m_Manager.FindCustomerById(id);

	if (customer == nullptr) {
		cout << "Customer Not Found.\n";
		return;
	}

	cout << "\nCurrent Information:\n";
	customer->PrintInfo();

	cout << "\nEnter New Information:\n";

	CMyString name = InputString("Enter New Full Name: ");
	CMyString phone = InputString("Enter New Phone Number: ");

	m_Manager.UpdateCustomer(id, name, phone);

	m_IsDirty = true;

	cout << "Customer Updated Successfully.\n";
}

void CCinemaApp::HandleRemoveCustomer()
{
	cout << "\n===== REMOVE CUSTOMER =====\n\n";

	CMyString id = InputString("Enter Customer ID: ");

	const CCustomer* customer = m_Manager.FindCustomerById(id);

	if (customer == nullptr) {
		cout << "Customer Not Found.\n";
		return;
	}

	cout << "\nCurrent Information:\n";
	customer->PrintInfo();

	if (!InputYesNo("\nConfirm Removing This Customer? (Y/N):")) {
		cout << "Removal Cancelled.\n";
		return;
	}

	m_Manager.RemoveCustomer(id);
	m_IsDirty = true;

	cout << "\nCustomer Deleted Successfully.\n";
}

void CCinemaApp::HandleFindCustomer()
{
	cout << "\n===== FIND CUSTOMER =====\n\n";

	CMyString id = InputString("Enter Customer ID: ");

	const CCustomer* customer = m_Manager.FindCustomerById(id);

	if (customer == nullptr) {
		cout << "Customer Not Found.\n";
		return;
	}

	customer->PrintInfo();
}

void CCinemaApp::HandleSortCustomers()
{
	cout << "\n===== SORT CUSTOMERS BY POINTS =====\n\n";

	m_Manager.SortCustomersByPoints();

	m_IsDirty = true;

	cout << "Customers Sorted Successfully.\n\n";

	m_Manager.PrintAllCustomers();
}

Shift CCinemaApp::InputShift() const
{
	cout << "\n===== SELECT SHIFT =====\n";
	cout << "1. Morning\n";
	cout << "2. Afternoon\n";
	cout << "3. Evening\n";

	int choice = InputInt("\nEnter Shift: ", 1, 3);

	switch (choice) {
	case 1:
		return Shift::Morning;
	case 2:
		return Shift::Afternoon;
	case 3:
		return Shift::Evening;
	default:
		throw invalid_argument("Invalid Shift");
	}
}

void CCinemaApp::HandleAddStaff()
{
	cout << "\n===== ADD STAFF =====\n\n";

	CMyString id = InputString("Enter Staff ID: ");
	CMyString name = InputString("Enter Full Name: ");
	CMyString phone = InputString("Enter Phone Number: ");
	Shift shift = InputShift();

	CStaff staff(id, name, phone, shift);

	m_Manager.AddStaff(staff);
	m_IsDirty = true;

	cout << "\nStaff Added Successfully.\n";
}

void CCinemaApp::HandleUpdateStaff()
{
	cout << "\n===== UPDATE STAFF =====\n\n";

	CMyString id = InputString("Enter Staff ID: ");

	const CStaff* staff = m_Manager.FindStaffById(id);

	if (staff == nullptr) {
		cout << "Staff Not Found.\n";
		return;
	}

	cout << "\nCurrent Information:\n";
	staff->PrintInfo();

	cout << "\nEnter New Information:\n";

	CMyString name = InputString("Enter New Full Name: ");
	CMyString phone = InputString("Enter New Phone Number: ");

	m_Manager.UpdateStaff(id, name, phone);
	m_IsDirty = true;

	cout << "\nStaff Updated Successfully.\n";
}

void CCinemaApp::HandleRemoveStaff()
{
	cout << "\n===== REMOVE STAFF =====\n\n";
	
	CMyString id = InputString("Enter Staff ID: ");

	const CStaff* staff = m_Manager.FindStaffById(id);

	if (staff == nullptr) {
		cout << "Staff Not Found.\n";
		return;
	}

	cout << "\nStaff Information:\n";
	staff->PrintInfo();

	if (!InputYesNo("\nConfirm Removing This Staff? (Y/N): ")) {
		cout << "Removal Cancelled.\n";
		return;
	}

	m_Manager.RemoveStaff(id);
	m_IsDirty = true;

	cout << "\nStaff Removed Successfully.\n";
}

void CCinemaApp::HandleUpdateStaffShift()
{
	cout << "\n===== UPDATE STAFF SHIFT =====\n\n";

	CMyString id = InputString("Enter Staff ID: ");

	const CStaff* staff = m_Manager.FindStaffById(id);

	if (staff == nullptr) {
		cout << "Staff Not Found.\n";
		return;
	}

	cout << "\nCurrent Information:\n";
	staff->PrintInfo();

	cout << "\nSelect New Shift:\n";
	
	Shift shift = InputShift();

	m_Manager.UpdateStaffShift(id, shift);
	m_IsDirty = true;

	cout << "\nStaff Shift Updated Successfully.\n";
}

void CCinemaApp::HandleFindStaff()
{
	cout << "\n===== FIND STAFF =====\n\n";

	CMyString id = InputString("Enter Staff ID: ");

	const CStaff* staff = m_Manager.FindStaffById(id);

	if (staff == nullptr) {
		cout << "Staff Not Found.\n";
		return;
	}

	staff->PrintInfo();
}

void CCinemaApp::HandleAddMovie()
{
	cout << "\n===== ADD MOVIE =====\n\n";

	cout << "1. 2D Movie\n";
	cout << "2. 3D Movie\n";

	int choice = InputInt("\nSelect Movie Format: ", 1, 2);

	CMyString id = InputString("\nEnter Movie ID: ");
	CMyString title = InputString("Enter Movie Title: ");
	CMyString genre = InputString("Enter Movie Genre: ");
	int duration = InputInt("Enter Duration (Minutes): ", 1, INT_MAX);

	if (choice == 1) {
		C2DMovie movie(id, title, genre, duration);
		m_Manager.AddMovie(movie.ToFileString());
	}
	else {
		double glassesFee = InputDouble("Enter Glasses Fee (USD): ");
		CMyString audioFormat = InputString("Enter Audio Format: ");

		C3DMovie movie(id, title, genre, duration, glassesFee, audioFormat);
		m_Manager.AddMovie(movie.ToFileString());
	}

	m_IsDirty = true;

	cout << "\nMovie Added Successfully.\n";
}

void CCinemaApp::HandleUpdateMovie()
{
	cout << "\n===== UPDATE MOVIE =====\n\n";

	CMyString id = InputString("Enter Movie ID: ");

	const CMovie* movie = m_Manager.FindMovieById(id);

	if (movie == nullptr) {
		cout << "\nMovie Not Found.\n";
		return;
	}

	cout << "\n----------------------------\n";
	cout << "\nCurrent Information:\n\n";
	movie->PrintInfo();

	cout << "\n----------------------------\n";
	cout << "\nEnter New Movie Title:\n\n";

	CMyString title = InputString("Enter New Movie Title: ");
	CMyString genre = InputString("Enter New Movie Genre: ");
	int duration = InputInt("Enter New Duration (Minutes): ", 1, INT_MAX);

	cout << "\n----------------------------\n";

	m_Manager.UpdateMovie(id, title, genre, duration);
	m_IsDirty = true;

	cout << "\nMovie Updated Successfully.\n";
}

void CCinemaApp::HandleRemoveMovie()
{
	cout << "\n===== REMOVE MOVIE =====\n\n";

	CMyString id = InputString("Enter Movie ID: ");

	const CMovie* movie = m_Manager.FindMovieById(id);

	if (movie == nullptr) {
		cout << "\nMovie Not Found.\n";
		return;
	}

	movie->PrintInfo();

	if (!InputYesNo("\nConfirm Removing This Movie? (Y/N): ")) {
		cout << "Removal Cancelled.\n";
		return;
	}

	m_Manager.RemoveMovie(id);
	m_IsDirty = true;

	cout << "\nMovie Removed Successfully.\n";
}

void CCinemaApp::HandleFindMovie()
{
	cout << "\n===== FIND MOVIE =====\n\n";

	CMyString id = InputString("Enter Movie ID: ");

	cout << "\n----------------------------\n";

	const CMovie* movie = m_Manager.FindMovieById(id);

	if (movie == nullptr) {
		cout << "\nMovie Not Found.\n";
		return;
	}

	movie->PrintInfo();
}

void CCinemaApp::HandleSearchMovie()
{
	cout << "\n===== SEARCH MOVIES =====\n\n";

	CMyString keyword = InputString("Enter Movie Title Keyword: ");

	cout << "\nSearch Results:\n";

	m_Manager.SearchMoviesByTitle(keyword);
}

void CCinemaApp::HandleSortMovie()
{
	cout << "\n===== SORT MOVIES BY TITLE =====\n\n";

	m_Manager.SortMoviesByTitle();

	m_IsDirty = true;

	cout << "Movies Sorted Successfully.\n\n";

	cout << "\n----------------------------\n";

	m_Manager.PrintAllMovies();
}

void CCinemaApp::HandleAddRoom()
{
	cout << "\n===== ADD ROOM =====\n\n";

	CMyString id = InputString("Enter Room ID: ");

	int rows = InputInt("Enter Number Of Rows (1-26): ");
	int cols = InputInt("Enter Number Of Columns (1-99): ");

	CRoom room(id, rows, cols);

	m_Manager.AddRoom(room);
	m_IsDirty = true;

	cout << "\nRoom Added Successfully.\n";
	cout << "\n----------------------------\n";
	room.PrintInfo();
}

void CCinemaApp::HandleRemoveRoom()
{
	cout << "\n===== REMOVE ROOM =====\n\n";

	CMyString id = InputString("Enter Room ID: ");

	const CRoom* room = m_Manager.FindRoomById(id);

	if (room == nullptr) {
		cout << "\nRoom Not Found.\n";
		return;
	}

	room->PrintInfo();

	if (!InputYesNo("\nConfirm Removing This Room? (Y/N): ")) {
		cout << "Removal Cancelled.\n";
		return;
	}

	m_Manager.RemoveRoom(id);
	m_IsDirty = true;
	cout << "\nRoom Removed Successfully.\n";
}

void CCinemaApp::HandleSetVIPSeat()
{
	cout << "\n===== SET VIP SEAT =====\n\n";

	CMyString id = InputString("Enter Room ID: ");

	const CRoom* room = m_Manager.FindRoomById(id);

	if (room == nullptr) {
		cout << "\nRoom Not Found.\n";
		return;
	}

	room->PrintSeatMap();
	cout << "\n----------------------------\n\n";

	int row, col;

	InputSeatPosition(room->GetRows(), room->GetCols(), row, col);

	cout << "\n----------------------------\n";
	cout << "\nSelected Seat: " << static_cast<char>('A' + row) << col + 1 << '\n';

	CSeat seat = room->GetSeat(row, col);

	cout << "Curren Type: " << (seat.IsVIP() ? "VIP" : "Standard") << '\n';

	cout << "\n1. Standard Seat\n";
	cout << "2. VIP Seat\n";

	int choice = InputInt("\nSelect New Seat Type: ", 1, 2);

	bool isVIP = (choice == 2);

	if (seat.IsVIP() == isVIP) {
		cout << "\nSeat Has Not Change.\n";
		return;
	}

	m_Manager.SetRoomVIPSeat(id, row, col, isVIP);
	m_IsDirty = true;

	cout << "\nSeat Type Updated Successfully.\n";
	cout << "Existing Showtimes Are Not Affected.\n";

	room = m_Manager.FindRoomById(id);

	if (room != nullptr) room->PrintSeatMap();
}

void CCinemaApp::HandleFindRoom()
{
	cout << "\n===== FIND ROOM =====\n\n";

	CMyString id = InputString("Enter Room ID: ");

	const CRoom* room = m_Manager.FindRoomById(id);

	if (room == nullptr) {
		cout << "\nRoom Not Found.\n";
		return;
	}

	cout << "\n----------------------------\n";
	room->PrintInfo();
}

void CCinemaApp::HandlePrintRoomSeatMap()
{
	cout << "\n===== ROOM SEAT MAP =====\n\n";

	CMyString id = InputString("Enter Room ID: ");

	const CRoom* room = m_Manager.FindRoomById(id);

	if (room == nullptr) {
		cout << "\nRoom Not Found.\n";
		return;
	}

	cout << "\nRoom ID: " << room->GetRoomId() << '\n';
	room->PrintSeatMap();
}

void CCinemaApp::InputSeatPosition(int rows, int cols, int& row, int& col) const
{
	if (rows < 1 || rows > 26 || cols < 1 || cols > 99) {
		throw invalid_argument("Invalid Seat Grid Dimensions");
	}

	while (true) {
		cout << "Available Rows: A - " << static_cast<char>('A' + rows - 1) << '\n';

		CMyString line = InputString("Enter Row Letter: ");
		line = line.Trim().ToUpper();

		if (line.Length() == 1) {
			char letter = line[0];

			if (letter >= 'A' && letter < 'A' + rows) {
				row = letter - 'A';
				break;
			}
		}

		cout << "\nInvalid Row. Please Try Again.\n";
	}

	col = InputInt("Enter Column Number: ", 1, cols) - 1;
}

CMyString CCinemaApp::InputDate() const
{
	while (true) {
		CMyString date = InputString("Enter Date (YYYY-MM-DD): ");

		if (IsValidDate(date)) return date;

		cout << "Invalid Date. Please Try Again.\n";
	}
}

CMyString CCinemaApp::InputTime() const
{
	while (true) {
		CMyString time = InputString("Enter Start Time (HH:MM): ");

		if (IsValidTime(time)) return time;

		cout << "Invalid Time. Please Try Again.\n";
	}
}

void CCinemaApp::HandleAddOrUpdateShowtime(bool isUpdate)
{
	if (isUpdate) {
		cout << "\n===== UPDATE SHOWTIME =====\n\n";
	}
	else {
		cout << "\n===== ADD SHOWTIME =====\n\n";
	}

	CMyString id = InputString("Enter Showtime ID: ");

	const CShowtime* showtime = m_Manager.FindShowtimeById(id);

	if (isUpdate) {
		if (showtime == nullptr) {
			cout << "Showtime Not Found.\n";
			return;
		}

		cout << "\n----------------------------\n";

		cout << "\nCurrent Information:\n";
		showtime->PrintInfo();
	}
	else {
		if (showtime != nullptr) {
			cout << "Showtime Already Exists.\n";
			return;
		}
	}

	if (m_Manager.GetMovieCount() == 0 || m_Manager.GetRoomCount() == 0) {
		cout << "Please Add Movie and Room First.\n";
		return;
	}

	ClearScreen();

	m_Manager.PrintAllMovies();

	CMyString movieID = InputString("\nEnter Movie ID: ");

	const CMovie* movie = m_Manager.FindMovieById(movieID);

	if (movie == nullptr) {
		cout << "Movie Not Found.\n";
		return;
	}

	ClearScreen();

	m_Manager.PrintAllRooms();

	CMyString roomID = InputString("\nEnter Room ID: ");

	const CRoom* room = m_Manager.FindRoomById(roomID);

	if (room == nullptr) {
		cout << "Room Not Found.\n";
		return;
	}

	ClearScreen();

	cout << "\n===== SCHEDULE INFORMATION =====\n\n";

	CMyString date = InputDate();

	cout << "\n----------------------------\n\n";

	CMyString startTime = InputTime();

	cout << "\n----------------------------\n\n";

	cout << "Movie Duration: " << movie->GetDuration() << " Minutes.\n";
	int duration = InputInt(
		"\nEnter Scheduled Duration: ",
		movie->GetDuration(),
		INT_MAX
	);

	ClearScreen();

	cout << "\n===== PRICE INFORMATION =====\n\n";

	double basePrice;

	do {
		basePrice = InputDouble("Enter Base Price (USD): ");

		if (basePrice < 0.0) {
			cout << "Price Cannot Be Negative.\n";
		}

	} while (basePrice < 0.0);


	if (isUpdate) {

		m_Manager.UpdateShowtime(id, movieID, roomID, date, startTime, duration, basePrice);
	}
	else {

		m_Manager.AddShowtime( id, movieID, roomID, date, startTime, duration, basePrice);
	}

	m_IsDirty = true;

	ClearScreen();

	if (isUpdate) {
		cout << "\nShowtime Updated Successfully.\n";
	}
	else {
		cout << "\nShowtime Added Successfully.\n";
	}

	cout << "\n----------------------------\n";

	//ko dung showtime ban dau da tao vi
	// Update dung swap voi 1 array tam nen da co 1 vung nho khac
	// Add dung pushback co the cap lai vung nho khac

	const CShowtime* result = m_Manager.FindShowtimeById(id);

	if (result != nullptr) {
		result->PrintInfo();
	}
}

void CCinemaApp::HandleRemoveShowtime()
{
	cout << "\n===== REMOVE SHOWTIME =====\n\n";

	CMyString id = InputString("Enter Showtime ID: ");

	const CShowtime* showtime = m_Manager.FindShowtimeById(id);

	if (showtime == nullptr) {
		cout << "SHowtime Not Found.\n";
		return;
	}

	cout << "\n----------------------------\n";

	showtime->PrintInfo();

	if (!InputYesNo("\nConfirming Removing This Showtime? (Y/N): ")) {
		cout << "Removal Cancelled.\n";
		return;
	}

	m_Manager.RemoveShowtime(id);
	
	m_IsDirty = true;

	cout << "\nShowtime Removed Successfully.\n";
}

void CCinemaApp::HandleFindShowtime()
{
	cout << "\n===== FIND SHOWTIME =====\n\n";

	CMyString id = InputString("Enter Showtime ID: ");

	const CShowtime* showtime = m_Manager.FindShowtimeById(id);

	if (showtime == nullptr) {
		cout << "SHowtime Not Found.\n";
		return;
	}

	cout << "\n----------------------------\n";

	showtime->PrintInfo();
}

void CCinemaApp::HandlePrintShowtimeSeatMap()
{
	cout << "\n===== SHOWTIME SEAT MAP =====\n\n";

	CMyString id = InputString("Enter Showtime ID: ");

	m_Manager.PrintShowtimeSeatMap(id);
}

void CCinemaApp::HandleSortShowtimes()
{
	cout << "\n===== SORT SHOWTIMES =====\n\n";

	m_Manager.SortShowtimesByStartTime();
	m_IsDirty = true;

	cout << "Showtimes Sorted Successfully.\n";

	cout << "\n----------------------------\n";

	m_Manager.PrintAllShowtimes();
}

void CCinemaApp::HandleBookTicket()
{
	cout << "\n===== BOOK TICKET =====\n\n";

	if (m_Manager.GetCustomerCount() == 0 || m_Manager.GetMovieCount() == 0) {
		cout << "\nNo Customers Or Movies Available.\n";
		return;
	}

	CMyString ticketID = InputString("Enter Ticket ID: ");

	if (m_Manager.FindTicketById(ticketID) != nullptr) {
		cout << "\nTicket ID Already exists.\n";
		return;
	}

	cout << "\n----------------------------\n";

	CMyString customerID = InputString("\nEnter Customer ID: ");

	const CCustomer* customer = m_Manager.FindCustomerById(customerID);

	if (customer == nullptr) {
		cout << "\nCustomer Not Found.\n";
		cout << "Please Return To Main Menu To Register.\n";
		return;
	}

	ClearScreen();

	cout << "\n===== SELECT MOVIE =====\n\n";

	m_Manager.PrintAllMovies();

	CMyString movieID = InputString("\nEnter Movie ID: ");

	const CMovie* movie = m_Manager.FindMovieById(movieID);

	if (movie == nullptr) {
		cout << "\nMovie Not Found.\n";
		return;
	}

	ClearScreen();

	cout << "\n===== SELECT SHOWTIME =====\n\n";

	if (!m_Manager.PrintAvailableShowtimesByMovie(movieID)) {
		return;
	}

	CMyString showtimeID = InputString("\nEnter Showtime ID: ");

	const CShowtime* showtime = m_Manager.FindShowtimeById(showtimeID);

	if (showtime == nullptr) {
		cout << "\nShowtime Not Found.\n";
		return;
	}

	if (showtime->GetMovieId() != movie->GetId()) {
		cout << "\nShowtime Does Not Belong To Selected Movie.\n";
		return;
	}

	if (showtime->IsFull()) {
		cout << "\nShowtime Is Full.\n";
		return;
	}

	ClearScreen();

	cout << "\n===== SELECT SEAT =====\n\n";

	cout << "Movie: " << movie->GetTitle() << '\n';
	cout << "Showtime: " << showtime->GetId() << '\n';
	cout << "Room: " << showtime->GetRoomId() << "\n\n";

	showtime->PrintSeatMap();
	cout << '\n';

	int row, col;
	InputSeatPosition(showtime->GetRows(), showtime->GetCols(), row, col);

	CSeat seat = showtime->GetSeat(row, col);

	if (seat.IsBooked()) {
		cout << "\nSeat Is Already Booked.\n";
		return;
	}

	CMyString type = "STANDARD";
	double vipFee = 0.0;
	bool studentVerified = false;

	if (seat.IsVIP()) {
		type = "VIP";

		do {
			vipFee = InputDouble("\nEnter VIP Fee (USD): ");

			if (vipFee < 0) cout << "\nVIP Fee Cannot Be Negative.\n";
		} while (vipFee < 0);
	}
	else {
		cout << "\n1. Standard Ticket";
		cout << "\n2. Student Ticket\n";

		int choice = InputInt("\nEnter Ticket Type: ", 1, 2);

		if (choice == 2) {
			type = "STUDENT";

			studentVerified = InputYesNo("\nHas Student ID Been Verified? (Y/N): ");

			if (!studentVerified) {
				cout << "Student Verification Required.\n";
				return;
			}
		}
	}

	ClearScreen();

	cout << "\n===== PAYMENT =====\n";

	double basePrice = showtime->GetBasePrice();
	double glassesFee = movie->GetSurcharge();

	if (type == "STANDARD") {
		CStandardTicket preview(
			ticketID, customerID, showtimeID,
			row, col, basePrice, glassesFee
		);

		m_Manager.PrintTicket(preview, true);
	}
	else if (type == "VIP") {
		CVIPTicket preview(
			ticketID, customerID, showtimeID,
			row, col, basePrice, glassesFee, vipFee
		);

		m_Manager.PrintTicket(preview, true);
	}
	else {
		CStudentTicket preview(
			ticketID, customerID, showtimeID,
			row, col, basePrice, glassesFee
		);

		m_Manager.PrintTicket(preview, true);
	}

	if (!InputYesNo("\nConfirm Payment? (Y/N): ")) {
		cout << "Booking Cancelled.\n";
		return;
	}

	const CTicket* ticket = m_Manager.BookTicket(
		ticketID, customerID, showtimeID,
		row, col, type, vipFee, studentVerified
	);
	m_IsDirty = true;

	ClearScreen();
	
	cout << "\n===== BOOKING SUCCESSFUL =====\n\n";

	m_Manager.PrintTicket(*ticket);
}

void CCinemaApp::HandleCancelTicket()
{
	cout << "\n===== CANCEL TICKET =====\n\n";

	CMyString id = InputString("Enter Ticket ID: ");

	const CTicket* ticket = m_Manager.FindTicketById(id);

	if (ticket == nullptr) {
		cout << "\nTicket Not Found.\n";
		return;
	}

	if (ticket->IsCancelled()) {
		cout << "\nTicket Is Already Cancelled.\n";
		return;
	}

	cout << "\n----------------------------\n";

	m_Manager.PrintTicket(*ticket);

	double refund = ticket->CalculatePrice();

	cout << "\nRefund Amount: ";
	PrintUSD(cout, refund);

	if (!InputYesNo("\nConfirm Cancellation? (Y/N): ")) {
		cout << "\nCancellation Aborted.\n";
		return;
	}

	m_Manager.CancelTicket(id);
	m_IsDirty = true;

	ClearScreen();

	cout << "\nTicket Cancelled Successfully.\n";

	cout << "\n----------------------------\n";

	m_Manager.PrintTicket(*ticket);

	cout << "\nRefund Amount: ";
	PrintUSD(cout, refund);
}

void CCinemaApp::HandleFindTicket()
{
	cout << "\n===== FIND TICKET =====\n\n";

	CMyString id = InputString("Enter Ticket ID: ");

	const CTicket* ticket = m_Manager.FindTicketById(id);

	if (ticket == nullptr) {
		cout << "\nTicket Not Found.\n";
		return;
	}

	cout << "\nTicket Found.\n";

	m_Manager.PrintTicket(*ticket);
}

void CCinemaApp::HandleRevenueByMovie() const
{
	cout << "\n===== REVENUE BY MOVIE =====\n";

	if (m_Manager.GetMovieCount() == 0) {
		cout << "No Movies Found.\n";
		return;
	}

	m_Manager.PrintAllMovies();

	CMyString id = InputString("\nEnter Movie ID: ");

	const CMovie* movie = m_Manager.FindMovieById(id);

	if (movie == nullptr) {
		cout << "\nMovie Not Found.\n";
		return;
	}

	double revenue = m_Manager.CalculateMovieRevenue(movie->GetId());

	cout << "\n----------------------------\n";

	cout << "\nMovie: " << movie->GetTitle() << " (" << movie->GetFormat() << ")\n";
	cout << "\nNet Revenue: ";
	PrintUSD(cout, revenue);
}

void CCinemaApp::HandleRevenueByShowtime() const
{
	cout << "\n===== REVENUE BY SHOWTIME =====\n";

	if (m_Manager.GetShowtimeCount() == 0) {
		cout << "No Showtimes Found.\n";
		return;
	}

	m_Manager.PrintAllShowtimes();

	CMyString id = InputString("\nEnter Showtime ID: ");

	const CShowtime* showtime = m_Manager.FindShowtimeById(id);

	if (showtime == nullptr) {
		cout << "Showtime Not Found.\n";
		return;
	}

	const CMovie* movie = m_Manager.FindMovieById(showtime->GetMovieId());

	if (movie == nullptr) {
		throw std::logic_error("Referenced Movie Not Found");
	}

	double revenue = m_Manager.CalculateShowtimeRevenue(showtime->GetId());

	cout << "\n----------------------------\n";

	cout << "\nShowtime ID: " << showtime->GetId() << '\n';
	cout << "Movie: " << movie->GetTitle() << '\n';
	cout << "Date: " << showtime->GetDate() << '\n';
	cout << "Start Time: " << showtime->GetStartTime() << '\n';

	cout << "\nNet Revenue: ";
	PrintUSD(cout, revenue);
}







#pragma once
#include "CCinemaManager.h"

class CCinemaApp
{
private:
    CCinemaManager m_Manager;

    //Flag de xem da co j thay doi so vs file da luu chx?
    bool m_IsDirty; 

    

    void ClearScreen() const;

    bool Initialize();
    void PrintMainMenu() const;
    bool HandleExit();



    void CustomerMenu();
    void StaffMenu();
    void MovieMenu();
    void RoomMenu();
    void ShowtimeMenu();
    void TicketMenu();
    void RevenueMenu();



    void HandleAddCustomer();
    void HandleUpdateCustomer();
    void HandleRemoveCustomer();
    void HandleFindCustomer();
    void HandleSortCustomers();



    Shift InputShift() const;
    void HandleAddStaff();
    void HandleUpdateStaff();
    void HandleRemoveStaff();
    void HandleUpdateStaffShift();
    void HandleFindStaff();



    void HandleAddMovie();
    void HandleUpdateMovie();
    void HandleRemoveMovie();
    void HandleFindMovie();
    void HandleSearchMovie();
    void HandleSortMovie();



    void HandleAddRoom();
    void HandleRemoveRoom();
    void HandleSetVIPSeat();
    void HandleFindRoom();
    void HandlePrintRoomSeatMap();
    void InputSeatPosition(int rows, int cols, int& row, int& col) const;



    CMyString InputDate() const;
    CMyString InputTime() const;
    void HandleAddOrUpdateShowtime(bool isUpdate);
    void HandleRemoveShowtime();
    void HandleFindShowtime();
    void HandlePrintShowtimeSeatMap();
    void HandleSortShowtimes();



    void HandleBookTicket();
    void HandleCancelTicket();
    void HandleFindTicket();



    void HandleRevenueByMovie() const;
    void HandleRevenueByShowtime() const;



    bool HandleSave();
    bool HandleLoad();

public:
    CCinemaApp();

    void Run();
};
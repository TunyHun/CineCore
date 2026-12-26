#include "SeatMapUtils.h"
#include <iostream>
#include <iomanip>

using namespace std;

void PrintSeatGrid(const CMyMatrix<CSeat>& seats)
{
    cout << "\n===== SCREEN =====\n\n";

    cout << "   ";

    for (int c = 0; c < seats.GetCols(); c++) {
        cout << setw(2)
            << c + 1 << ' ';
    }
    cout << '\n';

    for (int r = 0; r < seats.GetRows(); r++) {
        cout << static_cast<char>('A' + r) << "  ";

        for (int c = 0; c < seats.GetCols(); c++) {
            cout << '[' << seats.GetAt(r, c).GetSymbol() << ']';
        }
        cout << '\n';
    }

    cout << "\n[O] Standard seat\n";
    cout << "[V] VIP seat\n";
    cout << "[X] Booked seat\n";
}
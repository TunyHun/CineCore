#include "CCinemaApp.h"

#include <iostream>
#include <exception>

using namespace std;

int main()
{
    try {

        CCinemaApp app;

        app.Run();
    }
    catch (const exception& e) {

        cerr << "Fatal Error: " << e.what() << '\n';

        return 1;
    }

    return 0;
}
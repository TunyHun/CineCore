#include "C2DMovie.h"
#include "CMyArray.h"
#include <stdexcept>

C2DMovie::C2DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration)
	: CMovie(id, title, genre, duration)
{
}

CMyString C2DMovie::GetFormat() const
{
	return "2D";
}

double C2DMovie::GetSurcharge() const
{
	return 0.0;
}

CMyString C2DMovie::ToFileString() const
{
    if (GetId().Length() == 0) {
        throw std::logic_error("Movie Has Not Been Initialized");
    }

    return GetFormat() + "|"
        + GetId() + "|"
        + GetTitle() + "|"
        + GetGenre() + "|"
        + CMyString::FromInt(GetDuration());
}

void C2DMovie::FromFileString(const CMyString& data)
{
    CMyArray<CMyString> fields = data.Split('|');

    if (fields.GetSize() != 5) {
        throw std::invalid_argument("Invalid 2D Movie Data");
    }

    if (fields[0] != "2D") {
        throw std::invalid_argument("Invalid Movie Format");
    }

    int duration = fields[4].ToInt();

    C2DMovie temp(
        fields[1],
        fields[2],
        fields[3],
        duration
    );

    *this = temp;
}


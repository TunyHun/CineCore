#include "CMovie.h"
#include "MoneyUtils.h"

#include <stdexcept>
#include <iostream>

CMovie::CMovie() : m_Duration(0)
{
}

CMovie::CMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration)
	: m_Duration(0)
{
	SetId(id);
	SetTitle(title);
	SetGenre(genre);
	SetDuration(duration);
}

void CMovie::SetId(const CMyString& id)
{
    CMyString temp = id.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty Movie ID");
    }

    for (int i = 0; i < temp.Length(); i++) {

        char ch = temp[i];

        bool isDigit = (ch >= '0' && ch <= '9');
        bool isUpper = (ch >= 'A' && ch <= 'Z');
        bool isLower = (ch >= 'a' && ch <= 'z');

        if (!isDigit && !isUpper && !isLower) {
            throw std::invalid_argument(
                "Invalid movie ID"
            );
        }
    }

    m_Id = temp.ToUpper();
}

const CMyString& CMovie::GetId() const
{
    return m_Id;
}


const CMyString& CMovie::GetTitle() const
{
    return m_Title;
}


const CMyString& CMovie::GetGenre() const
{
    return m_Genre;
}


int CMovie::GetDuration() const
{
    return m_Duration;
}

void CMovie::SetTitle(const CMyString& title)
{
    CMyString temp = title.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty Movie Title");
    }

    if (temp.HasEmbeddedNull() || 
        temp.Find("|") != -1 ||
        temp.Find("\n") != -1 ||
        temp.Find("\r") != -1) {

        throw std::invalid_argument("Invalid Movie Title");
    }

    m_Title = temp;
}

void CMovie::SetGenre(const CMyString& genre)
{
    CMyString temp = genre.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty Movie Genre");
    }

    if (temp.HasEmbeddedNull() || 
        temp.Find("|") != -1 ||
        temp.Find("\n") != -1 ||
        temp.Find("\r") != -1) {

        throw std::invalid_argument("Invalid Movie Genre");
    }

    m_Genre = temp;
}

void CMovie::SetDuration(int duration)
{
    if (duration <= 0) {
        throw std::invalid_argument("Invalid Movie Duration");
    }

    m_Duration = duration;
}

void CMovie::PrintInfo() const
{
    std::cout << "Movie ID: " << m_Id << '\n';
    std::cout << "Title: " << m_Title << '\n';
    std::cout << "Genre: " << m_Genre << '\n';
    std::cout << "Duration: " << m_Duration << " minutes\n";
    std::cout << "Format: " << GetFormat() << '\n';
    std::cout << "Surcharge: ";
    PrintUSD(std::cout, GetSurcharge());
}


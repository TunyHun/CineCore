#include "C3DMovie.h"
#include "CMyArray.h"
#include <iostream>
#include <stdexcept>
#include <cmath>

C3DMovie::C3DMovie() : m_GlassesFee(0)
{
}

C3DMovie::C3DMovie(const CMyString& id, const CMyString& title, const CMyString& genre,
	int duration, double glassesFee, const CMyString& audioFormat)
	: CMovie(id, title, genre, duration), m_GlassesFee(0)
{
	SetGlassesFee(glassesFee);
	SetAudioFormat(audioFormat);
}

double C3DMovie::GetGlassesFee() const
{
	return m_GlassesFee;
}

const CMyString& C3DMovie::GetAudioFormat() const
{
	return m_AudioFormat;
}

CMyString C3DMovie::GetFormat() const
{
	return "3D";
}

double C3DMovie::GetSurcharge() const
{
	return m_GlassesFee;
}

void C3DMovie::SetGlassesFee(double glassesFee)
{
	if (!std::isfinite(glassesFee) || glassesFee < 0) {
		throw std::invalid_argument("Invalid Glasses Fee");
	}

	m_GlassesFee = glassesFee;
}

void C3DMovie::SetAudioFormat(const CMyString& audioFormat)
{
    CMyString temp = audioFormat.Trim();

    if (temp.Length() == 0) {
        throw std::invalid_argument("Empty Audio Format");
    }

    if (temp.HasEmbeddedNull() || 
        temp.Find("|") != -1 ||
        temp.Find("\n") != -1 ||
        temp.Find("\r") != -1) {

        throw std::invalid_argument("Invalid Audio Format");
    }

    m_AudioFormat = temp;
}

void C3DMovie::PrintInfo() const
{
	CMovie::PrintInfo();
	std::cout << "Audio Format: " << m_AudioFormat << "\n";
}

CMyString C3DMovie::ToFileString() const
{
    if (GetId().Length() == 0) {
        throw std::logic_error("Movie Has Not Been Initialized");
    }

    return GetFormat() + "|"
        + GetId() + "|"
        + GetTitle() + "|"
        + GetGenre() + "|"
        + CMyString::FromInt(GetDuration()) + "|"
        + CMyString::FromDouble(m_GlassesFee) + "|"
        + m_AudioFormat;
}

void C3DMovie::FromFileString(const CMyString& data)
{
    CMyArray<CMyString> fields = data.Split('|');

    if (fields.GetSize() != 7) {
        throw std::invalid_argument("Invalid 3D Movie Data");
    }

    if (fields[0] != "3D") {
        throw std::invalid_argument("Invalid Movie Format");
    }

    int duration = fields[4].ToInt();
    double glassesFee = fields[5].ToDouble();

    C3DMovie temp(
        fields[1],
        fields[2],
        fields[3],
        duration,
        glassesFee,
        fields[6]
    );

    *this = temp;
}


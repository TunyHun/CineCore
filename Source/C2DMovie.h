#pragma once
#include "CMovie.h"

class C2DMovie : public CMovie
{
public:
	C2DMovie() = default;
	C2DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration);
	
	~C2DMovie() = default;

	CMyString GetFormat() const override;
	double GetSurcharge() const override;

	CMyString ToFileString() const override;
	void FromFileString(const CMyString& data) override;
};
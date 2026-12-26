#pragma once

#include "CMovie.h"

class C3DMovie : public CMovie {
private:
	double m_GlassesFee;
	CMyString m_AudioFormat;

public:
	C3DMovie();
	C3DMovie(const CMyString& id, const CMyString& title, const CMyString& genre,
		int duration, double glassesFee, const CMyString& audioFormat);

	~C3DMovie() = default;

	double GetGlassesFee() const;
	const CMyString& GetAudioFormat() const;

	CMyString GetFormat() const override;
	double GetSurcharge() const override;

	void SetGlassesFee(double glassesFee);
	void SetAudioFormat(const CMyString& audioFormat);

	void PrintInfo() const override;

	CMyString ToFileString() const override;
	void FromFileString(const CMyString& data) override;
};
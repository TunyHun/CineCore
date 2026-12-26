#pragma once

#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CMovie : public IPrintable, public ISerializable {
private:
	CMyString m_Id;
	CMyString m_Title;
	CMyString m_Genre;
	int m_Duration;

	void SetId(const CMyString& id);

protected:
	CMovie(const CMovie& other) = default;
	CMovie& operator=(const CMovie& other) = default;

public:
	CMovie();
	CMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration);

	virtual ~CMovie() = default;

	const CMyString& GetId() const;
	const CMyString& GetTitle() const;
	const CMyString& GetGenre() const;
	int GetDuration() const;

	void SetTitle(const CMyString& title);
	void SetGenre(const CMyString& genre);
	void SetDuration(int duration);

	virtual CMyString GetFormat() const = 0;
	virtual double GetSurcharge() const = 0;

	void PrintInfo() const override;


};
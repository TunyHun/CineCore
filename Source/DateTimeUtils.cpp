#include "DateTimeUtils.h"
#include <stdexcept>

bool IsLeapYear(int year)
{
	return (year % 400 == 0) ||
		(year % 4 == 0 && year % 100 != 0);
}

int DaysInMonth(int month, int year)
{
	if (year < 1) {
		throw std::invalid_argument("Invalid Year");
	}

	switch (month) {
	case 1:
	case 3:
	case 5:
	case 7:
	case 8:
	case 10:
	case 12:
		return 31;

	case 4:
	case 6:
	case 9:
	case 11:
		return 30;

	case 2:
		return IsLeapYear(year) ? 29 : 28;

	default:
		throw std::invalid_argument("Invalid Month");
	}
}

static int ReadDigits(const CMyString& str, int start, int count)
{
	int  value = 0;
	
	for (int i = 0; i < count; i++) {
		char ch = str[start + i];
		if (ch < '0' || ch > '9') return -1;
		value = value * 10 + (ch - '0');
	}

	return value;
}

bool IsValidDate(const CMyString& date)
{
	//format: yyyy-mm-dd

	if (date.Length() != 10) return false;
	if (date[4] != '-' || date[7] != '-') return false;

	int year = ReadDigits(date, 0, 4);
	int month = ReadDigits(date, 5, 2);
	int day = ReadDigits(date, 8, 2);

	if (year < 1) return false;
	if (month < 1 || month > 12) return false;
	if (day < 1 || day > DaysInMonth(month, year)) return false;

	return true;
}

bool IsValidTime(const CMyString& time)
{
	//format: HH:MM

	if (time.Length() != 5) return false;
	if (time[2] != ':') return false;

	int hour = ReadDigits(time, 0, 2);
	int minute = ReadDigits(time, 3, 2);

	if (hour < 0 || hour > 23) return false;
	if (minute < 0 || minute > 59) return false;

	return true;
}

int TimeToMinutes(const CMyString& time)
{
	if (!IsValidTime(time)) {
		throw std::invalid_argument("Invalid Time");
	}

	int hour = ReadDigits(time, 0, 2);
	int minute = ReadDigits(time, 3, 2);

	return hour * 60 + minute;
}

long long DateToDayNumber(const CMyString& date)
{
	if (!IsValidDate(date)) {
		throw std::invalid_argument("Invalid Date");
	}

	int year = ReadDigits(date, 0, 4);
	int month = ReadDigits(date, 5, 2);
	int day = ReadDigits(date, 8, 2);

	long long y = year - 1;

	long long res = 365LL * y + y / 4 - y / 100 + y / 400;

	for (int i = 1; i < month; i++) {
		res += DaysInMonth(i, year);
	}

	res += day - 1;

	return res;
}

long long DateTimeToMinutes(const CMyString& date, const CMyString& time)
{
	return DateToDayNumber(date) * 1440LL + TimeToMinutes(time);
}



#pragma once

#include "CMyString.h"

bool IsLeapYear(int year);

int DaysInMonth(int month, int year);

bool IsValidDate(const CMyString& date);

bool IsValidTime(const CMyString& time);

int TimeToMinutes(const CMyString& time);

long long DateToDayNumber(const CMyString& date);

long long DateTimeToMinutes(const CMyString& date, const CMyString& time);
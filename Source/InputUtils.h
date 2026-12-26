#pragma once

#include "CMyString.h"
#include <stdexcept>

class InputEnded : public std::runtime_error
{
public:
    InputEnded() : std::runtime_error("Input Stream Ended") {}
};

CMyString InputString(const CMyString& prompt);

int InputInt(const CMyString& prompt);

int InputInt(const CMyString& prompt, int minValue, int maxValue);

double InputDouble(const CMyString& prompt);

bool InputYesNo(const CMyString& prompt);

void Pause();
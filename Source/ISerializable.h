#pragma once
#include "CMyString.h"

class ISerializable {
public:
	virtual CMyString ToFileString() const = 0;

	virtual void FromFileString(const CMyString& data) = 0;

	virtual ~ISerializable() = default;
};
#pragma once

class IPrintable {
public:
	virtual void PrintInfo() const = 0;

	virtual ~IPrintable() = default;
};

#pragma once

class CSeat {
private:
	bool m_IsVIP;
	bool m_IsBooked;

public:
	CSeat();
	explicit CSeat(bool isVIP);

	~CSeat() = default;

	bool IsVIP() const;
	bool IsBooked() const;

	void SetVIP(bool isVIP);

	void Book();
	void CancelBook();

	char GetSymbol() const;
};
#pragma once
#include "CTicket.h"

class CStandardTicket : public CTicket {
public:
	CStandardTicket();
    CStandardTicket(
        const CMyString& id,
        const CMyString& customerId,
        const CMyString& showtimeId,
        int row,
        int col,
        double basePrice,
        double glassesFee = 0.0
    );
    ~CStandardTicket() = default;

    double CalculatePrice() const override;
    CMyString GetType() const override;

    void PrintInfo() const override;

    CMyString ToFileString() const override;
    void FromFileString(const CMyString& data) override;
};
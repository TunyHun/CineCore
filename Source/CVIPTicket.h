#pragma once
#include "CTicket.h"

class CVIPTicket : public CTicket
{
private:
	double m_VIPFee;

public:
	CVIPTicket();
    CVIPTicket(
        const CMyString& id,
        const CMyString& customerId,
        const CMyString& showtimeId,
        int row,
        int col,
        double basePrice,
        double glassesFee,
        double vipFee
    );
    ~CVIPTicket() = default;

    double GetVIPFee() const;

    double CalculatePrice() const override;

    CMyString GetType() const override;

    void PrintInfo() const override;

    CMyString ToFileString() const override;

    void FromFileString(const CMyString& data) override;
};
#pragma once

#include "CTicket.h"

class CStudentTicket : public CTicket
{
private:
    static constexpr double DISCOUNT_RATE = 0.20;

public:
    CStudentTicket();

    CStudentTicket(
        const CMyString& id,
        const CMyString& customerId,
        const CMyString& showtimeId,
        int row,
        int col,
        double basePrice,
        double glassesFee = 0.0
    );

    ~CStudentTicket() override = default;

    static double GetDiscountRate();

    double GetDiscountAmount() const;

    double CalculatePrice() const override;

    CMyString GetType() const override;

    void PrintInfo() const override;

    CMyString ToFileString() const override;

    void FromFileString(const CMyString& data) override;
};
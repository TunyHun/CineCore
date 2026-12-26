#pragma once

#include <ostream>
#include <iomanip>

class StreamFormatGuard
{
private:
    std::ostream& m_Out;
    std::ios::fmtflags m_Flags;
    std::streamsize m_Precision;

public:
    explicit StreamFormatGuard(std::ostream& out)
        : m_Out(out), m_Flags(out.flags()), m_Precision(out.precision())
    {
    }

    StreamFormatGuard(const StreamFormatGuard&) = delete;

    StreamFormatGuard& operator=(const StreamFormatGuard&) = delete;

    ~StreamFormatGuard()
    {
        m_Out.flags(m_Flags);
        m_Out.precision(m_Precision);
    }
};

inline void PrintUSD(std::ostream& out, double amount)
{
    StreamFormatGuard guard(out);

    out << std::fixed << std::setprecision(2)
        << amount << " USD\n";
}
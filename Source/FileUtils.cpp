#include "FileUtils.h"

bool ReadLine(std::istream& in, CMyString& line)
{
    CMyArray<char> buffer;
    char ch;
    bool readAny = false;

    while (in.get(ch)) {

        readAny = true;

        if (ch == '\n') break;

        if (ch == '\0') {
            throw std::runtime_error("Invalid Null Character In Input");
        }

        buffer.PushBack(ch);
    }

    if (in.bad() || (in.fail() && !in.eof())) {
        throw std::runtime_error("Error Reading Stream");
    }

    if (!readAny) return false;

    if (!buffer.IsEmpty() && buffer[buffer.GetSize() - 1] == '\r')
    {
        buffer.PopBack();
    }

    buffer.PushBack('\0');

    line = CMyString(&buffer[0]);

    return true;
}



void WriteLine(std::ostream& out, const CMyString& line)
{
    for (int i = 0; i < line.Length(); i++) {
        if (line[i] == '\n' || line[i] == '\r' || line[i] == '\0') {
            throw std::invalid_argument("Invalid Character In Line");
        }
    }

    out << line << '\n';

    if (!out) {
        throw std::runtime_error("Error Writing Stream");
    }
}

const ISerializable& AsSerializable(const ISerializable& item)
{
    return item;
}

const ISerializable& AsSerializable(const ISerializable* item)
{
    if (item == nullptr) {
        throw std::logic_error("Null Serializable Pointer");
    }

    return *item;
}

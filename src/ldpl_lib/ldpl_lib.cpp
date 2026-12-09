#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <thread>
#include <mutex>
#include <iomanip>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <sys/wait.h>

#define NVM_FLOAT_EPSILON 0.00000001
#define CRLF "\n"

#define ldpl_number LdplNumber
#define ldpl_vector ldpl_map
#define ldpl_text graphemedText
#define ldpl_list ldpl_list

using namespace std;

// To find the global variables search for "Global, internal use variables"

// -------------------------------------------------------

#ifndef LDPL_NUMBER
#define LDPL_NUMBER
#include <iostream>
#include <cmath>
#include "BigInt.hpp"

class graphemedText;

class LdplNumber
{
private:
    bool isInteger = false;
    double floatingValue;
    BigInt integerValue;

public:
    // Constructors
    LdplNumber()
    {
        integerValue = 0;
        isInteger = true;
    }
    LdplNumber(double v)
    {
        floatingValue = v;
        isInteger = false;
    }
    LdplNumber(int v)
    {
        integerValue = v;
        isInteger = true;
    }
    LdplNumber(long v)
    {
        integerValue = v;
        isInteger = true;
    }
    LdplNumber(size_t v)
    {
        integerValue = v;
        isInteger = true;
    }
    LdplNumber(long long v)
    {
        integerValue = v;
        isInteger = true;
    }
    LdplNumber(BigInt v)
    {
        integerValue = v;
        isInteger = true;
    }
    LdplNumber(const char *v);
    LdplNumber(string v);
    LdplNumber(graphemedText v);

    // Copy constructor
    LdplNumber(const LdplNumber &other)
    {
        isInteger = other.isInteger;
        if (other.isInteger)
        {
            integerValue = other.integerValue;
        }
        else
        {
            floatingValue = other.floatingValue;
        }
    }

    // Assignment operator
    LdplNumber &operator=(const LdplNumber &other)
    {

        if (this != &other)
        {
            isInteger = other.isInteger;
            if (isInteger)
            {
                integerValue = other.integerValue;
            }
            else
            {
                floatingValue = other.floatingValue;
            }
        }
        return *this;
    }

    // Arithmetic operators
    LdplNumber operator+(const LdplNumber &other) const
    {
        if (isInteger && other.isInteger)
        {
            return LdplNumber(integerValue + other.integerValue);
        }
        else if (!isInteger && !other.isInteger)
        {
            return LdplNumber(floatingValue + other.floatingValue);
        }
        else
        {
            if (isInteger)
            {
                return LdplNumber(integerValue.to_long_long() + other.floatingValue);
            }
            else
            {
                return LdplNumber(floatingValue + other.integerValue.to_long_long());
            }
        }
    }

    LdplNumber operator-(const LdplNumber &other) const
    {
        if (isInteger && other.isInteger)
        {
            return LdplNumber(integerValue - other.integerValue);
        }
        else if (!isInteger && !other.isInteger)
        {
            return LdplNumber(floatingValue - other.floatingValue);
        }
        else
        {
            if (isInteger)
            {
                return LdplNumber(integerValue.to_long_long() - other.floatingValue);
            }
            else
            {
                return LdplNumber(floatingValue - other.integerValue.to_long_long());
            }
        }
    }

    LdplNumber operator*(const LdplNumber &other) const
    {
        if (isInteger && other.isInteger)
        {
            return LdplNumber(integerValue * other.integerValue);
        }
        else if (!isInteger && !other.isInteger)
        {
            return LdplNumber(floatingValue * other.floatingValue);
        }
        else
        {
            if (isInteger)
            {
                return LdplNumber(integerValue.to_long_long() * other.floatingValue);
            }
            else
            {
                return LdplNumber(floatingValue * other.integerValue.to_long_long());
            }
        }
    }

    LdplNumber operator/(const LdplNumber &other) const
    {
        if ((other.isInteger && other.integerValue == 0) || (!other.isInteger && other.floatingValue == 0))
        {
            throw std::runtime_error("LDPL Error: Division by zero");
        }

        if (isInteger && other.isInteger)
        {
            return LdplNumber((double)integerValue.to_long_long() / (double)other.integerValue.to_long_long());
        }
        else if (!isInteger && !other.isInteger)
        {
            return LdplNumber(floatingValue / other.floatingValue);
        }
        else
        {
            if (isInteger)
            {
                return LdplNumber(integerValue.to_long_long() / other.floatingValue);
            }
            else
            {
                return LdplNumber(floatingValue / other.integerValue.to_long_long());
            }
        }
    }

    LdplNumber operator%(const LdplNumber &other) const
    {
        if ((other.isInteger && other.integerValue == 0) || (!other.isInteger && other.floatingValue == 0))
        {
            throw std::runtime_error("LDPL Error: Modulo by zero");
        }

        if (isInteger && other.isInteger)
        {
            return LdplNumber(integerValue % other.integerValue);
        }
        else if (!isInteger && !other.isInteger)
        {
            return LdplNumber((long long)floor(floatingValue) % (long long)floor(other.floatingValue));
        }
        else
        {
            if (isInteger)
            {
                return LdplNumber(integerValue % (long long)floor(other.floatingValue));
            }
            else
            {
                return LdplNumber(static_cast<long long>(floatingValue) % other.integerValue.to_long_long());
            }
        }
    }

    // Unary operators
    LdplNumber operator+() const
    {
        return *this;
    }

    LdplNumber operator-() const
    {
        if (isInteger)
        {
            return LdplNumber(-integerValue);
        }
        else
        {
            return LdplNumber(-floatingValue);
        }
    }

    // Compound assignment operators
    LdplNumber &operator+=(const LdplNumber &other)
    {
        if (isInteger && other.isInteger)
        {
            integerValue += other.integerValue;
        }
        else if (!isInteger && !other.isInteger)
        {
            floatingValue += other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                isInteger = false;
                floatingValue = integerValue.to_long_long() + other.floatingValue;
            }
            else
            {
                floatingValue = floatingValue + other.integerValue.to_long_long();
            }
        }
        return *this;
    }

    LdplNumber &operator-=(const LdplNumber &other)
    {
        if (isInteger && other.isInteger)
        {
            integerValue -= other.integerValue;
        }
        else if (!isInteger && !other.isInteger)
        {
            floatingValue -= other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                isInteger = false;
                floatingValue = integerValue.to_long_long() - other.floatingValue;
            }
            else
            {
                floatingValue = floatingValue - other.integerValue.to_long_long();
            }
        }
        return *this;
    }

    LdplNumber &operator*=(const LdplNumber &other)
    {
        if (isInteger && other.isInteger)
        {
            integerValue *= other.integerValue;
        }
        else if (!isInteger && !other.isInteger)
        {
            floatingValue *= other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                isInteger = false;
                floatingValue = integerValue.to_long_long() * other.floatingValue;
            }
            else
            {
                floatingValue = floatingValue * other.integerValue.to_long_long();
            }
        }
        return *this;
    }

    LdplNumber &operator/=(const LdplNumber &other)
    {
        if ((other.isInteger && other.integerValue == 0) || (!other.isInteger && other.floatingValue == 0))
        {
            throw std::runtime_error("LDPL Error: Division by zero");
        }
        if (isInteger && other.isInteger)
        {
            isInteger = false;
            floatingValue = (double)integerValue.to_long_long() / (double)other.integerValue.to_long_long();
        }
        else if (!isInteger && !other.isInteger)
        {
            floatingValue /= other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                isInteger = false;
                floatingValue = integerValue.to_long_long() / other.floatingValue;
            }
            else
            {
                floatingValue = floatingValue / other.integerValue.to_long_long();
            }
        }
        return *this;
    }

    // Increment and decrement operators
    LdplNumber &operator++()
    { // Prefix increment
        if (isInteger)
        {
            ++integerValue;
        }
        else
        {
            ++floatingValue;
        }
        return *this;
    }

    LdplNumber operator++(int)
    { // Postfix increment
        LdplNumber temp = *this;
        if (isInteger)
        {
            ++integerValue;
        }
        else
        {
            ++floatingValue;
        }
        return temp;
    }

    LdplNumber &operator--()
    { // Prefix decrement
        if (isInteger)
        {
            --integerValue;
        }
        else
        {
            --floatingValue;
        }
        return *this;
    }

    LdplNumber operator--(int)
    { // Postfix decrement
        LdplNumber temp = *this;
        if (isInteger)
        {
            --integerValue;
        }
        else
        {
            --floatingValue;
        }
        return temp;
    }

    // Comparison operators
    bool operator==(const LdplNumber &other) const
    {
        if (isInteger && other.isInteger)
        {
            return integerValue == other.integerValue;
        }
        else if (!isInteger && !other.isInteger)
        {
            return floatingValue == other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                // For these to be equal, the other floating value must be equal to its integer value
                if (other.floatingValue - floor(other.floatingValue) < NVM_FLOAT_EPSILON)
                {
                    // and equal to the integer value of this number
                    BigInt otherIntegerValue = (long long)floor(other.floatingValue);
                    return integerValue == otherIntegerValue;
                }
                else
                {
                    return false;
                }
            }
            else
            {
                // For these to be equal, this floating value must be equal to its integer value
                if (floatingValue - floor(floatingValue) < NVM_FLOAT_EPSILON)
                {
                    // and equal to the integer value of the other number
                    BigInt otherIntegerValue = (long long)floor(floatingValue);
                    return other.integerValue == otherIntegerValue;
                }
                else
                {
                    return false;
                }
            }
        }
    }

    bool operator!=(const LdplNumber &other) const
    {
        return !(*this == other);
    }

    bool operator<(const LdplNumber &other) const
    {
        if (isInteger && other.isInteger)
        {
            return integerValue < other.integerValue;
        }
        else if (!isInteger && !other.isInteger)
        {
            return floatingValue < other.floatingValue;
        }
        else
        {
            if (isInteger)
            {
                return integerValue.to_long_long() < other.floatingValue;
            }
            else
            {
                return floatingValue < other.integerValue.to_long_long();
            }
        }
    }

    bool operator>(const LdplNumber &other) const
    {
        return !(*this < other || *this == other);
    }

    bool operator<=(const LdplNumber &other) const
    {
        return *this < other || *this == other;
    }

    bool operator>=(const LdplNumber &other) const
    {
        return *this > other || *this == other;
    }

    friend bool operator<(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) < rhs;
    }

    friend bool operator>(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) > rhs;
    }

    friend bool operator<=(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) <= rhs;
    }

    friend bool operator>=(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) >= rhs;
    }

    friend bool operator<(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) < rhs;
    }

    friend bool operator>(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) > rhs;
    }

    friend bool operator<=(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) <= rhs;
    }

    friend bool operator>=(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) >= rhs;
    }

    // Stream insertion operator
    friend std::ostream &operator<<(std::ostream &os, const LdplNumber &num);

    // Stream extraction operator
    friend std::istream &operator>>(std::istream &is, LdplNumber &num)
    {
        string inputStream;
        is >> inputStream;
        if (inputStream.find('.') != std::string::npos)
        {
            num.isInteger = true;
            num.integerValue = inputStream;
        }
        else
        {
            num.isInteger = false;
            num.floatingValue = stod(inputStream);
        }
        return is;
    }

    int to_int() const
    {
        if (isInteger)
        {
            return integerValue.to_long_long();
        }
        else
        {
            return (int)floatingValue;
        }
    }

    int to_long_long() const
    {
        if (isInteger)
        {
            return integerValue.to_long_long();
        }
        else
        {
            return (long long)floatingValue;
        }
    }

    double to_double() const
    {
        if (isInteger)
        {
            return integerValue.to_long_long();
        }
        else
        {
            return floatingValue;
        }
    }

    size_t to_size_t() const
    {
        if (isInteger)
        {
            return integerValue.to_long_long();
        }
        else
        {
            return (int)floatingValue;
        }
    }

    bool IsInteger()
    {
        return isInteger;
    }

    BigInt internalIntegerValue()
    {
        return integerValue;
    }

    double internalFloatingValue()
    {
        return floatingValue;
    }

    friend LdplNumber operator*(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) * rhs;
    }

    friend LdplNumber operator+(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) + rhs;
    }

    friend LdplNumber operator-(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) - rhs;
    }

    friend LdplNumber operator/(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) / rhs;
    }

    friend LdplNumber operator%(int lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) % rhs;
    }

    friend LdplNumber operator*(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) * rhs;
    }

    friend LdplNumber operator+(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) + rhs;
    }

    friend LdplNumber operator-(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) - rhs;
    }

    friend LdplNumber operator/(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) / rhs;
    }

    friend LdplNumber operator%(double lhs, const LdplNumber &rhs)
    {
        return LdplNumber(lhs) % rhs;
    }
};

LdplNumber floor(LdplNumber a)
{
    if (a.IsInteger())
    {
        return a;
    }
    else
    {
        return LdplNumber(floor(a.internalFloatingValue()));
    }
}

LdplNumber ceil(LdplNumber a)
{
    if (a.IsInteger())
    {
        return a;
    }
    else
    {
        return LdplNumber(ceil(a.internalFloatingValue()));
    }
}

#endif

#ifndef GRAPHEMED_TEXT
#define GRAPHEMED_TEXT
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
class graphemedText
{
private:
    bool graphemeIndexDirty = true;
    vector<size_t> graphemeIndexMap;
    string stringRep;
    void createFromString(const string &cstr);
    void createFromChar(const char *cstr);
    void createFromMem(const char *mem, size_t len);
    void regenerateGraphemeIndex();

public:
    size_t size();
    bool empty() const;
    size_t length();
    string str_rep() const;
    graphemedText();
    graphemedText(const string &x);
    graphemedText(const double &f);
    graphemedText &operator=(const string &x);
    graphemedText(const char *x);
    graphemedText &operator=(const char *x);
    graphemedText(const char *x, size_t len);
    graphemedText(char x);
    graphemedText(const int &x);
    graphemedText(int &x);
    graphemedText(double &f);
    graphemedText &operator=(char x);
    string operator[](size_t i);
    // string operator[](int i);
    friend ostream &operator<<(ostream &out, const graphemedText &c);
    friend graphemedText operator+(const graphemedText &c1, const graphemedText &c2);
    friend graphemedText operator+(const string &c1, const graphemedText &c2);
    friend graphemedText operator+(const graphemedText &c1, const string &c2);
    friend graphemedText operator+(const char *c1, const graphemedText &c2);
    friend graphemedText operator+(const graphemedText &c1, const char *c2);
    friend bool operator<(const graphemedText &c1, const graphemedText &c2);
    friend bool operator>(const graphemedText &c1, const graphemedText &c2);
    friend bool operator==(const graphemedText &ch1, const graphemedText &ch2);
    friend bool operator==(const graphemedText &ch1, const string &ch2);
    friend bool operator==(const graphemedText &ch1, const char *ch2);
    friend bool operator==(const string &ch2, const graphemedText &ch1);
    friend bool operator==(const char *ch2, const graphemedText &ch1);
    friend bool operator==(const graphemedText &ch1, const char ch2);
    friend bool operator==(const char ch2, const graphemedText &ch1);
    friend bool operator!=(const graphemedText &ch1, const graphemedText &ch2);
    bool loadFile(const string &fileName);
    graphemedText &operator+=(const graphemedText &txt);
    graphemedText &operator+=(const string &txt);
    graphemedText &operator+=(const char *txt);
    bool isAlphanumeric();
    bool isAlphanumeric(size_t from);
    bool isNumber() const;
    double getNumber() const;
    graphemedText substr(size_t from, size_t count);
    bool matches_at(size_t from, size_t count, const graphemedText &other);
    graphemedText &erase(size_t from, size_t count);
    graphemedText substr(size_t from);
    int compare(size_t from, size_t count, const graphemedText &other);
    int compare(const graphemedText &other);
    graphemedText(const LdplNumber &num);
};

ostream &operator<<(ostream &out, const graphemedText &c);
graphemedText operator+(const graphemedText &c1, const graphemedText &c2);
graphemedText operator+(const string &c1, const graphemedText &c2);
graphemedText operator+(const graphemedText &c1, const string &str);
graphemedText operator+(const char *c1, const graphemedText &c2);
graphemedText operator+(const graphemedText &c1, const char *str);
bool operator==(const graphemedText &ch1, const graphemedText &ch2);
bool operator==(const string &c1, const graphemedText &ch2);
bool operator==(const graphemedText &ch1, const string &c2);
bool operator==(const char *c1, const graphemedText &ch2);
bool operator==(const graphemedText &ch1, const char *c2);
bool operator==(const char c1, const graphemedText &ch2);
bool operator==(const graphemedText &ch1, const char c2);
bool operator<(const graphemedText &c1, const graphemedText &c2);
bool operator>(const graphemedText &c1, const graphemedText &c2);
bool operator!=(const graphemedText &ch1, const graphemedText &ch2);
graphemedText to_ldpl_string(ldpl_number x);
#endif

static size_t utf8_character_width(const string &text, size_t offset)
{
    const unsigned char first = text[offset];
    size_t width = 1;
    if (first >= 0xC2 && first <= 0xDF)
        width = 2;
    else if (first >= 0xE0 && first <= 0xEF)
        width = 3;
    else if (first >= 0xF0 && first <= 0xF4)
        width = 4;

    if (width == 1 || width > text.size() - offset)
        return 1;

    for (size_t i = 1; i < width; ++i)
    {
        const unsigned char next = text[offset + i];
        if (next < 0x80 || next > 0xBF)
            return 1;
    }

    // Exclude overlong encodings, UTF-16 surrogates, and values past U+10FFFF.
    const unsigned char second = text[offset + 1];
    if ((first == 0xE0 && second < 0xA0) || (first == 0xED && second > 0x9F) ||
        (first == 0xF0 && second < 0x90) || (first == 0xF4 && second > 0x8F))
        return 1;

    return width;
}

void graphemedText::regenerateGraphemeIndex()
{
    if (!graphemeIndexDirty)
        return;

    graphemeIndexMap.clear();
    size_t offset = 0;
    bool previous_byte_invalid = false;
    while (offset < stringRep.size())
    {
        const size_t width = utf8_character_width(stringRep, offset);
        bool combining = false;
        if (width == 2)
        {
            const int codepoint = ((stringRep[offset] & 0x1F) << 6) |
                                  (stringRep[offset + 1] & 0x3F);
            combining = codepoint >= 0x0300 && codepoint <= 0x036F;
        }
        if (graphemeIndexMap.empty() || !combining || previous_byte_invalid)
            graphemeIndexMap.push_back(offset);
        previous_byte_invalid = width == 1 && static_cast<unsigned char>(stringRep[offset]) >= 0x80;
        offset += width;
    }
    graphemeIndexMap.push_back(stringRep.size());
    graphemeIndexDirty = false;
}

// Fills buffer with utf8-encoded c++ string
void graphemedText::createFromString(const string &cstr)
{
    graphemeIndexDirty = true;
    stringRep = cstr;
}
// Fills buffer with utf8-encoded c++ string
void graphemedText::createFromChar(const char *cstr)
{
    graphemeIndexDirty = true;
    stringRep = cstr;
}
// Fills buffer with utf8-encoded c++ string
void graphemedText::createFromMem(const char *cstr, size_t cstrlen)
{
    graphemeIndexDirty = true;
    stringRep = string(cstr, cstrlen);
}
size_t graphemedText::size()
{
    if (stringRep.length() <= 1)
        return stringRep.length();
    regenerateGraphemeIndex();
    return graphemeIndexMap.size() - 1;
}
bool graphemedText::empty() const
{
    return stringRep.empty();
}
size_t graphemedText::length()
{
    return size();
}
string graphemedText::str_rep() const
{
    return stringRep;
}
// default constructor
graphemedText::graphemedText()
{
}
// conversion from string (constructor):
graphemedText::graphemedText(const string &x)
{
    createFromString(x);
}

// conversion from double (constructor):
graphemedText::graphemedText(const double &f)
{
    std::string str = to_string(f);
    str.erase(str.find_last_not_of('0') + 1, std::string::npos);
    str.erase(str.find_last_not_of('.') + 1, std::string::npos);
    createFromString(str);
}

// conversion from double (constructor):
graphemedText::graphemedText(double &f)
{
    std::string str = to_string(f);
    str.erase(str.find_last_not_of('0') + 1, std::string::npos);
    str.erase(str.find_last_not_of('.') + 1, std::string::npos);
    createFromString(str);
}

// conversion from string (assignment):
graphemedText &graphemedText::operator=(const string &x)
{
    createFromString(x);
    return *this;
}
// conversion from char * (constructor):
graphemedText::graphemedText(const char *x)
{
    createFromChar(x);
}
// conversion from char * (assignment):
graphemedText &graphemedText::operator=(const char *x)
{
    createFromChar(x);
    return *this;
}
// conversion from char * and size (constructor):
graphemedText::graphemedText(const char *x, size_t len)
{
    createFromMem(x, len);
}
// conversion from char (constructor):
graphemedText::graphemedText(char x)
{
    createFromMem(&x, 1);
}
// conversion from char (assignment):
graphemedText &graphemedText::operator=(char x)
{
    createFromMem(&x, 1);
    return *this;
}
// [] for reading
string graphemedText::operator[](size_t i)
{
    regenerateGraphemeIndex();
    if (i >= size())
    {
        cout << "Out-of-bounds index access." << endl;
        exit(1);
    }
    return stringRep.substr(graphemeIndexMap[i], graphemeIndexMap[i + 1] - graphemeIndexMap[i]);
}

bool graphemedText::loadFile(const string &fileName)
{
    int fd = open(fileName.c_str(), O_RDONLY);
    if (fd == -1)
        return false;
    struct stat buf;
    if (fstat(fd, &buf) == -1)
    {
        close(fd);
        return false;
    }
    if (S_ISREG(buf.st_mode) && buf.st_size == 0)
    {
        close(fd);
        createFromString("");
        return true;
    }
    size_t flen = buf.st_size;
    void *fmmap = mmap(NULL, flen, PROT_READ, MAP_SHARED, fd, 0);
    if (fmmap == MAP_FAILED)
    {
        close(fd);
        return false;
    }
    createFromMem((const char *)fmmap, flen);
    munmap(fmmap, flen);
    close(fd);
    return true;
}
// += operator
graphemedText &graphemedText::operator+=(const graphemedText &txt)
{
    stringRep += txt.stringRep;
    graphemeIndexDirty = true;
    return *this;
}
// += operator
graphemedText &graphemedText::operator+=(const string &txt)
{
    stringRep += txt;
    graphemeIndexDirty = true;
    return *this;
}
// += operator
graphemedText &graphemedText::operator+=(const char *txt)
{
    stringRep += txt;
    graphemeIndexDirty = true;
    return *this;
}

bool graphemedText::isAlphanumeric()
{
    for (const char &c : stringRep)
        if (!isalnum(c))
            return false;
    return true;
}

bool graphemedText::isAlphanumeric(size_t from)
{
    for (size_t i = from; i < stringRep.length(); ++i)
    {
        if (!isalnum(stringRep[i]))
            return false;
    }
    return true;
}

bool graphemedText::isNumber() const
{
    unsigned int firstchar = 0;
    if (stringRep[0] == '-')
        firstchar = 1;
    if (stringRep[firstchar] == '.')
        return false; //.12 is not a valid decimal in LDPL, 0.12 is.
    if (stringRep[firstchar] == '+')
        return false; //+5 is not a valid decimal in LDPL, 5 is.
    istringstream iss(stringRep);
    double f;
    iss >> f;
    bool isNumber = iss.eof() && !iss.fail();
    // If it is a number, it might be an octal literal (e.g. 025, 067, 003 etc)
    // so we proceed to fix the original number to make it decimal.
    if (isNumber)
    {
        string f_number = "";
        unsigned int i;
        for (i = 1; i < stringRep.length(); ++i)
        {
            // If prev char not 0
            if (stringRep[i - 1] != '0')
            {
                // if prev char is -, continue check
                if (stringRep[i - 1] == '-')
                    f_number += '-';
                // if prev char is number, break
                else
                    break;
            }
            // If prev number is 0
            else if (stringRep[i] == '.')
            {
                f_number += '0';
            }
        }
        f_number += stringRep.substr(i - 1);
        return true;
    }
    else
    {
        return false;
    }
}

double graphemedText::getNumber() const
{
    return stod(stringRep);
}

graphemedText graphemedText::substr(size_t from, size_t count)
{
    const size_t length = size();
    if (from >= length || count == 0)
        return "";

    regenerateGraphemeIndex();
    count = std::min(count, length - from);
    return stringRep.substr(graphemeIndexMap[from], graphemeIndexMap[from + count] - graphemeIndexMap[from]);
}

// Compare a range of characters already checked by the caller.
bool graphemedText::matches_at(size_t from, size_t count, const graphemedText &other)
{
    regenerateGraphemeIndex();
    const size_t start = graphemeIndexMap[from];
    const size_t bytes = graphemeIndexMap[from + count] - start;
    return stringRep.compare(start, bytes, other.stringRep) == 0;
}

graphemedText &graphemedText::erase(size_t from, size_t count)
{
    graphemeIndexMap.erase(graphemeIndexMap.begin() + from, graphemeIndexMap.begin() + from + count);
    stringRep = "";
    for (size_t i = from; i < from + count; ++i)
    {
        stringRep += graphemeIndexMap[i];
    }
    return *this;
}

graphemedText graphemedText::substr(size_t from)
{
    return substr(from, size());
}

// Clamp to the limit before converting an LDPL number to an index.
static size_t bounded_index(ldpl_number value, size_t limit)
{
    if (value.IsInteger())
    {
        const BigInt integer = value.internalIntegerValue();
        if (integer <= 0)
            return 0;
        if (integer >= BigInt(to_string(limit)))
            return limit;
        return static_cast<size_t>(integer.to_long_long());
    }

    const double number = value.internalFloatingValue();
    if (!(number > 0))
        return 0;
    if (number >= static_cast<double>(limit))
        return limit;
    return static_cast<size_t>(number);
}

// Return the length when there is no element at this position.
static size_t index_or_end(ldpl_number position, size_t length)
{
    if ((!position.IsInteger() && !std::isfinite(position.internalFloatingValue())) ||
        position < 0)
        return length;
    return bounded_index(position, length);
}

graphemedText substring(graphemedText text, ldpl_number from, ldpl_number count)
{
    const size_t length = text.size();
    return text.substr(bounded_index(from, length), bounded_index(count, length));
}

graphemedText::graphemedText(const LdplNumber &num)
{
    LdplNumber x = num;
    // Copied from to_ldpl_string(num);
    if (x.IsInteger())
    {
        createFromString(x.internalIntegerValue().to_string());
    }
    else
    {
        ostringstream out;
        out << fixed << setprecision(5) << x.to_double();
        string str = out.str();
        str.erase(str.find_last_not_of('0') + 1, string::npos);
        str.erase(str.find_last_not_of('.') + 1, string::npos);
        createFromString(str);
    }
}

graphemedText::graphemedText(const int &x)
{
    createFromString(to_string(x));
}

graphemedText::graphemedText(int &x)
{
    createFromString(to_string(x));
}

ostream &operator<<(ostream &out, const graphemedText &c)
{
    out << c.stringRep;
    return out;
}

graphemedText operator+(const graphemedText &c1, const graphemedText &c2)
{
    return c1.stringRep + c2.stringRep;
}

graphemedText operator+(const string &c1, const graphemedText &c2)
{
    return c1 + c2.stringRep;
}

graphemedText operator+(const graphemedText &c1, const string &str)
{
    return c1.stringRep + str;
}

graphemedText operator+(const char *c1, const graphemedText &c2)
{
    return c1 + c2.stringRep;
}

graphemedText operator+(const graphemedText &c1, const char *str)
{
    return c1.stringRep + str;
}

bool operator==(const graphemedText &ch1, const graphemedText &ch2)
{
    return ch1.stringRep == ch2.stringRep;
}

bool operator==(const string &c1, const graphemedText &ch2)
{
    return c1 == ch2.stringRep;
}

bool operator==(const graphemedText &ch1, const string &c2)
{
    return ch1.stringRep == c2;
}

bool operator==(const char *c1, const graphemedText &ch2)
{
    return c1 == ch2.stringRep;
}

bool operator==(const graphemedText &ch1, const char *c2)
{
    return c2 == ch1.stringRep;
}

bool operator==(const char c1, const graphemedText &ch2)
{
    return "" + c1 == ch2.stringRep;
}

bool operator==(const graphemedText &ch1, const char c2)
{
    return "" + c2 == ch1.stringRep;
}

bool operator<(const graphemedText &c1, const graphemedText &c2)
{
    return c1.stringRep < c2.stringRep;
}

bool operator>(const graphemedText &c1, const graphemedText &c2)
{
    return c1.stringRep > c2.stringRep;
}

bool operator!=(const graphemedText &ch1, const graphemedText &ch2)
{
    return ch1.stringRep != ch2.stringRep;
}


// =====================================================================================================================

// Global, internal use variables (in lowercase so they don't interfere with user-declared ones)
std::chrono::steady_clock::time_point program_start_time;
unordered_map<string, mutex> mutex_map;
mutex mutex_map_mutex;
// Time
mutex ldpl_time_mutex;
time_t ldpl_time;
// Text join in global var
mutex joinvar_mutex;
ldpl_text joinvar; // Generic temporary use text variable
ldpl_number VAR_ERRORCODE = 0;
graphemedText VAR_ERRORTEXT = (string) "";


// =====================================================================================================================


#ifndef LDPLMAP
#define LDPLMAP
template <typename T>
struct ldpl_map
{
    unordered_map<string, T> inner_collection;
    T &operator[](graphemedText i);
    T &operator[](ldpl_number i);
    T &operator[](int i);
    bool operator==(const ldpl_map<T> &map2) const;
};
#endif

template <typename T>
bool ldpl_map<T>::operator==(const ldpl_map<T> &map2) const
{
    return this->inner_collection == map2.inner_collection;
}

template <typename T>
T &ldpl_map<T>::operator[](graphemedText i)
{
    return inner_collection[i.str_rep()];
}

template <typename T>
T &ldpl_map<T>::operator[](int i)
{
    return inner_collection[to_ldpl_string(i).str_rep()];
}

template <typename T>
T &ldpl_map<T>::operator[](ldpl_number i)
{
    return inner_collection[to_ldpl_string(i).str_rep()];
}

#ifndef LDPLLIST
#define LDPLLIST
template <typename T>
struct ldpl_list
{
    vector<T> inner_collection;
    T &operator[](ldpl_number i);
    bool operator==(const ldpl_list<T> &list2) const;
};
#endif LDPLMAP

template <typename T>
bool ldpl_list<T>::operator==(const ldpl_list<T> &list2) const
{
    return this->inner_collection == list2.inner_collection;
}

template <typename T>
T &ldpl_list<T>::operator[](ldpl_number i)
{
    i = floor(i);
    if (i < 0 || i >= inner_collection.size())
    {
        cerr << "Runtime Error: LIST index " << i << " out of range [0, "
             << inner_collection.size() << ")" << endl;
        exit(1);
    }
    return inner_collection[i.to_size_t()];
}

template <typename T>
void remove_list_element(ldpl_list<T> &list, ldpl_number position)
{
    auto &items = list.inner_collection;
    const size_t index = index_or_end(position, items.size());
    if (index < items.size())
        items.erase(items.begin() + index);
}

template <typename T>
void get_indices(ldpl_list<graphemedText> &dest, ldpl_vector<T> &source)
{
    dest.inner_collection.clear();
    int i = 0;
    for (const auto &keyPair : source.inner_collection)
    {
        dest.inner_collection.push_back(keyPair.first);
        ++i;
    }
}

static bool read_input_line(string &line)
{
    if (getline(cin, line))
    {
        VAR_ERRORCODE = 0;
        VAR_ERRORTEXT = "";
        return true;
    }
    VAR_ERRORCODE = 1;
    VAR_ERRORTEXT = cin.eof() ? "There is no more input." : "Could not read input.";
    return false;
}

void accept_input(ldpl_number &destination)
{
    string line;
    while (read_input_line(line))
    {
        try
        {
            size_t end = 0;
            double number = stod(line, &end);
            if (std::isfinite(number) && line.find_first_not_of(" \t\r\n\v\f", end) == string::npos)
            {
                destination = number;
                return;
            }
        }
        catch (const invalid_argument &)
        {
            // Give the reader another chance after a non-number.
        }
        catch (const out_of_range &)
        {
            // Give the reader another chance after a number we cannot store.
        }
        cout << "Please enter a number: " << flush;
    }
}

ldpl_number to_number(graphemedText textNumber)
{
    return ldpl_number(textNumber);
}
LdplNumber::LdplNumber(string v)
{
    // Copied from to_number
    try
    {
        // This is used to disallow the use of hexadecimal and binary literals.
        for (char i : v)
            if ((i < '0' || i > '9') && i != '-' && i != '.')
            {
                this->isInteger = true;
                this->integerValue = 0;
                return;
            }
        this->isInteger = false;
        this->floatingValue = stod(v);
        return;
    }
    catch (const invalid_argument &ia)
    {
        this->isInteger = true;
        this->integerValue = 0;
    }
}
LdplNumber::LdplNumber(graphemedText v)
{
    string a = v.str_rep();
    // Copied from to_number
    try
    {
        // This is used to disallow the use of hexadecimal and binary literals.
        for (char i : a)
            if ((i < '0' || i > '9') && i != '-' && i != '.')
            {
                this->isInteger = true;
                this->integerValue = 0;
                return;
            }
        this->isInteger = false;
        this->floatingValue = stod(a);
        return;
    }
    catch (const invalid_argument &ia)
    {
        this->isInteger = true;
        this->integerValue = 0;
    }
}
LdplNumber::LdplNumber(const char *v)
{
    string a = v;
    // Copied from to_number
    try
    {
        // This is used to disallow the use of hexadecimal and binary literals.
        for (char i : a)
            if ((i < '0' || i > '9') && i != '-' && i != '.')
            {
                this->isInteger = true;
                this->integerValue = 0;
                return;
            }
        this->isInteger = false;
        this->floatingValue = stod(a);
        return;
    }
    catch (const invalid_argument &ia)
    {
        this->isInteger = true;
        this->integerValue = 0;
    }
}

void accept_input(ldpl_text &destination)
{
    string line;
    if (read_input_line(line))
        destination = line;
}

string input_until_eof()
{
    string input;
    string line;
    while (getline(cin, line))
    {
        input += line;
        // getline takes out the newline. Put it back if it read one.
        if (!cin.eof())
            input += '\n';
    }
    return input;
}

bool num_equal(ldpl_number a, ldpl_number b)
{
    return a == b;
}

int str_cmp(graphemedText a, graphemedText b)
{
    if (a == b)
        return 0;
    if (a.str_rep() < b.str_rep())
        return -1;
    else
        return 1;
}

ldpl_number modulo(ldpl_number a, ldpl_number b)
{
    LdplNumber f_a = floor(a);
    LdplNumber f_b = floor(b);
    return ((f_a % f_b) + f_b) % f_b;
}

// https://stackoverflow.com/a/27658515
graphemedText str_replace(string s, string find, string replace)
{
    if (find.empty())
        return s;

    string result;
    size_t find_len = find.size();
    size_t pos, from = 0;
    while (string::npos != (pos = s.find(find, from)))
    {
        result.append(s, from, pos - from);
        result.append(replace);
        from = pos + find_len;
    }
    result.append(s, from, string::npos);
    return result;
}

ldpl_number get_char_num(graphemedText chr)
{
    int length = chr.str_rep().size();
    if (length != 1)
    {
        VAR_ERRORTEXT =
            "Multibyte character received (probably UTF-8). Can't be parsed into a "
            "single number.";
        VAR_ERRORCODE = 1;
        return -1;
    }
    VAR_ERRORTEXT = "";
    VAR_ERRORCODE = 0;
    ldpl_number ord = (unsigned char)chr.str_rep()[0];
    return ord;
}

graphemedText getAsciiChar(ldpl_number value)
{
    if (value < 0)
        return (string) "?";
    if (value > 127)
        return (string) "?";
    return graphemedText((char)(value.to_int()));
}

void join(const graphemedText &a, const graphemedText &b, graphemedText &c)
{
    c = a + b;
}

graphemedText charat(graphemedText text, ldpl_number position)
{
    const size_t length = text.size();
    const size_t index = index_or_end(position, length);
    if (index == length)
    {
        VAR_ERRORCODE = 1;
        VAR_ERRORTEXT = "There is no character at that position.";
        return "";
    }

    VAR_ERRORCODE = 0;
    VAR_ERRORTEXT = "";
    return text[index];
}

// Convert ldpl_number to LDPL string, killing trailing 0's
// https://stackoverflow.com/questions/16605967/ &
// https://stackoverflow.com/questions/13686482/
graphemedText to_ldpl_string(ldpl_number x)
{
    if (x.IsInteger())
    {
        return x.internalIntegerValue().to_string();
    }
    else
    {
        ostringstream out;
        out << fixed << setprecision(5) << x.to_double();
        string str = out.str();
        str.erase(str.find_last_not_of('0') + 1, string::npos);
        str.erase(str.find_last_not_of('.') + 1, string::npos);
        return str;
    }
}

graphemedText exec(const char *cmd)
{
    array<char, 128> buffer;
    string result;
    unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe)
    {
        throw runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
    {
        result += buffer.data();
    }
    return result;
}

int exec_exit_code(const char *cmd)
{
    FILE *pipe = popen(cmd, "r");
    if (!pipe) throw std::runtime_error("popen() failed!");

    int status = pclose(pipe);          // must be an lvalue for the macros
    if (status == -1) return -1;        // pclose() error

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);     // normal exit → exit code
    }
    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);  // exited by signal (conventional encoding)
    }
    return -1;                          // other unusual cases
}

/*
FUTURE: this can be used to return BOTH the exit code and the output

#include <array>
#include <memory>
#include <stdexcept>
#include <string>
#include <sys/wait.h>  // for WEXITSTATUS

struct ExecResult {
    std::string output;
    int exit_code;
};

ExecResult exec(const char *cmd)
{
    std::array<char, 128> buffer;
    std::string result;

    FILE *raw = popen(cmd, "r");
    if (!raw) throw std::runtime_error("popen() failed!");
    std::unique_ptr<FILE, int(*)(FILE*)> pipe(raw, pclose);

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }

    int status = pclose(pipe.release());  // manually call pclose, get status
    int code = -1;
    if (status != -1) {
#ifdef WIFEXITED
        if (WIFEXITED(status)) code = WEXITSTATUS(status);
#endif
    }

    return ExecResult{result, code};
}
*/

ldpl_number get_random()
{
    // Seed once per thread so repeated draws reuse the same generator.
    static thread_local mt19937 generator(random_device{}());
    uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(generator);
}

string expandHomeDirectory(const string &filename)
{
#ifndef _WIN32
    if (filename == "~" || filename.compare(0, 2, "~/") == 0)
    {
        const char *home = std::getenv("HOME");
        if (home && *home)
            return home + filename.substr(1);
    }
#endif
    return filename;
}

// getLineSafe by https://gist.github.com/josephwb/df09e3a71679461fc104
std::istream &getlineSafe(std::istream &is, std::string &t)
{
    t.clear();
    std::istream::sentry se(is, true);
    std::streambuf *sb = is.rdbuf();

    for (;;)
    {
        int c = sb->sbumpc();
        switch (c)
        {
        case '\n':
            t += (char)c;
            return is;
        case '\r':
            t += (char)c;
            if (sb->sgetc() == '\n')
            {
                t += sb->sbumpc();
            }
            return is;
        case EOF:
            if (t.empty())
            {
                is.setstate(std::ios::eofbit);
            }
            return is;
        default:
            t += (char)c;
        }
    }
}

void load_file(graphemedText filename, graphemedText &destination)
{
    if (!destination.loadFile(expandHomeDirectory(filename.str_rep())))
    {
        destination = "";
        VAR_ERRORTEXT = "The file '" + filename + "' couldn't be opened.";
        VAR_ERRORCODE = 1;
        return;
    }
    VAR_ERRORTEXT = "";
    VAR_ERRORCODE = 0;
}

// Used by append_ and write_.
void save_to_file(graphemedText filename, graphemedText content, ios_base::openmode mode)
{
    static mutex file_write_mutex;
    lock_guard<mutex> lock(file_write_mutex);
    ofstream file(expandHomeDirectory(filename.str_rep()), mode);
    if (!file.is_open())
    {
        VAR_ERRORTEXT = "Could not open " + filename;
        VAR_ERRORCODE = 1;
        return;
    }
    file << content;
    file.close(); // A buffered write can fail when the file is closed.
    if (!file)
    {
        VAR_ERRORTEXT = "Could not write to " + filename;
        VAR_ERRORCODE = 2;
        return;
    }
    VAR_ERRORTEXT = "";
    VAR_ERRORCODE = 0;
}

void append_to_file(graphemedText filename, graphemedText content)
{
    save_to_file(filename, content, ios_base::app);
}
void write_file(graphemedText filename, graphemedText content)
{
    save_to_file(filename, content, ios_base::out);
}

ldpl_number utf8GetIndexOf(graphemedText haystack, graphemedText needle)
{
    const size_t length = haystack.size();
    const size_t match_length = needle.size();
    if (match_length > length)
        return -1;
    for (size_t index = 0; index <= length - match_length; ++index)
    {
        if (haystack.matches_at(index, match_length, needle))
            return index;
    }
    return -1;
}

ldpl_number utf8Count(graphemedText haystack, graphemedText needle)
{
    const size_t length = haystack.size();
    const size_t match_length = needle.size();
    if (match_length > length)
        return 0;
    size_t count = 0;
    for (size_t index = 0; index <= length - match_length; ++index)
    {
        if (haystack.matches_at(index, match_length, needle))
            ++count;
    }
    return count;
}

// Change ASCII letters without changing the bytes of other characters.
graphemedText toUpperCopy(graphemedText str)
{
    string out = str.str_rep();
    for (char &letter : out)
    {
        if (letter >= 'a' && letter <= 'z')
            letter -= 'a' - 'A';
    }
    return out;
}

graphemedText toLowerCopy(graphemedText str)
{
    string out = str.str_rep();
    for (char &letter : out)
    {
        if (letter >= 'A' && letter <= 'Z')
            letter += 'a' - 'A';
    }
    return out;
}

graphemedText trimCopy(graphemedText text)
{
    const string line = text.str_rep();
    const char *whitespace = " \t\n\r\f\v";
    const size_t first = line.find_first_not_of(whitespace);
    if (first == string::npos)
        return "";
    const size_t last = line.find_last_not_of(whitespace);
    return line.substr(first, last - first + 1);
}

void utf8_split_list(ldpl_list<graphemedText> &result, graphemedText haystack, graphemedText needle)
{
    result.inner_collection.clear();
    const int lenHaystack = haystack.size();
    const int lenNeedle = needle.size();
    if (lenNeedle > 0)
    {
        int i = 0;
        int last_start = 0;
        bool success = false;
        while (i + lenNeedle <= lenHaystack)
        {
            success = true;
            for (size_t x = 0; x < lenNeedle; ++x)
            {
                if (haystack[i + x] != needle[x])
                {
                    success = false;
                    break;
                }
            }
            if (success)
            {

                graphemedText token = haystack.substr(last_start, i - last_start);
                result.inner_collection.push_back(token);
                i += lenNeedle;
                last_start = i;
            }
            else
            {
                ++i;
            }
        }
        // Grab everything after the last needle
        graphemedText token = haystack.substr(last_start, lenHaystack - last_start);
        result.inner_collection.push_back(token);
    }
    else
    {
        // Split into individual characters
        for (int i = 0; i < lenHaystack; i++)
            result.inner_collection.push_back(haystack[i]);
    }
}

// Stream insertion operator
std::ostream &operator<<(std::ostream &os, const LdplNumber &num)
{
    if (num.isInteger)
    {
        os << num.integerValue.to_string();
    }
    else
    {
        os << to_ldpl_string(num.floatingValue);
    }
    return os;
}


static mutex &get_named_mutex(const string &name) {
    lock_guard<mutex> g(mutex_map_mutex);
    // Ensure existence and construct in place if absent
    return mutex_map[name];
}

void lock_mutex(const string &name) {
    mutex &m = get_named_mutex(name); // map lock released here
    m.lock(); // lock per-key mutex outside map lock
}

void unlock_mutex(const string &name) {
    mutex &m = get_named_mutex(name); // map lock released here
    m.unlock(); // lock per-key mutex outside map lock
}

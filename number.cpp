#include "number.hpp"

#include <algorithm>

Number::Number() : Digits(1), Data(new int[1]()), Negative(false) {}

Number::Number(int digits) : Negative(false) {
    Digits = (digits > 0) ? digits : 1;
    Data = new int[Digits]();
}

Number::Number(const Number& other) : Digits(other.Digits), Negative(other.Negative) {
    Data = new int[Digits];
    for (int i = 0; i < Digits; i++) Data[i] = other.Data[i];
}

Number& Number::operator=(const Number& other) {
    if (this != &other) {
        delete[] Data;
        Digits = other.Digits;
        Negative = other.Negative;
        Data = new int[Digits];
        for (int i = 0; i < Digits; i++) Data[i] = other.Data[i];
    }
    return *this;
}

Number::~Number() {
    delete[] Data;
}

void Number::SetDigits(int digits) {
    if (digits < 1 || digits == Digits) return;
    int* nd = new int[digits]();
    for (int i = 0; i < digits && i < Digits; i++) nd[digits - 1 - i] = Data[Digits - 1 - i];
    delete[] Data;
    Data = nd;
    Digits = digits;
}

void Number::ChangeSign() {
    Negative = !Negative;
}

std::vector<int> Number::Mag() const {
    std::vector<int> m;
    for (int i = Digits - 1; i >= 0; i--) m.push_back(Data[i]);
    return m;
}

void Number::SetFromMag(std::vector<int> m, bool negative) {
    while (m.size() > 1 && m.back() == 0) m.pop_back();
    if (m.empty()) m.push_back(0);
    delete[] Data;
    Digits = (int)m.size();
    Data = new int[Digits];
    for (int i = 0; i < Digits; i++) Data[i] = m[Digits - 1 - i];
    Negative = negative && !(Digits == 1 && Data[0] == 0);
}

int Number::CmpMag(const std::vector<int>& a, const std::vector<int>& b) {
    auto trim = [](const std::vector<int>& v) {
        size_t n = v.size();
        while (n > 1 && v[n - 1] == 0) n--;
        return n;
    };
    size_t na = trim(a), nb = trim(b);
    if (na != nb) return na < nb ? -1 : 1;
    for (size_t i = na; i-- > 0;)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}

std::vector<int> Number::AddMag(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> r;
    int carry = 0;
    for (size_t i = 0; i < std::max(a.size(), b.size()) || carry; i++) {
        int s = carry + (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0);
        r.push_back(s % 10);
        carry = s / 10;
    }
    return r;
}

std::vector<int> Number::SubMag(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> r;
    int borrow = 0;
    for (size_t i = 0; i < a.size(); i++) {
        int s = a[i] - borrow - (i < b.size() ? b[i] : 0);
        borrow = s < 0;
        r.push_back(s < 0 ? s + 10 : s);
    }
    return r;
}

void Number::SignedAdd(const std::vector<int>& a, bool an, const std::vector<int>& b, bool bn,
                       std::vector<int>& r, bool& rn) {
    if (an == bn) {
        r = AddMag(a, b);
        rn = an;
    } else if (CmpMag(a, b) >= 0) {
        r = SubMag(a, b);
        rn = an;
    } else {
        r = SubMag(b, a);
        rn = bn;
    }
}

bool Number::ParseDigits(const std::string& s) {
    std::vector<int> m;
    bool neg = false;
    for (size_t i = 0; i < s.size(); i++) {
        if (i == 0 && (s[i] == '-' || s[i] == '+')) {
            neg = s[i] == '-';
            continue;
        }
        if (s[i] < '0' || s[i] > '9') return false;
        m.insert(m.begin(), s[i] - '0');
    }
    SetFromMag(m, neg);
    return true;
}

std::vector<int> Number::MagAt(int point) const {
    std::vector<int> m = Mag();
    int p = GetPoint();
    if (point > p) m.insert(m.begin(), point - p, 0);
    else if (point < p) {
        if (p - point >= (int)m.size()) m.assign(1, 0);
        else m.erase(m.begin(), m.begin() + (p - point));
    }
    return m;
}

std::string Number::ToString() const {
    std::string s = Negative ? "-" : "";
    for (int i = 0; i < Digits; i++) s += char('0' + Data[i]);
    return s;
}

IntegerNumber::IntegerNumber() : Number() {}

IntegerNumber::IntegerNumber(const std::string& s) : Number() {
    ParseDigits(s);
}

void IntegerNumber::ShiftLeft(int n) {
    if (n <= 0) return;
    std::vector<int> m = Mag();
    m.insert(m.begin(), n, 0);
    SetFromMag(m, Negative);
}

void IntegerNumber::ShiftRight(int n) {
    if (n <= 0) return;
    std::vector<int> m = Mag();
    if (n >= (int)m.size()) m.assign(1, 0);
    else m.erase(m.begin(), m.begin() + n);
    SetFromMag(m, Negative);
}

Number* IntegerNumber::operator+(const Number& other) const {
    std::vector<int> r;
    bool rn;
    SignedAdd(Mag(), Negative, other.MagAt(0), other.IsNegative(), r, rn);
    IntegerNumber* res = new IntegerNumber();
    res->SetFromMag(r, rn);
    return res;
}

Number* IntegerNumber::operator-(const Number& other) const {
    std::vector<int> r;
    bool rn;
    SignedAdd(Mag(), Negative, other.MagAt(0), !other.IsNegative(), r, rn);
    IntegerNumber* res = new IntegerNumber();
    res->SetFromMag(r, rn);
    return res;
}

RealNumber::RealNumber() : Number(), Point(0) {}

RealNumber::RealNumber(const std::string& s) : Number(), Point(0) {
    size_t dot = s.find('.');
    std::string digits = s;
    if (dot != std::string::npos) {
        Point = (int)(s.size() - dot - 1);
        digits.erase(dot, 1);
    }
    ParseDigits(digits);
}

RealNumber::RealNumber(const RealNumber& other) : Number(other), Point(other.Point) {}

RealNumber& RealNumber::operator=(const RealNumber& other) {
    Number::operator=(other);
    Point = other.Point;
    return *this;
}

void RealNumber::Round(int places) {
    if (places < 0 || places >= Point) return;
    std::vector<int> m = Mag();
    int cut = Point - places;
    int next = m[cut - 1];
    m.erase(m.begin(), m.begin() + cut);
    if (m.empty()) m.push_back(0);
    if (next >= 5) m = AddMag(m, std::vector<int>{1});
    Point = places;
    SetFromMag(m, Negative);
}

Number* RealNumber::operator+(const Number& other) const {
    int p = std::max(Point, other.GetPoint());
    std::vector<int> r;
    bool rn;
    SignedAdd(MagAt(p), Negative, other.MagAt(p), other.IsNegative(), r, rn);
    RealNumber* res = new RealNumber();
    res->Point = p;
    res->SetFromMag(r, rn);
    return res;
}

Number* RealNumber::operator-(const Number& other) const {
    int p = std::max(Point, other.GetPoint());
    std::vector<int> r;
    bool rn;
    SignedAdd(MagAt(p), Negative, other.MagAt(p), !other.IsNegative(), r, rn);
    RealNumber* res = new RealNumber();
    res->Point = p;
    res->SetFromMag(r, rn);
    return res;
}

std::string RealNumber::ToString() const {
    std::string d;
    for (int i = 0; i < Digits; i++) d += char('0' + Data[i]);
    while ((int)d.size() <= Point) d.insert(d.begin(), '0');
    if (Point > 0) d.insert(d.size() - Point, ".");
    return (Negative ? "-" : "") + d;
}

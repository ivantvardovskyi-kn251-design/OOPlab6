#ifndef NUMBER_HPP
#define NUMBER_HPP

#include <string>
#include <vector>

class Number {
protected:
    int Digits;
    int* Data;
    bool Negative;

    std::vector<int> Mag() const;
    void SetFromMag(std::vector<int> m, bool negative);
    static int CmpMag(const std::vector<int>& a, const std::vector<int>& b);
    static std::vector<int> AddMag(const std::vector<int>& a, const std::vector<int>& b);
    static std::vector<int> SubMag(const std::vector<int>& a, const std::vector<int>& b);
    static void SignedAdd(const std::vector<int>& a, bool an, const std::vector<int>& b, bool bn,
                          std::vector<int>& r, bool& rn);
    bool ParseDigits(const std::string& s);

public:
    Number();
    explicit Number(int digits);
    Number(const Number& other);
    Number& operator=(const Number& other);
    virtual ~Number();

    void SetDigits(int digits);
    void ChangeSign();

    int GetDigits() const { return Digits; }
    bool IsNegative() const { return Negative; }
    int GetDigit(int i) const { return (i >= 0 && i < Digits) ? Data[i] : 0; }
    std::vector<int> MagAt(int point) const;

    virtual Number* operator+(const Number& other) const = 0;
    virtual Number* operator-(const Number& other) const = 0;
    virtual int GetPoint() const { return 0; }
    virtual std::string ToString() const;
    virtual std::string TypeName() const = 0;
};

class IntegerNumber : public Number {
public:
    IntegerNumber();
    explicit IntegerNumber(const std::string& s);

    void ShiftLeft(int n);
    void ShiftRight(int n);

    Number* operator+(const Number& other) const override;
    Number* operator-(const Number& other) const override;
    std::string TypeName() const override { return "IntegerNumber"; }
};

class RealNumber : public Number {
    int Point;

public:
    RealNumber();
    explicit RealNumber(const std::string& s);
    RealNumber(const RealNumber& other);
    RealNumber& operator=(const RealNumber& other);

    int GetPoint() const override { return Point; }
    void Round(int places);

    Number* operator+(const Number& other) const override;
    Number* operator-(const Number& other) const override;
    std::string ToString() const override;
    std::string TypeName() const override { return "RealNumber"; }
};

#endif

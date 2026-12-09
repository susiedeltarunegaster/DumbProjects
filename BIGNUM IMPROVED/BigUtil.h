#pragma once
#include "BaseInclude.h"
inline constexpr int log2(uint32_t size) {
    int i = 0;
    while (size >>= 1) {
        i++;

    }

    return i;
}
std::vector<std::string> inninths(const std::string& str);




class BigNum 
{
private:


    std::string DecimalValue = "";



public:
    bool invalidated = false;
    bool updatedstring = true;
    bool sign = 0; //0 equals positive, 1 equals negative
    std::vector<uint32_t> bits;
    std::vector<uint64_t> transformed;


    BigNum();
    BigNum(uint32_t limbs);



    BigNum(const BigNum&);


    void frombignum(const BigNum& other, bool keepsign);
    void fromstring(const std::string& value);
    void fromarray(std::vector<uint32_t> arr);

    const std::vector<uint32_t>& getbits() const;
    uint32_t getsize() const;
    int64_t getmaxfilledlimb() const;


    bool invalid() const;
    void fail();

    std::string pollstring() const;
    void tostring();


    void pad(uint32_t size);
    std::vector<uint32_t> giveshiftedsmaller(const uint32_t& limbamnt) const;
    std::vector<uint32_t> lowbits(const uint32_t& limbamnt) const;
    void splitcurrent();
    void touint32_t_self(std::vector<uint64_t>& A);
    BigNum& bitshifted(BigNum& numA, uint32_t shiftamnt);
    std::vector<uint32_t> bitshiftedarrayleft(const uint32_t& amnt) const;
    




    void subtract(const BigNum& subtractand);
    void add(const BigNum& summand);
    void multiply(const BigNum& multiplicand);


    bool operator >(const BigNum& other) const;
    bool operator <(const BigNum& other) const;
    bool operator >= (const BigNum& other) const;
    bool operator <= (const BigNum& other) const;
    bool operator ==(const BigNum& other) const;




    BigNum& operator =(const BigNum& other);
    BigNum& operator += (const BigNum& other);
    BigNum& operator -= (const BigNum& other);
    BigNum operator+ (const BigNum& other);
    BigNum operator- (const BigNum& other);


    BigNum split(const BigNum& numA, bool top);
    std::vector<uint32_t> thirds(const BigNum& numA, uint8_t ternary);


    BigNum Karatsuba_Inner(const BigNum& numAA, const BigNum& numBB);
    void Karatsuba(const BigNum& multiplicand);
    void NTT(BigNum& other);
    BigNum& operator *=(BigNum& other);
    BigNum operator * (BigNum& other);
    void to_power(uint32_t pow);




   
    BigNum divide(BigNum& dividend);
    BigNum& operator /= (BigNum& other);
    BigNum operator / (BigNum& other) const;
    BigNum operator% (BigNum& other) const;
    BigNum& operator%= (BigNum& other);





    inline friend std::ostream& operator<<(std::ostream& os, BigNum& out) {
        os << out.pollstring();
        return os;
    }


};


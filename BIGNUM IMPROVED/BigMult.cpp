#include "BigMult.h"

BigNum& BigNum::operator *=(BigNum& other) {
    if (this->getmaxfilledlimb() + other.getmaxfilledlimb() > 800) {
        if (this == &other) {
            BigNum copy;
            copy = other;
            this->NTT(copy);
        }
        else {
            this->NTT(other);
        }
    }
    else { this->Karatsuba(other); }

    return *this;
}
BigNum BigNum::operator * (BigNum& other) {
    BigNum copy(*this);
    copy *= other;
    return copy;
}

void BigNum::to_power(uint32_t pow) {
    uint32_t power = pow;

    if (power == 1) {
        return;
    }
    if (power == 0) {
        bits.assign(bits.size(), 0);
        bits[0] = 1;
        return;
    }

    BigNum result(bits.size());
    BigNum tmp(*this);
    int attempt = 0;
    while (power) {

        uint32_t log = log2(power);
        while (log) {
            tmp *= tmp;
            log--;
            std::cout << "DOUBLED";
        }
        if (attempt == 0) {
            result.add(tmp);
        }
        else {
            result *= tmp;
        }
        attempt++;
        power -= (1ULL << log2(power));

        tmp.frombignum(*this, true);
    }
    if (result.invalid()) {
        fail();
        return;
    }
    else {
        this->frombignum(result, true);
    }
}
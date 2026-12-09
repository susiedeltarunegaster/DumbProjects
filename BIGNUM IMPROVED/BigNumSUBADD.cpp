#include "BigNumSUBADD.h"


void BigNum::subtract(const BigNum& subtractand) {
    if (subtractand.sign == 1) {
        BigNum t;
        t.frombignum(subtractand, false);
        add(t);
        return;
    }
    if (sign) {
        uint32_t whom;
        (subtractand.getbits().size() > bits.size()) ? whom = subtractand.getbits().size() : whom = bits.size();
        BigNum t(whom);
        t.frombignum(*this, false);
        BigNum sub(subtractand);
        sub.frombignum(subtractand, false);
        t.add(sub);
        if (t.getmaxfilledlimb() > this->bits.size() - 1) {
            fail();
            return;

        }
        this->frombignum(t, 0);
        sign = 1;
        return;
    }
    else {
        if (subtractand > *this) {
            BigNum t;
            t.frombignum(subtractand, false);
            t.subtract(*this);
            if (t.getmaxfilledlimb() > this->bits.size() - 1) {
                fail();
                return;
            }
            this->frombignum(t, 0);
            sign = 1;
            return;
        }

    }


    uint64_t sum = 0;
    uint64_t owed = 0;
    auto& subtractbits = subtractand.getbits();
    for (int64_t i = 0; i <= subtractand.getmaxfilledlimb(); i++) {
        sum = 0;
        bits[i] >= subtractbits[i] ? sum = bits[i] - subtractbits[i] : owed = 1;
        if (owed > 0) {
            sum = ((1ULL << 32) + bits[i]) - subtractbits[i];
        }
        bits[i] = sum;

        uint32_t p = 1;

        while (owed) {
            if (i + p == bits.size()) {
                fail();
                return;
            }
            bits[i + p] > 0 ? sum = bits[i + p] - owed : owed = 1;
            if (bits[i + p] > 0) {
                owed = 0;
            }
            if (owed > 0) {
                sum = (1ULL << 32) - owed;
            }

            bits[i + p] = sum;
            p++;

        }
        owed = 0;

    }
    if (this->getmaxfilledlimb() == -1) {
        sign = 0;
    }
}

void BigNum::add(const BigNum& summand) {
    if (summand.sign == 1) {
        BigNum t;
        t.frombignum(summand, false);
        subtract(t);
        return;
    }
    if (sign) {
        uint32_t whom = std::max(
            (uint32_t)bits.size(),
            (uint32_t)summand.getbits().size()
        );

        BigNum t(whom);
        t.frombignum(*this, false);
        t.subtract(summand);
        if (t.invalid()) {
            fail();
            return;
        }
        frombignum(t, true);
        sign = !sign;
        if (this->getmaxfilledlimb() == -1) {
            sign = 0;
        }
        return;
    }
    else {
        if (summand.getmaxfilledlimb() >= (int64_t)bits.size()) {
            fail();
            return;
        }
    }
    int64_t max = summand.getmaxfilledlimb();
    if (max < 0) return;
    uint64_t carry = 0;
    uint64_t sum = 0;
    auto& summandbits = summand.getbits();

    for (uint32_t i = 0; i <= max; i++) {
        if (summandbits[i] == 0 && carry == 0) continue;
        sum = bits[i];

        sum += carry;

        sum += summandbits[i];

        carry = 0;
        if (sum >= (1ULL << 32)) {
            carry = 1;
            sum -= (1ULL << 32);
        }
        bits[i] = sum;
    }
    uint32_t i = max + 1;
    while (carry) {
        if (i == bits.size()) {
            fail();
            return;
        }
        sum = bits[i];

        sum += carry;



        carry = 0;
        if (sum >= (1ULL << 32)) {
            carry = 1;
            sum -= (1ULL << 32);
        }
        bits[i] = sum;
        i++;
    }
    if (this->getmaxfilledlimb() == -1) {
        sign = 0;
    }
}

BigNum& BigNum::operator += (const BigNum& other) {
    this->add(other);
    this->updatedstring = false;
    return *this;
}
BigNum& BigNum::operator -= (const BigNum& other) {
    this->subtract(other);
    this->updatedstring = false;
    return *this;
}
BigNum BigNum::operator+ (const BigNum& other) {
    BigNum tmp(*this);
    tmp += other;
    return tmp;
}
BigNum BigNum::operator- (const BigNum& other) {
    BigNum tmp(*this);
    tmp -= other;
    return tmp;
}

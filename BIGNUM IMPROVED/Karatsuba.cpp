#include "Karatsuba.h"


void BigNum::multiply(const BigNum& multiplicand) {

    const BigNum copy = *this;
    const auto& copybits = copy.getbits();
    const auto multiplicandbits = multiplicand.getbits();
    const int64_t topA = copy.getmaxfilledlimb();
    const int64_t topB = multiplicand.getmaxfilledlimb();
    if (topA == -1 || topB == -1) {
        bits.assign(bits.size(), 0);
        sign = 0;
        invalidated |= multiplicand.invalidated;
        return;
    }
    if (topA >= 0 && topB >= 0 && (topA + topB) >= bits.size()) {
        fail();
        return;
    }
    bits.assign(bits.size(), 0);
    sign = sign ^ multiplicand.sign;
    for (uint32_t i = 0; i <= topB; i++) {
        uint64_t carry = 0;

        for (uint32_t p = 0; p <= topA; p++) {

            uint64_t sum = copybits[p];
            sum *= multiplicandbits[i];
            sum += carry;
            carry = sum >> 32;
            sum = uint32_t(sum);
            sum += bits[i + p];
            bits[i + p] = uint32_t(sum);
            carry += (sum >> 32);




        }
        int j = 1;
        while (carry) {
            if (i + copy.getmaxfilledlimb() + j == bits.size()) {
                fail();
                return;
            }
            else {
                uint64_t sum = bits[i + copy.getmaxfilledlimb() + j];
                sum += carry;

                carry = sum >> 32;
                bits[i + copy.getmaxfilledlimb() + j] = uint32_t(sum);
                j++;
            }

        }

    }

}

BigNum BigNum::split(const BigNum& numA, bool top) {
    const auto& vars = numA.getbits();
    BigNum number(vars.size() / 2);

    std::vector<uint32_t> splitarray(vars.size() / 2, 0);

    for (int i = 0; i < (vars.size() / 2); i++) {
        splitarray[i] = vars[i + ((vars.size() / 2) * top)];
    }

    number.fromarray(splitarray);

    return number;

}

std::vector<uint32_t> BigNum::thirds(const BigNum& numA, uint8_t ternary) { //0 for the lowest half, 1 for the middle, 2 for the top half
    const auto& vars = numA.getbits();


    std::vector<uint32_t> splitarray(vars.size() / 3, 0);

    for (int i = 0; i < (vars.size() / 3); i++) {
        splitarray[i] = vars[i + ((vars.size() / 3) * ternary)];
    }



    return splitarray;

}




BigNum BigNum::Karatsuba_Inner(const BigNum& numAA, const BigNum& numBB) {
    const int64_t topA = numAA.getmaxfilledlimb(), topB = numBB.getmaxfilledlimb();
    if (topA == -1 || topB == -1) {
        BigNum r(1);
        r.fromstring("0");
        r.sign = 0;
        if (numAA.invalid() || numBB.invalid()) r.fail();
        return r;
    }
    if (topA + topB <= 300) {
        BigNum r(2 * numAA.getbits().size());
        r.frombignum(numAA, false);
        r.bits.resize(
            numAA.getbits().size() + numBB.getbits().size(),
            0
        );
        r.multiply(numBB);
        return r;
    }
    else {


        uint32_t ceiling = (uint32_t)((topA > topB ? topA : topB) + 1);

        ceiling += ceiling % 2;





        BigNum numA(ceiling);
        numA.frombignum(numAA, false);
        BigNum numB(ceiling);
        numB.frombignum(numBB, false);

        BigNum T0(ceiling); T0.frombignum(Karatsuba_Inner(split(numA, true), split(numB, true)), false);
        BigNum T2(ceiling); T2.frombignum(Karatsuba_Inner(split(numA, false), split(numB, false)), false);
        BigNum T1_Partial1(ceiling / 2 + 1); T1_Partial1.frombignum(split(numA, true), false);
        T1_Partial1.add(split(numA, false));
        BigNum T1_Partial2(ceiling / 2 + 1); T1_Partial2.frombignum(split(numB, true), false);
        T1_Partial2.add(split(numB, false));

        BigNum T1(ceiling + 2); T1.frombignum(Karatsuba_Inner(T1_Partial1, T1_Partial2), false);


        BigNum remove(ceiling + 2); remove.frombignum(T1, false);
        remove.subtract(T2);
        remove.subtract(T0);
        BigNum FINAL(2 * ceiling); FINAL.frombignum(T2, false);
        BigNum MIDDLESUM(ceiling + ceiling / 2 + 2); MIDDLESUM.frombignum(bitshifted(remove, ceiling / 2), false);
        BigNum TOPSUM(2 * ceiling);  TOPSUM.frombignum(bitshifted(T0, ceiling), false);
        FINAL.add(TOPSUM);
        FINAL.add(MIDDLESUM);
        return FINAL;
    }

}

void BigNum::Karatsuba(const BigNum& multiplicand) {
    bool temp2 = multiplicand.sign;
    int64_t TOPA = this->getmaxfilledlimb();
    int64_t TOPB = multiplicand.getmaxfilledlimb();
    if (TOPA == -1 || TOPB == -1) {
        bits.assign(bits.size(), 0);
        sign = 0;
        if (this->invalid() || multiplicand.invalid()) fail();
        return;
    }
    if (TOPA >= 0 && TOPB >= 0 && (TOPA + TOPB) >= bits.size()) {
        fail();
        return;
    }
    if (TOPA + TOPB + 2 < 300) {
        multiply(multiplicand); return;
    }

    uint32_t ceiling = (TOPA > TOPB) ? TOPA + 1 : TOPB + 1;

    BigNum numA(ceiling);
    numA.frombignum(*this, false);
    BigNum  numB(ceiling);
    numB.frombignum(multiplicand, false);
    bool temp = this->sign;
    frombignum(Karatsuba_Inner(numA, numB), false);
    this->sign = temp ^ temp2;


}


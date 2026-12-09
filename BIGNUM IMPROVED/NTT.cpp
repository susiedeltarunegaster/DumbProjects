#include "NTT.h"
#include "BigUtil.h"


#define int128_t std::_Unsigned128
std::vector<uint32_t> makebitreversed(const uint64_t& size) {
    std::vector<uint32_t> hello(size, 0);
    uint32_t nforlog = size;
    uint32_t log = 0;
    while (nforlog >>= 1) {
        log++;
    }
    log--;
    for (uint32_t i = 0; i < size; i++) {
        uint32_t number = i;

        uint32_t mask = 1 << log;
        uint32_t starter = 1;
        uint32_t reversed = 0;
        while (mask) {
            if (mask & number) {
                number ^= mask;
                reversed += starter;
            }
            starter <<= 1;
            mask >>= 1;
        }
        hello[i] = reversed;

    }
    return hello;
}

std::vector<uint64_t> pointwise(std::vector<uint64_t>& A, std::vector<uint64_t>& B, uint64_t root) {

    std::vector<uint64_t> copy = std::move(A);
    size_t i = 0;
    for (auto& c : copy) {

        c *= B[i]; // both can be 2 to the 32, so we avoid this via halves.

        c %= root;
        i++;
    }
    return copy;

}
uint64_t fastpow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}
uint64_t modexp(uint64_t root, uint32_t exponent, uint64_t ring) {
    return fastpow(root, exponent, ring);
}
uint64_t modexp(uint64_t root, uint32_t exponent, uint64_t ring, uint32_t num) {
    return fastpow(root, exponent % num, ring);
}
void precalculate(uint64_t who, uint64_t ring, uint64_t till, std::vector<uint64_t>& destination) {
    for (uint32_t i = 0; i < till; i++) {
        destination[i] = modexp(who, i, ring, till);
    }
}
void cheeseRingtheory(std::vector<uint64_t>& one, std::vector<uint64_t>& two) {
    uint32_t i = 0;

    for (auto& limb : one) {
        int64_t stand_in = std::move(limb);

        stand_in -= two[i];
        stand_in %= (int64_t)P;
        if (stand_in < 0) {
            stand_in += P;
        }
        stand_in *= P2inv;
        stand_in %= P;
        stand_in *= P2;
        stand_in += two[i];

        i++;
        limb = std::move(stand_in);
    }
}
template<int path>
void NTTfaster(std::vector<uint64_t>& values) {
    constexpr uint64_t prime = (path == 2 || path == 4 || path == 6 || path == 8 || path == 10 || path == 12) ? P2 : P;
    std::vector<uint32_t>* where = nullptr;
    switch (path) {
    case 0:  where = &bitreversedlow; break;
    case 1:  where = &bitreversedlowmid; break;
    case 2:  where = &bitreversedlowmid; break;
    case 3:  where = &bitreversedmid; break;
    case 4:  where = &bitreversedmid; break;
    case 5:  where = &bitreversedmidhi; break;
    case 6:  where = &bitreversedmidhi; break;
    case 7:  where = &bitreversedhi; break;
    case 8: where = &bitreversedhi; break;
    case 9:  where = &bitreversedphi; break;
    case 10: where = &bitreversedphi; break;
    case 11:  where = &bitreversedw; break;
    case 12: where = &bitreversedw; break;
    }
    std::vector<uint64_t>* reference = nullptr;
    uint64_t number = 0;
    switch (path) {
    case 0:   reference = &wprecalc; number = n; break;
    case 1:  reference = &wblprecalc; number = nbitlarger; break;
    case 2:  reference = &w2blprecalc; number = nbitlarger; break;
    case 3:  reference = &wLprecalc; number = nLarger; break;
    case 4:  reference = &w2Lprecalc; number = nLarger; break;
    case 5:  reference = &waprecalc; number = nalmost; break;
    case 6:  reference = &w2aprecalc; number = nalmost; break;
    case 7:  reference = &wMprecalc; number = nMAX; break;
    case 8:   reference = &w2Mprecalc; number = nMAX; break;
    case 9:  reference = &wpMprecalc; number = npastMAX; break;
    case 10:   reference = &w2pMprecalc; number = npastMAX; break;
    case 11:  reference = &wwprecalc; number = nwhy; break;
    case 12:   reference = &w2wprecalc; number = nwhy; break;
    }
    for (size_t i = 0; i < number; ++i) {
        size_t j = (*where)[i];
        if (j > i) std::swap(values[i], values[j]);
    }
    uint32_t size2 = values.size();
    uint32_t size = size2;



    for (uint32_t i = 0; i < log2(size2); i++) {
        uint32_t blockLen = 1u << i;
        uint32_t wstep = size2 >> (i + 1);

        for (uint32_t j = 0; j < size; j += 2) {
            uint32_t base0 = j << i;            // start of block j
            uint32_t base1 = base0 + blockLen;  // start of block j+1

            for (uint32_t q = 0; q < blockLen; q++) {
                uint64_t u = values[base0 + q];
                uint64_t v = ((*reference)[(wstep * q) & (number - 1)] * values[base1 + q]) % prime;

                uint64_t s = u + v;            if (s >= prime) s -= prime;
                int64_t  d = (int64_t)u - (int64_t)v;
                if (d < 0) d += (int64_t)prime;

                values[base0 + q] = s;
                values[base1 + q] = (uint64_t)d;
            }
        }
        size >>= 1;
    }




}
template<int path>
void INTTfaster(std::vector<uint64_t>& values) {
    constexpr uint64_t prime = (path == 2 || path == 4 || path == 6 || path == 8 || path == 10 || path == 12) ? P2 : P;
    std::vector<uint32_t>* where = nullptr;
    switch (path) {
    case 0:  where = &bitreversedlow; break;
    case 1:  where = &bitreversedlowmid; break;
    case 2:  where = &bitreversedlowmid; break;
    case 3:  where = &bitreversedmid; break;
    case 4:  where = &bitreversedmid; break;
    case 5:  where = &bitreversedmidhi; break;
    case 6:  where = &bitreversedmidhi; break;
    case 7:  where = &bitreversedhi; break;
    case 8: where = &bitreversedhi; break;
    case 9:  where = &bitreversedphi; break;
    case 10: where = &bitreversedphi; break;
    case 11:  where = &bitreversedw; break;
    case 12: where = &bitreversedw; break;
    }   uint32_t size2 = values.size();
    uint32_t size = size2;

    std::vector<uint64_t>* reference = nullptr;
    uint64_t number = n;
    switch (path) {
    case 0:   reference = &winvprecalc; number = n; break;
    case 1:  reference = &winvblprecalc; number = nbitlarger; break;
    case 2:  reference = &w2invblprecalc; number = nbitlarger; break;
    case 3:  reference = &winvLprecalc; number = nLarger; break;
    case 4:  reference = &w2invLprecalc; number = nLarger; break;
    case 5:  reference = &winvaprecalc; number = nalmost; break;
    case 6:  reference = &w2invaprecalc; number = nalmost; break;
    case 7:  reference = &winvMprecalc; number = nMAX; break;
    case 8:   reference = &w2invMprecalc; number = nMAX; break;
    case 9:  reference = &winvpMprecalc; number = npastMAX; break;
    case 10:   reference = &w2invpMprecalc; number = npastMAX; break;
    case 11:  reference = &winvwprecalc; number = nwhy; break;
    case 12:   reference = &w2invwprecalc; number = nwhy; break;
    }
    for (size_t i = 0; i < number; ++i) {
        size_t j = (*where)[i];
        if (j > i) std::swap(values[i], values[j]);
    }





    for (uint32_t i = 0; i < log2(size2); i++) {
        uint32_t blockLen = 1u << i;
        uint32_t wstep = size2 >> (i + 1);

        for (uint32_t j = 0; j < size; j += 2) {
            uint32_t base0 = j << i;            // start of block j
            uint32_t base1 = base0 + blockLen;  // start of block j+1

            for (uint32_t q = 0; q < blockLen; q++) {
                uint64_t u = values[base0 + q];
                uint64_t v = ((*reference)[(wstep * q) & (number - 1)] * values[base1 + q]) % prime;

                uint64_t s = u + v;            if (s >= prime) s -= prime;
                int64_t  d = (int64_t)u - (int64_t)v;
                if (d < 0) d += (int64_t)prime;

                values[base0 + q] = s;
                values[base1 + q] = (uint64_t)d;
            }
        }
        size >>= 1;
    }



    for (auto& value : values) {
        switch (path) {
        case 0: value *= ninv; break;
        case 1: value *= ninvbitlarger; break;
        case 2: value *= n2invbitlarger; break;
        case 3: value *= ninvLarger; break;
        case 4: value *= n2invLarger; break;
        case 5: value *= ninvalmost; break;
        case 6: value *= n2invalmost; break;
        case 7: value *= ninvMAX; break;
        case 8: value *= n2invMAX; break;
        case 9: value *= ninvpastMAX; break;
        case 10: value *= n2invpastMAX; break;
        case 11: value *= ninvwhy; break;
        case 12: value *= n2invwhy; break;
        }
        switch (path) {
        case 0: value %= P; break;
        case 1: value %= P; break;
        case 2: value %= P2; break;
        case 3: value %= P; break;
        case 4: value %= P2; break;
        case 5: value %= P; break;
        case 6: value %= P2; break;
        case 7: value %= P; break;
        case 8: value %= P2; break;
        case 9: value %= P; break;
        case 10: value %= P2; break;
        case 11: value %= P; break;
        case 12: value %= P2; break;
        }

    }
}

void BigNum::splitcurrent() {
    transformed.clear();
    for (auto& limb : bits) {

        transformed.push_back((uint8_t(limb))); //limbs are placed such that, from transformed.begin() to transformed.end() -1 we have: c, c1x1, c2x2, c3x3,c4x4..., aka our limbs are polynomials with x = 2 to the 8
        transformed.push_back(uint8_t(limb >> 8));
        transformed.push_back(uint8_t(limb >> 16));
        transformed.push_back(limb >> 24);
    }

}
void BigNum::touint32_t_self(std::vector<uint64_t>& A) {
    uint64_t carry = 0;
    for (uint32_t i = 0; i < A.size() / 4; i++) {
        int128_t number = carry;
        number += (uint64_t)A[i * 4];
        number += (uint64_t)A[i * 4 + 1] << 8;
        number += (uint64_t)A[i * 4 + 2] << 16;
        number += (uint64_t)A[i * 4 + 3] << 24;
        bits[i] = uint32_t(number);
        carry = uint64_t(number >> 32);
    }

}


void BigNum::NTT(BigNum& other) {
    uint32_t size = getsize();

    if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 4094) {
        other.pad(4096);
        this->pad(4096);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<0>(this->transformed);
        NTTfaster<0>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<0>(wot);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }
    }
    else if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 8190) {

        other.pad(8192);
        this->pad(8192);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<1>(this->transformed);
        NTTfaster<1>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<1>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<2>(this->transformed);
        NTTfaster<2>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<2>(tow);

        cheeseRingtheory(wot, tow); //CRT GARNER'S METHOD

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }
    }
    else if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 16382) {
        other.pad(16384);
        this->pad(16384);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<3>(this->transformed);
        NTTfaster<3>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<3>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<4>(this->transformed);
        NTTfaster<4>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<4>(tow);

        cheeseRingtheory(wot, tow);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }
    }
    else if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 32766) {
        other.pad(32768);
        this->pad(32768);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<5>(this->transformed);
        NTTfaster<5>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<5>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<6>(this->transformed);
        NTTfaster<6>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<6>(tow);

        cheeseRingtheory(wot, tow);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }
    }
    else if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 65534) {
        other.pad(65536);
        this->pad(65536);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<7>(this->transformed);
        NTTfaster<7>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<7>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<8>(this->transformed);
        NTTfaster<8>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<8>(tow);

        cheeseRingtheory(wot, tow);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }
    }
    else if (this->getmaxfilledlimb() + other.getmaxfilledlimb() <= 131070) {
        other.pad(131072);
        this->pad(131072);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<9>(this->transformed);
        NTTfaster<9>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<9>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<10>(this->transformed);
        NTTfaster<10>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<10>(tow);

        cheeseRingtheory(wot, tow);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }

    }
    else {
        other.pad(262144);
        this->pad(262144);
        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<11>(this->transformed);
        NTTfaster<11>(other.transformed);

        auto wot = pointwise(this->transformed, other.transformed, P);

        INTTfaster<11>(wot);

        this->splitcurrent();
        other.splitcurrent();
        NTTfaster<12>(this->transformed);
        NTTfaster<12>(other.transformed);

        auto tow = pointwise(this->transformed, other.transformed, P2);

        INTTfaster<12>(tow);

        cheeseRingtheory(wot, tow);

        this->touint32_t_self(wot);

        this->sign ^= other.sign;
        if (this->getmaxfilledlimb() == -1) {
            this->sign = 0;
        }


    }
    bits.resize(size);

    
}
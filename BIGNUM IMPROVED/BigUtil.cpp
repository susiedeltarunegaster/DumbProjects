#include "BigUtil.h"


std::vector<std::string> inninths(const std::string& str) {

    std::vector<std::string> returned = {};
    std::string ninedigits = "";
    std::string copy;
    size_t padding = 9 - (str.size() % 9);
    padding == 9 ? padding = 0 : padding;
    copy.assign(str.size() + padding, '0');

    for (size_t i = 0; i < copy.size(); i++) {
        if (padding > i) continue;
        copy[i] = str[i - padding];
    }
    for (size_t i = 0; i < copy.size(); i++) {
        ninedigits += copy[i];
        if (ninedigits.size() == 9) {
            returned.push_back(ninedigits);
            ninedigits.clear();
        }
    }

    return returned;
}




    BigNum::BigNum() = default;
    BigNum::BigNum(uint32_t limbs) {
        for (uint32_t i = 0; i < limbs; i++) {
            bits.push_back(0);
        }
    }

    BigNum::BigNum(const BigNum&) = default;
    void BigNum::pad(uint32_t size) {
        uint32_t previous = this->getmaxfilledlimb() + 1;
        bits.resize(size);

    }

    void BigNum::frombignum(const BigNum& other, bool keepsign) {
        if (&other == this) return;
        const size_t need = (size_t)(other.getmaxfilledlimb() + 1);
        if (bits.size() < need) bits.resize(need);
        std::fill(bits.begin(), bits.end(), 0);
        std::copy(other.bits.begin(), other.bits.begin() + need, bits.begin());
        invalidated = other.invalidated;
        this->updatedstring = other.updatedstring;
        sign = 0;
        if (keepsign) {
            sign = other.sign;
        }
    }
    const std::vector<uint32_t>& BigNum::getbits() const {
        return bits;
    }
    bool BigNum::invalid() const {
        return invalidated;
    }
    void BigNum::fail() {
        invalidated = true;
        bits.assign(bits.size(), 0);
        return;
    }

    void BigNum::tostring() {
        int64_t max = getmaxfilledlimb();
        if (max == -1) { DecimalValue = "0"; return; }

        std::vector<uint64_t> decimalvalues = { 0 };      // base 1e9, least significant first
        for (int64_t i = max; i >= 0; --i) {
            uint64_t carry = bits[i];
            for (size_t j = 0; j < decimalvalues.size(); ++j) {
                uint64_t mult = decimalvalues[j] * (1ULL << 32) + carry;
                decimalvalues[j] = mult % 1000000000ULL;
                carry = mult / 1000000000ULL;
            }
            while (carry) {
                decimalvalues.push_back(carry % 1000000000ULL);
                carry /= 1000000000ULL;
            }
        }
        DecimalValue = std::to_string(decimalvalues.back());
        for (int64_t i = (int64_t)decimalvalues.size() - 2; i >= 0; --i) {
            std::string chunk = std::to_string(decimalvalues[i]);
            DecimalValue += std::string(9 - chunk.size(), '0') + chunk;
        }
    }

    int64_t BigNum::getmaxfilledlimb() const {

        for (int64_t i = bits.size() - 1; i >= 0; i--) {


            if (bits[i] != 0) {
                return i;
            }

        }
        return -1;

    }

    void BigNum::fromstring(const std::string& value) { //MAKES THE NUMBER OUT OF A DECIMAL STRING. Returns nullptr when overflowed
        bits.assign(bits.size(), 0);
        sign = 0;
        DecimalValue = value;
        if (value[0] == '-') {
            sign = 1;

            DecimalValue.erase(DecimalValue.begin());
        }
        std::vector<std::string> base10 = inninths(DecimalValue);
        for (std::string& str : base10) {
            uint64_t carry = std::stoul(str);
            for (uint32_t& limb : bits) {
                uint64_t current = (uint64_t)limb * 1000000000 + carry;
                limb = uint32_t(current);
                carry = current >> 32;
            }
            if (carry) { fail(); return; }
        }

    }
    bool BigNum::operator >(const BigNum& other) const {
        if (sign != other.sign)
            return other.sign;
        if (other.getmaxfilledlimb() > this->getmaxfilledlimb()) {
            return (sign) ? true : false;
        }
        if (this->getmaxfilledlimb() > other.getmaxfilledlimb()) {
            return (sign) ? false : true;
        }
        const auto& otherbits = other.getbits();
        for (int64_t i = this->getmaxfilledlimb(); i >= 0; i--) {
            if (bits[i] > otherbits[i]) {
                return (sign) ? false : true;
            }
            else {
                if (bits[i] < otherbits[i]) {
                    return (sign) ? true : false;
                }
            }

        }
        return false;
    }
    bool BigNum::operator <(const BigNum& other) const {
        return other > *this;
    }
    bool BigNum::operator >= (const BigNum& other) const {
        return !(*this < other);
    }
    bool BigNum::operator <= (const BigNum& other) const {
        return !(*this > other);
    }
    bool BigNum::operator ==(const BigNum& other) const {
        const auto& bitsother = other.getbits();
        if (other.getmaxfilledlimb() < this->getmaxfilledlimb()) {
            return false;
        }
        else {
            if (this->getmaxfilledlimb() < other.getmaxfilledlimb()) { return false; }
            else if (this->getmaxfilledlimb() == -1) {
                return true;
            }
            else {
                for (int64_t i = this->getmaxfilledlimb(); i >= 0; i--) {
                    if (this->bits[i] != bitsother[i]) return false;
                }
                return true;
            }
        }

    }
    BigNum& BigNum::operator=(const BigNum& other) {
        if (this != &other) {
            frombignum(other, true);
            DecimalValue = other.DecimalValue;
            updatedstring = other.updatedstring;
        }
        return *this;
    }
    uint32_t BigNum::getsize() const {
        return bits.size();
    }
    std::vector<uint32_t> BigNum::giveshiftedsmaller(const uint32_t& limbamnt) const {
        if (limbamnt >= getsize()) return {};          // everything shifted out -> 0
        std::vector<uint32_t> vec(getsize() - limbamnt);
        for (uint32_t i = 0; i < vec.size(); i++)
            vec[i] = bits[i + limbamnt];
        return vec;
    }
    std::vector<uint32_t> BigNum::lowbits(const uint32_t& limbamnt) const {
        std::vector<uint32_t> vec(limbamnt, 0);
        const size_t n = std::min<size_t>(limbamnt, bits.size());
        for (size_t i = 0; i < n; i++)
            vec[i] = bits[i];
        return vec;
    }

    void BigNum::fromarray(std::vector<uint32_t> arr) {
        uint32_t size = bits.size();
        bits = std::move(arr);
        if (size == 0 || size < arr.size()) { return; }
        bits.resize(size);

    }

    BigNum& BigNum::bitshifted(BigNum& numA, uint32_t shiftamnt) {

        const auto vars = numA.getbits();

        numA.pad(vars.size() + shiftamnt);

        std::vector<uint32_t> shifted;

        shifted.assign(vars.size() + shiftamnt, 0);
        for (int i = 0; i < vars.size(); i++) {
            shifted[shiftamnt + i] = vars[i];
        }
        numA.fromarray(shifted);

        return numA;
    }
    std::vector<uint32_t> BigNum::bitshiftedarrayleft(const uint32_t& amnt) const {
        std::vector<uint32_t> copy(getsize() + amnt, 0);
        for (uint32_t i = 0; i < getsize(); i++) {
            copy[amnt + i] = bits[i];
        }
        return copy;
    }

    std::string BigNum::pollstring() const {
        int64_t max = getmaxfilledlimb();
        std::string getvalue = "";
        if (invalid()) {
            return "INVALID!";
        }
        if (max == -1) { getvalue = "0"; return getvalue; }

        std::vector<uint64_t> decimalvalues = { 0 };      // base 1e9, least significant first
        for (int64_t i = max; i >= 0; --i) {
            uint64_t carry = bits[i];
            for (size_t j = 0; j < decimalvalues.size(); ++j) {
                uint64_t mult = decimalvalues[j] * (1ULL << 32) + carry;
                decimalvalues[j] = mult % 1000000000ULL;
                carry = mult / 1000000000ULL;
            }
            while (carry) {                               // was: if (carry) push_back(carry)
                decimalvalues.push_back(carry % 1000000000ULL);
                carry /= 1000000000ULL;
            }
        }
        getvalue = std::to_string(decimalvalues.back());
        for (int64_t i = (int64_t)decimalvalues.size() - 2; i >= 0; --i) {
            std::string chunk = std::to_string(decimalvalues[i]);
            getvalue += std::string(9 - chunk.size(), '0') + chunk;
        }
        return (sign) ? "-" + getvalue : getvalue;
    }

    
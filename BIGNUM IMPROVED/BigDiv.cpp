#include "BigUtil.h"




struct decimalnumber {

    BigNum wholenumber;
    BigNum decimals;
    decimalnumber(const BigNum& n, const BigNum& decimal) {
        wholenumber.bits = n.bits;

        decimals.bits = decimal.bits;
    }
    decimalnumber() = default;


    decimalnumber& operator *=(BigNum& n) {
        if (decimals.getmaxfilledlimb() == -1) {
            wholenumber *= n;
        }
        else {
            BigNum decimalcopy(decimals.getsize() + wholenumber.getsize());
           
            decimalcopy = decimals;
            decimalcopy *= n;
           
            wholenumber *= n;
            BigNum New;
            New.fromarray(decimalcopy.giveshiftedsmaller(decimals.getsize()));
            wholenumber += New;
            
            decimals.fromarray(decimalcopy.lowbits(decimals.getsize()));
        }
        return *this;

    }

    BigNum& whole() {
        return wholenumber;
    }
    decimalnumber& multwithonly(const uint32_t limbamnt, decimalnumber n) {
       
      
        int64_t padder = (int64_t)std::max(n.decimals.getmaxfilledlimb(), decimals.getmaxfilledlimb()) + 1 - (int64_t)limbamnt;
        BigNum DecimalShrunk(limbamnt + 1);
        BigNum DecimalShrunk2(limbamnt + 1);
        if (padder >= 0) {
            DecimalShrunk.fromarray(decimals.giveshiftedsmaller(padder)); //resizes to decimal.size() - padder
            DecimalShrunk2.fromarray(n.decimals.giveshiftedsmaller(padder));
        }
        else {
            DecimalShrunk.fromarray(decimals.bitshiftedarrayleft(-padder));
            DecimalShrunk2.fromarray(n.decimals.bitshiftedarrayleft(-padder));
        }

        BigNum T1(DecimalShrunk.getsize() + n.wholenumber.getsize()+1);
        T1 = DecimalShrunk;
        T1*= n.wholenumber;
        BigNum T2(DecimalShrunk2.getsize() + wholenumber.getsize()+1);
        T2 = DecimalShrunk2;
        T2 *= wholenumber;

        BigNum T3(DecimalShrunk.getsize() + DecimalShrunk2.getsize() + 1);
        T3 = DecimalShrunk;
        T3 *= DecimalShrunk2;
        T3.fromarray(T3.giveshiftedsmaller(limbamnt));

        BigNum decimalpart(std::max({ T1.getsize(), T2.getsize(), T3.getsize() }) + 1);
        decimalpart = T1;
        decimalpart += T2;
        decimalpart += T3;

        BigNum Toresize(wholenumber.getsize() + decimals.getsize());
        if (padder >= 0) {
            Toresize.fromarray(decimalpart.bitshiftedarrayleft(padder));   //dec.size - padded + padded;
        }
        else {
            Toresize.fromarray(decimalpart.giveshiftedsmaller(-padder));
        }
        
           
        BigNum New;
        New.fromarray(Toresize.giveshiftedsmaller(decimals.getsize())); 

       
        wholenumber *= n.wholenumber;
        wholenumber += New;

        BigNum RERESIZED;
        RERESIZED.fromarray(Toresize.lowbits(decimals.getsize()));
        

        decimals = RERESIZED;

        return *this;
    }
    decimalnumber multwithBN(const uint32_t limbamnt, BigNum& n) { 
        decimalnumber copy = *this;
        
        if (decimals.getmaxfilledlimb() == -1) {
            copy.wholenumber *= n;
        }
        else {
            int64_t padder = (int64_t)(decimals.getmaxfilledlimb()) + 1 - (int64_t)limbamnt;
            int64_t reconstruct;
            BigNum DecimalShrunk(limbamnt);

            if (padder >= 0) {
                DecimalShrunk.fromarray(copy.decimals.giveshiftedsmaller(padder));

            }
            else {
                DecimalShrunk.fromarray(copy.decimals.bitshiftedarrayleft(-padder));

            }
            reconstruct = copy.decimals.getsize() - padder; // if padder is negative, more size :D

            BigNum decimalpart(n.getsize() + reconstruct + 1);

            decimalpart = DecimalShrunk;
            decimalpart.bits.resize(n.getsize() + reconstruct + 1);
            decimalpart *= n;

            BigNum New;
            New.fromarray(decimalpart.giveshiftedsmaller(reconstruct)); //wholesize + reconstruct - reconstruct = wholesize bits.
            copy.wholenumber *= n;
            copy.wholenumber += New;


            decimalpart.fromarray(decimalpart.lowbits(reconstruct)); //gives us reconstruct bits.



            if (padder >= 0) { //now we add what was missing or in excess
                decimalpart.fromarray(decimalpart.bitshiftedarrayleft(padder));

            }
            else {
                decimalpart.fromarray(decimalpart.giveshiftedsmaller(-padder));

            }

            copy.decimals = decimalpart;

            std::cout << "M_dec=" << DecimalShrunk.getmaxfilledlimb()
                << " M_n=" << n.getmaxfilledlimb()
                << " M_prod=" << decimalpart.getmaxfilledlimb()  // ← should be 530, not 529
                << " reconstruct=" << reconstruct
                << " New=" << New.getmaxfilledlimb()
                 << "\n";

            
            
        }
        return copy;
    }
    decimalnumber& operator *=(decimalnumber& n) { //we're not going to

        BigNum decimalpart(decimals.getsize() + wholenumber.getsize()+1);
        uint32_t decorigin = decimals.getsize();
        uint32_t ndecorigin = n.decimals.getsize();
        decimalpart = decimals * n.wholenumber + wholenumber * n.decimals;
        BigNum New;
        New.fromarray(decimalpart.giveshiftedsmaller(decorigin));
        wholenumber *= n.wholenumber;
        wholenumber += New;
        decimalpart.fromarray(decimalpart.lowbits(decorigin));
        BigNum decimalpart2(decorigin + ndecorigin);
        decimalpart2 = n.decimals;
        decimalpart2 *= decimals;

        decimals.bits.resize(decorigin);
        n.decimals.bits.resize(ndecorigin);
        BigNum New2;
        New2.fromarray(decimalpart2.giveshiftedsmaller(decimals.getsize()));
        decimalpart += New2;
        New.fromarray(decimalpart.giveshiftedsmaller(decimals.getsize()));
        decimals.fromarray(decimalpart.lowbits(decimals.getsize()));
        wholenumber += New;
        return *this;

    }
    decimalnumber& operator *=(decimalnumber n) { //we're not going to
      
        BigNum decimalpart(decimals.getsize() + wholenumber.getsize() + 1);
        uint32_t decorigin = decimals.getsize();
        uint32_t ndecorigin = n.decimals.getsize();
        decimalpart = decimals * n.wholenumber + wholenumber * n.decimals;
        BigNum New;
        New.fromarray(decimalpart.giveshiftedsmaller(decorigin));
        
        wholenumber *= n.wholenumber;
        wholenumber += New;
        
        decimalpart.fromarray(decimalpart.lowbits(decorigin));
        BigNum decimalpart2(decorigin + ndecorigin);
        decimalpart2 = n.decimals;
        decimalpart2 *= decimals;
       
        decimals.bits.resize(decorigin);
        n.decimals.bits.resize(ndecorigin);
        
        BigNum New2;
        New2.fromarray(decimalpart2.giveshiftedsmaller(decimals.getsize()));
        decimalpart += New2;
        New.fromarray(decimalpart.giveshiftedsmaller(decimals.getsize()));
        decimals.fromarray(decimalpart.lowbits(decimals.getsize()));
        wholenumber += New;
        return *this;
    }

    void extend(const uint32_t& finalsize) {
        decimals.fromarray(decimals.bitshiftedarrayleft(finalsize - decimals.getsize()));
    }

    decimalnumber operator *(BigNum& n) {
        decimalnumber copy = *this;
        copy *= n;
        return copy;
    }
    decimalnumber& operator-=(const decimalnumber& n) { //they'll be the same size XD
        BigNum copy(decimals.getsize() + wholenumber.getsize());
        copy.fromarray(wholenumber.bitshiftedarrayleft(decimals.getsize()));
        copy += decimals;
        BigNum copy2(decimals.getsize() + wholenumber.getsize());
        copy2.fromarray(n.wholenumber.bitshiftedarrayleft(decimals.getsize()));
        copy2 += n.decimals;

        copy -= copy2;
     
        wholenumber.fromarray(copy.giveshiftedsmaller(decimals.getsize()));
        decimals.fromarray(copy.lowbits(decimals.getsize()));

        return *this;

    }
    decimalnumber operator -(const decimalnumber& n) {
        decimalnumber copy = *this;
        copy -= n;
        return copy;
    }
    void fromdiv(const uint32_t& a, const uint32_t& b) {
        uint64_t acopy = a;
        acopy <<= 32;

        acopy /= b;
        wholenumber = uint32_t(acopy >> 32);
        decimals = uint32_t(acopy);
    }
};

BigNum BigNum::divide(BigNum& dividend) {
    if (dividend.getmaxfilledlimb() == -1) {

        BigNum::fail();
        BigNum invalid(1);
        invalid.fail();

        return invalid;
    }
    BigNum DivAbs;
    DivAbs.frombignum(dividend, 0);
    BigNum ThisAbs;
    ThisAbs.frombignum(*this, 0);
    if (DivAbs > ThisAbs) {

        BigNum copy(*this);
        bits.assign(bits.size(), 0);
        sign = 0;
        return copy;
    }
    if (dividend == *this) {
        BigNum copy(1);
        copy.fromstring("0");
        bits.assign(bits.size(), 0);
        bits[0] = 1;
        return copy;
    }


    const auto& dividendbits = dividend.getbits();
    if (dividend.getmaxfilledlimb() == 0) {
        std::vector<uint32_t> divisionbits;
        uint64_t number;
        uint64_t carry = 0;
        for (int64_t i = getmaxfilledlimb(); i >= 0; i--) {
            number = bits[i] + (carry << 32);
            divisionbits.push_back(number / dividendbits[0]);
            carry = number % dividendbits[0];
        }

        uint32_t p = 0;
        bits.assign(bits.size(), 0);
        for (int64_t i = divisionbits.size() - 1; i >= 0; i--) {
            bits[p] = divisionbits[i];
            p++;
        }BigNum A(1);
        A.fromstring(std::to_string(carry));
        A.sign = this->sign;
        if (A.getmaxfilledlimb() == -1) {
            A.sign = 0;
        }

        if (this->getmaxfilledlimb() == -1) {
            sign = 0;
        }
        return A;

    }
    else {
        bool originalsign = sign;
        bool originaldividendsign = dividend.sign;
        dividend.sign = 0;
        sign = 0;
        uint32_t desiredsize = (getmaxfilledlimb() + 3);
        BigNum Longprecision(getmaxfilledlimb() + 3);
        Longprecision.fromstring("0");
        BigNum Topbits(getmaxfilledlimb() - dividend.getmaxfilledlimb() + 1);
        Topbits.fromstring("0");
    
        double top = (double)dividend.bits[dividend.getmaxfilledlimb()];
        double r = 4294967296.0 / top;                        // 2^32 / top
        uint32_t x0 = (r >= 4294967296.0) ? 0xFFFFFFFFu : (uint32_t)r;

        decimalnumber Two(Topbits, Longprecision);
   
        Two.wholenumber.bits[0] = 2;

        Longprecision.bits[getmaxfilledlimb() + 2 - dividend.getmaxfilledlimb()] = x0;
        decimalnumber Tester(Topbits, Longprecision);

 
       
        uint32_t f = Tester.decimals.getsize();
        BigNum old(Tester.decimals.getsize());



   
        uint32_t maxIter = 2 * (uint32_t)std::ceil(std::log2(32.0 * f)) + 8;
        for (uint32_t it = 0; it < maxIter && old != Tester.decimals; it++) {
            old = Tester.decimals;
            Tester *= (Two - Tester * dividend);
        }
    
      
      
     
        Tester *= *this;

        BigNum OrigCopy(*this);
        OrigCopy.sign = 0;

        *this = Tester.whole();
        BigNum One(1);
        One.fromstring("1");
        BigNum Zero(1);
        Zero.fromstring("0");

        BigNum residue = OrigCopy - (*this * dividend);

        while (residue < Zero) { this->subtract(One); residue += dividend; }
        while (residue >= dividend) { this->add(One); residue -= dividend; 
        }
        residue.sign = originalsign;
        if (residue.getmaxfilledlimb() == -1) {
            residue.sign = 0;
        }

        if (this->getmaxfilledlimb() == -1) {
            sign = 0;
        }
        dividend.sign = originaldividendsign;
        this->sign = originalsign ^ dividend.sign;
        return residue;
    }

}

BigNum& BigNum::operator /= (BigNum& other) {
    this->divide(other);
    return *this;
}
BigNum BigNum::operator / (BigNum& other) const {
    BigNum copy(*this);
    copy /= other;
    return copy;
}
BigNum BigNum::operator% (BigNum& other) const {
    BigNum copy(*this);


    return copy.divide(other);
}
BigNum& BigNum::operator%= (BigNum& other)  {
    *this = this->divide(other);


    return *this;
}
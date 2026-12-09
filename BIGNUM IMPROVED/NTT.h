#pragma once
#include "BaseInclude.h"


constexpr uint64_t P = 998244353, P2 = 469762049;
extern uint64_t P2inv;
extern uint64_t n;
extern uint64_t w;
extern uint64_t winv;
extern uint64_t ninv;


extern uint64_t nbitlarger; // up to 4096 operands.
extern uint64_t wbitlarger;
extern uint64_t winvbitlarger;
extern uint64_t ninvbitlarger;
extern uint64_t w2bitlarge;
extern uint64_t w2invbitlarger;
extern uint64_t n2invbitlarger;

extern uint64_t nLarger; // up to 8096 operands.
extern uint64_t wLarger;
extern uint64_t winvLarger;
extern uint64_t ninvLarger;
extern uint64_t w2Larger;
extern uint64_t w2invLarger;
extern uint64_t n2invLarger;

extern uint64_t nalmost;
extern uint64_t walmost;
extern uint64_t winvalmost;
extern uint64_t ninvalmost;
extern uint64_t w2almost;
extern uint64_t w2invalmost;
extern uint64_t n2invalmost;

extern uint64_t nMAX; // up to 32389 operands. I wont need any of this but yeah its fun to try.
extern uint64_t wMAX;
extern uint64_t winvMAX;
extern uint64_t ninvMAX;
extern uint64_t w2MAX;
extern uint64_t w2invMAX;
extern uint64_t n2invMAX;
extern uint64_t npastMAX; // up to 32389 operands. I wont need any of this but yeah its fun to try.
extern uint64_t wpastMAX;
extern uint64_t winvpastMAX;
extern uint64_t ninvpastMAX;
extern uint64_t w2pastMAX;
extern uint64_t w2invpastMAX;
extern uint64_t n2invpastMAX;
extern uint64_t nwhy; // up to 32389 operands. I wont need any of this but yeah its fun to try.
extern uint64_t wwhy;
extern uint64_t winvwhy;
extern uint64_t ninvwhy;
extern uint64_t w2why;
extern uint64_t w2invwhy;
extern uint64_t n2invwhy;


extern std::vector<uint64_t> wprecalc;
extern std::vector<uint64_t> winvprecalc;
extern std::vector<uint64_t> wblprecalc;
extern std::vector<uint64_t> w2blprecalc;
extern std::vector<uint64_t> winvblprecalc;
extern std::vector<uint64_t> w2invblprecalc;
extern std::vector<uint64_t> wLprecalc;
extern std::vector<uint64_t> w2Lprecalc;
extern std::vector<uint64_t> winvLprecalc;
extern std::vector<uint64_t> w2invLprecalc;
extern std::vector<uint64_t> waprecalc;
extern std::vector<uint64_t> w2aprecalc;
extern std::vector<uint64_t> winvaprecalc;
extern std::vector<uint64_t> w2invaprecalc;
extern std::vector<uint64_t> wMprecalc;
extern std::vector<uint64_t> w2Mprecalc;
extern std::vector<uint64_t> winvMprecalc;
extern std::vector<uint64_t> w2invMprecalc;
extern std::vector<uint64_t> wpMprecalc;
extern std::vector<uint64_t> w2pMprecalc;
extern std::vector<uint64_t> winvpMprecalc;
extern std::vector<uint64_t> w2invpMprecalc;
extern std::vector<uint64_t> wwprecalc;
extern std::vector<uint64_t> w2wprecalc;
extern std::vector<uint64_t> winvwprecalc;
extern std::vector<uint64_t> w2invwprecalc;

extern std::vector<uint32_t> bitreversedlow;
extern std::vector<uint32_t> bitreversedlowmid;
extern std::vector<uint32_t> bitreversedmid;
extern std::vector<uint32_t> bitreversedmidhi;
extern std::vector<uint32_t> bitreversedhi;
extern std::vector<uint32_t> bitreversedphi;
extern std::vector<uint32_t> bitreversedw;


void precalculate(uint64_t who, uint64_t ring, uint64_t till, std::vector<uint64_t>& destination);
std::vector<uint64_t> pointwise(std::vector<uint64_t>& A, std::vector<uint64_t>& B, uint64_t root);
uint64_t fastpow(uint64_t base, uint64_t exp, uint64_t mod);
uint64_t modexp(uint64_t root, uint32_t exponent, uint64_t ring);
uint64_t modexp(uint64_t root, uint32_t exponent, uint64_t ring, uint32_t num);
std::vector<uint32_t> makebitreversed(const uint64_t& size);
void cheeseRingtheory(std::vector<uint64_t>& one, std::vector<uint64_t>& two);
template<int path>
void NTTfaster(std::vector<uint64_t>& values);
template<int path>
void INTTfaster(std::vector<uint64_t>& values);


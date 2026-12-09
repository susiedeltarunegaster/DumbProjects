// BIGNUM IMPROVED.cpp 



#include "BigUtil.h"
#include "NTT.h"
//more than 32744 limbs dont work!
//No division algorithm yet :u
using int128_t = std::_Unsigned128;





uint64_t P2inv = modexp(P2, P - 2, P);
uint64_t n = 16384;
uint64_t w = modexp(3, (P - 1) / n, P);
uint64_t winv = modexp(w, P - 2, P);
uint64_t ninv = modexp(n, P - 2, P);


uint64_t nbitlarger = 16384 << 1; // up to 4096 operands.
uint64_t wbitlarger = modexp(3, (P - 1) / nbitlarger, P);
uint64_t winvbitlarger = modexp(wbitlarger, P - 2, P);
uint64_t ninvbitlarger = modexp(nbitlarger, P - 2, P);
uint64_t w2bitlarger = modexp(3, (P2 - 1) / nbitlarger, P2);
uint64_t w2invbitlarger = modexp(w2bitlarger, P2 - 2, P2);
uint64_t n2invbitlarger = modexp(nbitlarger, P2 - 2, P2);

uint64_t nLarger = 16384 << 2; // up to 8096 operands.
uint64_t wLarger = modexp(3, (P - 1) / nLarger, P);
uint64_t winvLarger = modexp(wLarger, P - 2, P);
uint64_t ninvLarger = modexp(nLarger, P - 2, P);
uint64_t w2Larger = modexp(3, (P2 - 1) / nLarger, P2);
uint64_t w2invLarger = modexp(w2Larger, P2 - 2, P2);
uint64_t n2invLarger = modexp(nLarger, P2 - 2, P2);

uint64_t nalmost = 16384 << 3;
uint64_t walmost = modexp(3, (P - 1) / nalmost, P);
uint64_t winvalmost = modexp(walmost, P - 2, P);
uint64_t ninvalmost = modexp(nalmost, P - 2, P);
uint64_t w2almost = modexp(3, (P2 - 1) / nalmost, P2);
uint64_t w2invalmost = modexp(w2almost, P2 - 2, P2);
uint64_t n2invalmost = modexp(nalmost, P2 - 2, P2);

uint64_t nMAX = 16384 << 4; // up to 32389 operands. I wont need any of this but yeah its fun to try.
uint64_t wMAX = modexp(3, (P - 1) / nMAX, P);
uint64_t winvMAX = modexp(wMAX, P - 2, P);
uint64_t ninvMAX = modexp(nMAX, P - 2, P);
uint64_t w2MAX = modexp(3, (P2 - 1) / nMAX, P2);
uint64_t w2invMAX = modexp(w2MAX, P2 - 2, P2);
uint64_t n2invMAX = modexp(nMAX, P2 - 2, P2);
uint64_t npastMAX = 16384 << 5; // up to 32389 operands. I wont need any of this but yeah its fun to try.
uint64_t wpastMAX = modexp(3, (P - 1) / npastMAX, P);
uint64_t winvpastMAX = modexp(wpastMAX, P - 2, P);
uint64_t ninvpastMAX = modexp(npastMAX, P - 2, P);
uint64_t w2pastMAX = modexp(3, (P2 - 1) / npastMAX, P2);
uint64_t w2invpastMAX = modexp(w2pastMAX, P2 - 2, P2);
uint64_t n2invpastMAX = modexp(npastMAX, P2 - 2, P2);
uint64_t nwhy = 16384 << 6; // up to 32389 operands. I wont need any of this but yeah its fun to try.
uint64_t wwhy = modexp(3, (P - 1) / nwhy, P);
uint64_t winvwhy = modexp(wwhy, P - 2, P);
uint64_t ninvwhy = modexp(nwhy, P - 2, P);
uint64_t w2why = modexp(3, (P2 - 1) / nwhy, P2);
uint64_t w2invwhy = modexp(w2why, P2 - 2, P2);
uint64_t n2invwhy = modexp(nwhy, P2 - 2, P2);


std::vector<uint64_t> wprecalc(16384, 0);
std::vector<uint64_t> winvprecalc(16384, 0);
std::vector<uint64_t> wblprecalc(16384 << 1, 0);
std::vector<uint64_t> w2blprecalc(16384 << 1, 0);
std::vector<uint64_t> winvblprecalc(16384 << 1, 0);
std::vector<uint64_t> w2invblprecalc(16384 << 1, 0);
std::vector<uint64_t> wLprecalc(16384 << 2, 0);
std::vector<uint64_t> w2Lprecalc(16384 << 2, 0);
std::vector<uint64_t> winvLprecalc(16384 << 2, 0);
std::vector<uint64_t> w2invLprecalc(16384 << 2, 0);
std::vector<uint64_t> waprecalc(16384 << 3, 0);
std::vector<uint64_t> w2aprecalc(16384 << 3, 0);
std::vector<uint64_t> winvaprecalc(16384 << 3, 0);
std::vector<uint64_t> w2invaprecalc(16384 << 3, 0);
std::vector<uint64_t> wMprecalc(16384 << 4, 0);
std::vector<uint64_t> w2Mprecalc(16384 << 4, 0);
std::vector<uint64_t> winvMprecalc(16384 << 4, 0);
std::vector<uint64_t> w2invMprecalc(16384 << 4, 0);
std::vector<uint64_t> wpMprecalc(16384 << 5, 0);
std::vector<uint64_t> w2pMprecalc(16384 << 5, 0);
std::vector<uint64_t> winvpMprecalc(16384 << 5, 0);
std::vector<uint64_t> w2invpMprecalc(16384 << 5, 0);
std::vector<uint64_t> wwprecalc(16384 << 6, 0);
std::vector<uint64_t> w2wprecalc(16384 << 6, 0);
std::vector<uint64_t> winvwprecalc(16384 << 6, 0);
std::vector<uint64_t> w2invwprecalc(16384 << 6, 0);

std::vector<uint32_t> bitreversedlow = makebitreversed(n);
std::vector<uint32_t> bitreversedlowmid = makebitreversed(nbitlarger);
std::vector<uint32_t> bitreversedmid = makebitreversed(nLarger);
std::vector<uint32_t> bitreversedmidhi = makebitreversed(nalmost);
std::vector<uint32_t> bitreversedhi = makebitreversed(nMAX);
std::vector<uint32_t> bitreversedphi = makebitreversed(npastMAX);
std::vector<uint32_t> bitreversedw = makebitreversed(nwhy);

bool PROPERCHECK(BigNum& big, uint32_t i) {
    if (big.bits[0] != 1) {  std::cout << "LOWEST BITFAILURE:  " << 0; return false; }
    for (uint32_t p = 1; p < i; p++) {
        if (big.bits[p] != 0) {
            std::cout << "LOWEST BITFAILURE:  " << p; return false;
        }
        else {  }
    }if (big.bits[i] != 0xFFFFFFFE) { std::cout << "LOWEST BITFAILURE:  " << i; return false; }
    for (uint32_t p = i+1; p < 2 * i; p++) {
        if (big.bits[p] != 0xFFFFFFFF) {
            std::cout << "LOWEST BITFAILURE:  " << p; return false;
        }
        else {}
    } return true;
}

void randomize(BigNum& Big) {
    for (auto& limb : Big.bits) {
        limb = (uint16_t)rand() % (1ULL << 12) + ((uint64_t)rand() % (1ULL << 12) << 12) + ((uint64_t)rand() % (1ULL << 8) << 24);
    }
    Big.sign = rand() % 2;
}
void maximize(BigNum& Big) {
    for (auto& limb : Big.bits) {
        limb = 0xFFFFFFFF;
    }
    Big.sign = rand() % 2;
}
void nowify(std::chrono::time_point<std::chrono::steady_clock>& tp) {
    tp = std::chrono::steady_clock::now();
}
int main()
{
    precalculate(w, P, 16384, wprecalc);
    precalculate(winv, P, 16384, winvprecalc);
    precalculate(wbitlarger, P, 16384 << 1, wblprecalc);
    precalculate(w2bitlarger, P2, 16384 << 1, w2blprecalc);
    precalculate(winvbitlarger, P, 16384 << 1, winvblprecalc);
    precalculate(w2invbitlarger, P2, 16384 << 1, w2invblprecalc);
    precalculate(wLarger, P, 16384 << 2, wLprecalc);
    precalculate(w2Larger, P2, 16384 << 2, w2Lprecalc);
    precalculate(winvLarger, P, 16384 << 2, winvLprecalc);
    precalculate(w2invLarger, P2, 16384 << 2, w2invLprecalc);
    precalculate(walmost, P, 16384 << 3, waprecalc);
    precalculate(w2almost, P2, 16384 << 3, w2aprecalc);
    precalculate(winvalmost, P, 16384 << 3, winvaprecalc);
    precalculate(w2invalmost, P2, 16384 << 3, w2invaprecalc);
    precalculate(winvMAX, P, 16384 << 4, winvMprecalc);
    precalculate(w2invMAX, P2, 16384 << 4, w2invMprecalc);
    precalculate(wMAX, P, 16384 << 4, wMprecalc);
    precalculate(w2MAX, P2, 16384 << 4, w2Mprecalc);
    precalculate(winvpastMAX, P, 16384 << 5, winvpMprecalc);
    precalculate(w2invpastMAX, P2, 16384 << 5, w2invpMprecalc);
    precalculate(wpastMAX, P, 16384 << 5, wpMprecalc);
    precalculate(w2pastMAX, P2, 16384 << 5, w2pMprecalc);
    precalculate(winvwhy, P, 16384 << 6, winvwprecalc);
    precalculate(w2invwhy, P2, 16384 << 6, w2invwprecalc);
    precalculate(wwhy, P, 16384 << 6, wwprecalc);
    precalculate(w2why, P2, 16384 << 6, w2wprecalc);
    std::chrono::time_point<std::chrono::steady_clock> start;
    std::chrono::time_point<std::chrono::steady_clock> end;

   
  
    uint32_t workingcount = 0;
    for (int i = 2700; i < 120005; i += 10) {
        std::cout << "\n\nLIMBSMAX: " << i;
        BigNum Mroww(i);
        BigNum Mroww2(i);

        BigNum Mother(2 * i);

        randomize(Mroww);
        randomize(Mroww2);
        

        (Mroww > Mroww2) ? Mother = Mroww : Mother = Mroww2;

        (Mroww > Mroww2) ? Mother *= Mroww2 : Mother *= Mroww;

        (Mroww > Mroww2) ? Mother /= Mroww2 : Mother /= Mroww;
        
        if (Mroww > Mroww2) {
            if (Mother == Mroww) {
                std::cout << "\n\nTruthNuke";
            }
        } else {
            if (Mother == Mroww2) {
                std::cout << "\n\nTruthNuke";
            }
        }
       
    }
 

  
    


}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln

#include "matrix.hpp"
#include <chrono>
using Clock = std::chrono::steady_clock;

template<bool transposed>
void measure(int n) {
    Vec a(n*n), b(n*n), c(n*n);
    for (int r=0; r<=repeats; ++r) {
        fillAB(a,b,n,n);
        std::fill(c.begin(),c.end(),-1);
        auto start = Clock::now();
        if (transposed) flip(b,n);
        for (int i=0; i<n; ++i)
            for (int j=0; j<n; ++j) {
                double sum = 0;
                for (int k=0; k<n; ++k)
                    sum += a[i*n+k] * b[transposed ?
                                         j*n+k : k*n+j];
                c[i*n+j] = sum;
            }
        std::chrono::duration<double> t = Clock::now()-start;
        double e = error(c,n,n);
        if (e != 0) std::exit(2);
        if (r) record(transposed ? "seqT" : "seq",
                      n,n,1,r,t.count(),e);
    }
}
int main(int argc, char** argv) {
    const int n = argc==2 ? number(argv[1]) : 0;
    if (!n) return 1;
    measure<false>(n);
    measure<true>(n);
}

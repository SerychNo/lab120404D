#include "matrix.hpp"
#include <omp.h>

template<bool transposed>
void measure(int n, int p) {
    Vec a(n*n), b(n*n), c(n*n);
    for (int r=0; r<=repeats; ++r) {
        fillAB(a,b,n,n);
        std::fill(c.begin(),c.end(),-1);
        int actual = 0;
        double start = omp_get_wtime();
        if (transposed) flip(b,n);
        #pragma omp parallel num_threads(p)
        {
            #pragma omp single nowait
            actual = omp_get_num_threads();
            #pragma omp for schedule(static)
            for (int i=0; i<n; ++i)
                for (int j=0; j<n; ++j) {
                    double sum = 0;
                    for (int k=0; k<n; ++k)
                        sum += a[i*n+k] * b[transposed ?
                                             j*n+k : k*n+j];
                    c[i*n+j] = sum;
                }
        }
        double t = omp_get_wtime()-start;
        double e = error(c,n,n);
        if (e != 0 || actual != p) std::exit(2);
        if (r) record(transposed ? "ompT" : "omp",
                      n,n,actual,r,t,e);
    }
}
int main(int argc, char** argv) {
    if (argc != 3) return 1;
    int n = number(argv[1]), p = number(argv[2]);
    if (!n || !p || p>256) return 1;
    omp_set_dynamic(0);
    measure<false>(n,p);
    measure<true>(n,p);
}

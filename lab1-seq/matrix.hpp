#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
using Vec = std::vector<double>;
constexpr int repeats = 5;

inline int number(const char* s) {
    char* end = nullptr;
    long v = std::strtol(s, &end, 10);
    return end != s && !*end && v >= 1 && v <= 4096 ? int(v) : 0;
}
inline void fillAB(Vec& a, Vec& b, int n, int m) {
    for (int i=0; i<n; ++i)
        for (int j=0; j<n; ++j) {
            a[i*m+j] = (i+1)*(j+1);
            b[i*m+j] = (i+1)+2*(j+1);
        }
}
inline void flip(Vec& b, int m) {
    for (int i=0; i<m; ++i)
        for (int j=i+1; j<m; ++j)
            std::swap(b[i*m+j], b[j*m+i]);
}
inline double error(const Vec& c, int n, int m) {
    double s1 = 1.0*n*(n+1)/2;
    double s2 = 1.0*n*(n+1)*(2*n+1)/6;
    double e = 0;
    for (int i=0; i<m; ++i)
        for (int j=0; j<m; ++j) {
            double ref = (i<n && j<n) ?
                (i+1)*(s2+2*(j+1)*s1) : 0;
            double d = std::abs(c[i*m+j]-ref);
            if (!std::isfinite(d)) return -1;
            e = std::max(e,d);
        }
    return e;
}
inline void record(const char* mode, int n, int m, int p,
                   int run, double t, double e) {
    std::printf("%s,%d,%d,%d,%d,%.9f,%.0f\n",
                mode,n,m,p,run,t,e);
}

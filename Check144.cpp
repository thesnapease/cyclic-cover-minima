// Minimum cyclic difference cover modulo 144. Standalone C++17 verification.
// Build and run with  g++ -O3 -std=c++17 Check144.cpp -o Check144 && ./Check144
//
// A direct 14-mark witness is checked at the end. To rule out 13, project
// hypothetical marks onto Z/m for each divisor m in 9,18,36,72. Repetitions
// are allowed. Each nonzero residue t modulo m stands for 144/m nonzero
// residues modulo 144. Residue 0 stands for 144/m - 1 nonzero residues.
// Each of these needs a DIFFERENT ordered pair of distinct mark indices.
// Thus the lower limits tested in visit() are necessary even if several
// original marks have the same residue modulo m.
//
// Start from all 13-element multisets modulo 9. To double the modulus, split
// every multiplicity c at x between x and x+m in all c+1 ways. Every child
// has exactly one parent. No quotient by rotations or multipliers is used.
// Zero survivors at 72 rules out all 13-mark covers. A smaller cover could
// be enlarged to size 13, so it too is impossible.
//
// Method inspired by modular lifting in the Crazykimwipe repository
// https://github.com/Crazykimwipe/cyclic-difference-covers (other periods).
// This program makes no claim about historical priority.

#include <array>
#include <iostream>
using Histogram = std::array<int,72>;
long long tested[73]{}, passed[73]{};

void visit(const Histogram& f, int m);

void split(const Histogram& f, Histogram& child, int m, int x) {
    if (x == m) {
        visit(child, 2*m);
        return;
    }
    for (int low=0; low<=f[x]; ++low) {
        child[x] = low;
        child[x+m] = f[x] - low;
        split(f, child, m, x+1);
    }
}

void visit(const Histogram& f, int m) {
    ++tested[m];
    int equal = 0;
    for (int i=0; i<m; ++i) equal += f[i]*(f[i]-1);
    if (equal < 144/m-1) return;
    // Reversing each ordered pair gives the same count at m-t.
    for (int t=1; t<=m/2; ++t) {
        int pairs = 0;
        for (int i=0; i<m-t; ++i) pairs += f[i]*f[i+t];
        for (int i=m-t; i<m; ++i) pairs += f[i]*f[i+t-m];
        if (pairs < 144/m) return;
    }
    ++passed[m];
    if (m == 72) return;
    Histogram child{};
    split(f, child, m, 0);
}

void seed(Histogram& f, int x, int left) {
    if (x == 8) {
        f[x] = left;
        visit(f, 9);
        return;
    }
    for (int v=0; v<=left; ++v) {
        f[x] = v;
        seed(f, x+1, left-v);
    }
}

int main() {
    Histogram f{};
    seed(f, 0, 13);
    std::cout << "modulus  tested  passed\n";
    for (int m : {9,18,36,72})
        std::cout << m << "  " << tested[m] << "  " << passed[m] << '\n';
    constexpr int D[14] = {0,1,6,37,60,64,73,76,88,90,98,108,109,138};
    bool hit[144]{}, present[144]{};
    for (int x:D) {
        if (x<0 || x>=144 || present[x]) return 1;
        present[x] = true;
        for (int y:D) hit[(x-y+144)%144] = true;
    }
    for (bool covered:hit) if (!covered) return 1;
    if (tested[9]!=203490 || tested[72]==0 || passed[72]!=0) return 2;
    std::cout << "All 144 differences covered. Minimum = 14.\n";
}

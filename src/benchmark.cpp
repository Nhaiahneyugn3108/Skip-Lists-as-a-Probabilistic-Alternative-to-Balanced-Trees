#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include "SkipList.hpp"
#include "AVLTree.hpp"

using Clock = std::chrono::high_resolution_clock;

double toMs( Clock::time_point start, Clock::time_point end ) {
    return std::chrono::duration<double, std::milli> (end - start).count();
}

void runBenchmarkCase (int n, double p, unsigned int seed, bool sortedInput) {
    std::vector<int> data( n );
    std::iota(data.begin(), data.end(), 1);
    if ( !sortedInput ) {
        std::mt19937 g (seed);
        std::shuffle( data.begin(), data.end(), g );
    }

    int numQueries = std::min (n, 1000);
    std::vector<int> queries(data.begin(), data.begin() + numQueries );

    SkipList sl( 20, p, seed );
    auto t1 = Clock::now();
    for(int k : data) sl.insert (k);
    auto t2 = Clock::now ();

    long long slSteps = 0;
    auto t3 = Clock::now( );
    for (int q : queries) {
        bool found = false;
        slSteps += sl.searchWithSteps( q, found );
    }
    auto t4 = Clock::now();

    double slInsertMs = toMs (t1, t2);
    double slSearchMs = toMs( t3, t4);
    double slAvgSteps = static_cast<double>(slSteps) / numQueries;

    AVLTree avl;
    auto t5 = Clock::now();
    for ( int k : data ) avl.insert(k);
    auto t6 = Clock::now ();

    long long avlSteps = 0;
    auto t7 = Clock::now();
    for (int q : queries ) {
        bool found = false;
        avlSteps += avl.searchWithSteps (q, found);
    }
    auto t8 = Clock::now();

    double avlInsertMs = toMs(t5, t6 );
    double avlSearchMs = toMs ( t7, t8 );
    double avlAvgSteps = static_cast<double>( avlSteps ) / numQueries;

    std::cout << std::left
              << std::setw (10) << n
              << std::setw( 8 )  << (sortedInput ? "Sorted" : "Random")
              << std::setw(6)  << p
              << std::setw(6 )  << seed
              << std::setw ( 12 ) << std::fixed << std::setprecision(2) << slInsertMs
              << std::setw(12) << slSearchMs
              << std::setw( 10 ) << slAvgSteps
              << std::setw(10) << sl.getCurrentLevel ()
              << std::setw (12) << avlInsertMs
              << std::setw(12) << avlSearchMs
              << std::setw( 10 ) << avlAvgSteps
              << std::setw(8)  << avl.getTreeHeight( )
              << "\n";
}

int main () {
    std::vector<int> sizes = {100, 10000, 100000, 1000000};
    std::vector<unsigned int> seeds = {42, 123, 999};

    std::cout << std::left
              << std::setw(10) << "N"
              << std::setw ( 8 )  << "Input"
              << std::setw(6)  << "p"
              << std::setw( 6 )  << "Seed"
              << std::setw(12) << "SL_Ins(ms)"
              << std::setw (12) << "SL_Sea(ms)"
              << std::setw(10) << "SL_Steps"
              << std::setw( 10 ) << "SL_MaxL"
              << std::setw(12) << "AVL_Ins(ms)"
              << std::setw (12) << "AVL_Sea(ms)"
              << std::setw(10) << "AVL_Steps"
              << std::setw( 8 )  << "AVL_H"
              << "\n";
    std::cout << std::string( 116, '-' ) << "\n";

    for (int n : sizes) {
        for( double p : {0.5, 0.25} ) {
            for ( unsigned int seed : seeds ) {
                runBenchmarkCase(n, p, seed, false );
            }
        }
    }
    std::cout << "\n=== ADVERSARIAL TEST (SORTED ASCENDING, seed=42, p=0.5) ===\n";
    for (int n : {100, 10000, 100000} ) {
        runBenchmarkCase ( n, 0.5, 42, true );
    }

    return 0;
}
#include <iostream>
#include <omp.h>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
using namespace std::chrono;

void max_parallel(int* a, int start, int end, int id, int* shared);
int th_max(int* a, int n, int th_n);

int max_serial(int* arr, int n)
{
    int mx = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > mx) mx = arr[i];
    }
    return mx;
}

int the_max(int* a, int n)
{
    int m = a[0];
#pragma omp parallel for reduction(max:m)
    for (int i = 0; i < n; i++) {
        if (a[i] > m) m = a[i];
    }
    return m;
}

int th_max(int* a, int n, int th_n)
{
    if (n <= 0) return 0;
    if (n == 1) return a[0];
    if (n < 100000) return max_serial(a, n);

    if (th_n < 1) th_n = 1;
    if (th_n > n) th_n = n;

    vector<thread> ths;
    int* shared = new int[th_n];

    int base = n / th_n;
    int rem = n % th_n;

    for (int i = 0; i < th_n; ++i) {
        int start = i * base + (i < rem ? i : rem);
        int len = base + (i < rem ? 1 : 0);
        int end = start + len;

        if (len <= 0) {
            shared[i] = a[0];
            continue;
        }

        shared[i] = a[start];
        ths.emplace_back(max_parallel, a, start, end, i, shared);
    }

    for (auto& t : ths) t.join();

    int next_threads = (th_n / 2 > 0) ? th_n / 2 : 1;
    int result = th_max(shared, th_n, next_threads);

    delete[] shared;
    return result;
}

void max_parallel(int* a, int start, int end, int id, int* shared)
{
    int m = a[start];
    for (int i = start; i < end; ++i) {
        if (a[i] > m) m = a[i];
    }
    shared[id] = m;
}

int main()
{
    int num_threads = max(1u, thread::hardware_concurrency());

    const long int n = 90000000;
    long int N = 1;
    int runs = 0;
    double sum[3] = { 0,0,0 };

    for (; N < n; N *= 2)
    {
        int* arr = new int[N];

        random_device rd;
        mt19937 rng(rd());

        // within int range (no overflow)
        uniform_int_distribution<int> dist(1, 1000000000);

        for (long int k = 0; k < N; k++) {
            arr[k] = dist(rng);
        }

        if (N > 1000000) num_threads = 4;
        else num_threads = max(1u, thread::hardware_concurrency());

        cout << "the number of elements " << N << "\n\n";

        auto start1 = high_resolution_clock::now();
        int serialMax = max_serial(arr, (int)N);
        auto end1 = high_resolution_clock::now();
        auto dur1 = duration_cast<microseconds>(end1 - start1).count();

        cout << "Serial   Max = " << serialMax << "\n";
        cout << "Time = " << dur1 << " microseconds\n\n";

        auto start2 = high_resolution_clock::now();
        int parallelMax = th_max(arr, (int)N, num_threads);
        auto end2 = high_resolution_clock::now();
        auto dur2 = duration_cast<microseconds>(end2 - start2).count();

        cout << "Parallel Max = " << parallelMax << "\n";
        cout << "Time = " << dur2 << " microseconds\n\n";

        auto start3 = high_resolution_clock::now();
        int ompMax = the_max(arr, (int)N);
        auto end3 = high_resolution_clock::now();
        auto dur3 = duration_cast<microseconds>(end3 - start3).count();

        cout << "builtin Max = " << ompMax << "\n";
        cout << "Time = " << dur3 << " microseconds\n\n";

        sum[0] += dur1;
        sum[1] += dur2;
        sum[2] += dur3;
        runs++;

        delete[] arr;
    }

    cout << "avg of sequntial: " << sum[0] / runs << "\n\n";
    cout << "avg of our code : " << sum[1] / runs << "\n\n";
    cout << "avg of omp      : " << sum[2] / runs << "\n\n";

    cout << "sequntial VS omp parallel fuinction = " << sum[0] / sum[2] << "\n\n";
    cout << "our code  VS sequntial              = " << sum[0] / sum[1] << "\n\n";
    cout << "our code  VS omp parallel fuinction = " << sum[2] / sum[1] << "\n\n";

    return 0;
}

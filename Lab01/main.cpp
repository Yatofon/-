#include <iostream>
#include <string>
#include <ctime>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <thread> 

using namespace std;

void task1() {
    string s = "01234";
    for (int i = s.size() - 1; i >= 0; i--) {
        cout << s[i] << endl;
    }
}

__declspec(noinline) uint64_t factorial(int n) {
    uint64_t r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

void task2() {
    const int REPS = 10000000;
    volatile int n = 10;
    volatile uint64_t sink = 0;

    auto wall_start = chrono::steady_clock::now();
    clock_t start = clock();

    for (int i = 0; i < REPS; ++i) sink = sink + factorial(n);

    clock_t end = clock();
    auto wall_end = chrono::steady_clock::now();

    cout << "10! = " << factorial(10) << endl;
    cout << "clock = " << double(end - start) / CLOCKS_PER_SEC << " s" << endl;
    cout << "steady = " << chrono::duration<double>(wall_end - wall_start).count() << " s" << endl;
}

void calc_factorials() {
    volatile int n = 10;
    volatile uint64_t sink = 0;
    const int REPS = 10000000;
    for (int i = 0; i < REPS; ++i) sink = sink + factorial(n);
}

void task3_seq() {
    auto start = chrono::steady_clock::now();
    calc_factorials();
    calc_factorials();
    auto end = chrono::steady_clock::now();
    
    cout << "seq = " << chrono::duration<double>(end - start).count() << " s" << endl;
}

void task3_par() {
    auto start = chrono::steady_clock::now();
    
    thread thread1(calc_factorials);
    thread thread2(calc_factorials);
    thread1.join();
    thread2.join();
    
    auto end = chrono::steady_clock::now();
    cout << "par = " << chrono::duration<double>(end - start).count() << " s" << endl;
}

int main() {
    cout << endl << "Task 1" << endl;
    task1();
    cout << endl << "Task 2" << endl;
    task2();
    cout << endl << "Task 3" << endl;
    task3_seq();
    task3_par();
    return 0;
}
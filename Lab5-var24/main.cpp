#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <future>
#include <syncstream>
#include <vector>

using namespace std;

void run_task(const string& name, int seconds) {
    this_thread::sleep_for(chrono::seconds(seconds));
    osyncstream(cout) << name << endl;
}

void work() {
    auto start_time = chrono::high_resolution_clock::now();

    auto f_a2 = async(launch::async, run_task, "A2", 7);

    run_task("A1", 1);

    auto f_b1 = async(launch::async, run_task, "B1", 7);

    f_a2.wait();

    auto f_b3 = async(launch::async, run_task, "B3", 1);

    run_task("B2", 1);

    f_b1.wait();
    f_b3.wait();

    auto f_d = async(launch::async, run_task, "D", 1);

    run_task("C", 1);

    f_d.wait();

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::seconds>(end_time - start_time);

    osyncstream(cout) << duration.count() << "s" << endl;
    osyncstream(cout) << "Work is done!" << endl;
}

int main() {
    work();
    return 0;
}
#include <iostream>
#include <string>
#include <thread>
#include <future>
#include <chrono>
#include <syncstream>

using namespace std;


void process(const string& name, int duration_sec) {
    this_thread::sleep_for(chrono::seconds(duration_sec));
    osyncstream(cout) << name << " completed (" << duration_sec << "s)\n";
}


void slow(const string& name) {
    process(name, 7);
}


void quick(const string& name) {
    process(name, 1);
}

void work() {
    cout << "Work started..." << endl;
    auto start_time = chrono::steady_clock::now();


    promise<void> b2_b3_done_promise;
    future<void> b2_b3_done_future = b2_b3_done_promise.get_future();


    auto side_task = async(launch::async, [&b2_b3_done_promise]() {

        quick("B2");
        quick("B3");


        b2_b3_done_promise.set_value();


        slow("C2");
    });


    quick("A");
    slow("B1");


    b2_b3_done_future.wait();

    quick("C1");


    side_task.wait();

    quick("D");


    auto end_time = chrono::steady_clock::now();
    chrono::duration<double> elapsed = end_time - start_time;

    cout << "Total time: " << elapsed.count() << " seconds." << endl;
    cout << "Work is done!" << endl;
}

int main() {
    work();
    return 0;
}

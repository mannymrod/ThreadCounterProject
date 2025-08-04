/*
 * main.cpp
 *
 *  Created on: Aug 1, 2025
 *      Author: manuelrodriguez
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>

using namespace std;

mutex outputLock; // So our console doesn’t get messy with mixed outputs

// Function that counts up to 20
void countUp() {
    for (int i = 1; i <= 20; i++) {
        lock_guard<mutex> locker(outputLock);
        cout << "[Thread 1] Counting Up: " << i << endl;
        this_thread::sleep_for(chrono::milliseconds(200)); // Just slowing it down a bit
    }
}

// Function that counts down from 20 to 0
void countDown() {
    for (int i = 20; i >= 0; i--) {
        lock_guard<mutex> locker(outputLock);
        cout << "[Thread 2] Counting Down: " << i << endl;
        this_thread::sleep_for(chrono::milliseconds(200)); // Chill for a sec
    }
}

int main() {
    cout << "== Starting Thread Counter Project ==" << endl;

    // Let's kick off Thread 1 to count up
    thread t1(countUp);
    t1.join(); // Wait for t1 to finish before we start t2

    // Now start Thread 2 to count down
    thread t2(countDown);
    t2.join(); // Wait for t2 to finish

    cout << "== Both Threads Done! ==" << endl;

    return 0;
}




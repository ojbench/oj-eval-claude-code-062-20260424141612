#include <iostream>
#include <string>
#include "MemoryRiver.hpp"

// Define a simple test structure for demonstration
struct TestData {
    int a;
    double b;
    char c;

    TestData() : a(0), b(0.0), c(' ') {}
    TestData(int a, double b, char c) : a(a), b(b), c(c) {}
};

int main() {
    // Create a MemoryRiver instance for TestData with 2 info integers
    MemoryRiver<TestData, 2> river("data.bin");

    // Initialize the file
    river.initialise();

    // Write some test data
    TestData data1(42, 3.14, 'X');
    TestData data2(100, 2.71, 'Y');

    int index1 = river.write(data1);
    int index2 = river.write(data2);

    // Update the first data
    data1.a = 999;
    river.update(data1, index1);

    // Read the data back
    TestData read_data;
    river.read(read_data, index1);

    // Output the result to verify
    std::cout << "Read data: " << read_data.a << ", " << read_data.b << ", " << read_data.c << std::endl;

    // Write info values
    river.write_info(123, 1);  // Write 123 to first info int
    river.write_info(456, 2);  // Write 456 to second info int

    // Read info values back
    int info1, info2;
    river.get_info(info1, 1);
    river.get_info(info2, 2);

    std::cout << "Info values: " << info1 << ", " << info2 << std::endl;

    return 0;

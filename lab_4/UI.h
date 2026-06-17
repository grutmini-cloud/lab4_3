#pragma once

#include <iostream>

#include "ArraySequence.h"
#include "ArrayGenerator.h"
#include "NaturalGenerator.h"
#include "cardinal.h"
#include "LazySequence.h"

#include "ReadOnlyStream.h"
#include "WriteOnlyStream.h"

#include "OnlineStatistics.h"

#include "Tests.h"

class UI {
private:

    static int DoubleValue(int x) {
        return x * 2;
    }

    static bool IsEven(int x) {
        return x % 2 == 0;
    }

    static int Sum(int a, int b) {
        return a + b;
    }

    static void DemoNaturalNumbers() {
        auto* gen = new NaturalGenerator<int>();

        LazySequence<int> lazy(gen);

        int count;

        std::cout << "How many numbers: ";
        std::cin >> count;

        std::cout << "\nResult:\n";

        for (int i = 0; i < count; i++) {
            std::cout << lazy.Get(i) << " ";
        }

        std::cout << "\n";
    }

    static void DemoStatistics() {
        ArraySequence<int> seq;

        int n;

        std::cout << "Number of elements: ";
        std::cin >> n;

        for (int i = 0; i < n; i++) {
            int value;

            std::cout << "Element " << i + 1 << ": ";
            std::cin >> value;

            seq.Append(value);
        }

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        ReadOnlyStream<int> stream(&lazy);

        OnlineStatistics<int> stats;

        std::cout << "\nProcessing stream\n\n";

        while (!stream.IsEndOfStream()) {

            int value = stream.Read();

            stats.Add(value);

            std::cout << "Read: " << value << "\n";
            std::cout << "Count: " << stats.GetCount() << "\n";
            std::cout << "Sum: " << stats.GetSum() << "\n";
            std::cout << "Min: " << stats.GetMin() << "\n";
            std::cout << "Max: " << stats.GetMax() << "\n";
            std::cout << "Average: " << stats.GetAverage() << "\n";
            std::cout << "--------------------------\n";
        }
    }

    static void StressTest() {
        OnlineStatistics<int> stats;

        for (int i = 0; i < 100000; i++) {
            stats.Add(i);
        }

        std::cout << "\nStress test finished\n\n";

        std::cout << "Count: " << stats.GetCount() << "\n";
        std::cout << "Sum: " << stats.GetSum() << "\n";
        std::cout << "Min: " << stats.GetMin() << "\n";
        std::cout << "Max: " << stats.GetMax() << "\n";
        std::cout << "Average: " << stats.GetAverage() << "\n";
    }

    static void DemoLazyOperations() {
    ArraySequence<int> seq;

    int n;

    std::cout << "Number of elements: ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        int value;

        std::cout << "Element " << i + 1 << ": ";
        std::cin >> value;

        seq.Append(value);
    }

    auto* gen = new ArrayGenerator<int>(seq);

    LazySequence<int> lazy(gen);

    int choice = -1;

    while (choice != 0) {

        std::cout << "\n===== LAZY SEQUENCE =====\n";
        std::cout << "1. Print sequence\n";
        std::cout << "2. Append\n";
        std::cout << "3. Prepend\n";
        std::cout << "4. InsertAt\n";
        std::cout << "5. Get element\n";
        std::cout << "6. Map(x * 2)\n";
        std::cout << "7. Where(even)\n";
        std::cout << "8. Reduce(sum)\n";
        std::cout << "0. Back\n";

        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {

            case 1: {
                auto materialized = lazy.Materialize();

                for (int i = 0; i < materialized.GetLength(); i++) {
                    std::cout << materialized.Get(i) << " ";
                }

                std::cout << "\n";
                break;
            }

            case 2: {
                int value;

                std::cout << "Value: ";
                std::cin >> value;

                lazy.Append(value);

                break;
            }

            case 3: {
                int value;

                std::cout << "Value: ";
                std::cin >> value;

                lazy.Prepend(value);

                break;
            }

            case 4: {
                int value;
                int index;

                std::cout << "Value: ";
                std::cin >> value;

                std::cout << "Index: ";
                std::cin >> index;

                lazy.InsertAt(value, index);

                break;
            }

            case 5: {
                int index;

                std::cout << "Index: ";
                std::cin >> index;

                try {
                    std::cout << lazy.Get(index) << "\n";
                }
                catch (...) {
                    std::cout << "Invalid index\n";
                }

                break;
            }

            case 6: {
                auto result = lazy.Map(DoubleValue);

                for (int i = 0; i < result.GetLength(); i++) {
                    std::cout << result.Get(i) << " ";
                }

                std::cout << "\n";
                break;
            }

            case 7: {
                auto result = lazy.Where(IsEven);

                for (int i = 0; i < result.GetLength(); i++) {
                    std::cout << result.Get(i) << " ";
                }

                std::cout << "\n";
                break;
            }

            case 8: {
                std::cout << "Result = "
                          << lazy.Reduce(Sum, 0)
                          << "\n";
                break;
            }

            case 0:
                break;

            default:
                std::cout << "Wrong command\n";
        }
    }
}

public:

    static void Run() {

        int choice = -1;

        while (choice != 0) {

            std::cout << "\n========== MENU ==========\n";
            std::cout << "1. Run tests\n";
            std::cout << "2. Infinite natural sequence\n";
            std::cout << "3. Online statistics\n";
            std::cout << "4. Stress test (100000 elements)\n";
            std::cout << "5. Lazy operations demo\n";
            std::cout << "0. Exit\n";

            std::cout << "\nChoice: ";
            std::cin >> choice;

            switch (choice) {

                case 1:
                    Tests::RunAll();
                    break;

                case 2:
                    DemoNaturalNumbers();
                    break;

                case 3:
                    DemoStatistics();
                    break;

                case 4:
                    StressTest();
                    break;

                case 5:
                    DemoLazyOperations();
                    break;

                case 0:
                    break;

                default:
                    std::cout << "Wrong command\n";
            }
        }
    }
};
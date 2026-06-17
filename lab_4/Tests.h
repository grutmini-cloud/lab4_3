#pragma once

#include <cassert>
#include <iostream>

#include "ArraySequence.h"
#include "ArrayGenerator.h"
#include "NaturalGenerator.h"
#include "LazySequence.h"
#include "OnlineStatistics.h"
#include "ReadOnlyStream.h"
#include "WriteOnlyStream.h"

class Tests {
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

public:

    static void TestArraySequence() {
        ArraySequence<int> seq;

        seq.Append(10);
        seq.Append(20);
        seq.Append(30);

        assert(seq.GetLength() == 3);
        assert(seq.Get(0) == 10);
        assert(seq.Get(1) == 20);
        assert(seq.Get(2) == 30);

        std::cout << "TestArraySequence OK\n";
    }

    static void TestLazySequence() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(2);
        seq.Append(3);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        assert(lazy.Get(0) == 1);
        assert(lazy.Get(1) == 2);
        assert(lazy.Get(2) == 3);

        std::cout << "TestLazySequence OK\n";
    }

    static void TestMaterialization() {
        auto* gen = new NaturalGenerator<int>();

        LazySequence<int> lazy(gen);

        lazy.Get(5);

        assert(lazy.GetMaterializedCount() == 6);

        std::cout << "TestMaterialization OK\n";
    }

    static void TestMap() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(2);
        seq.Append(3);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        auto result = lazy.Map(DoubleValue);

        assert(result.GetLength() == 3);
        assert(result.Get(0) == 2);
        assert(result.Get(1) == 4);
        assert(result.Get(2) == 6);

        std::cout << "TestMap OK\n";
    }

    static void TestWhere() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(2);
        seq.Append(3);
        seq.Append(4);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        auto result = lazy.Where(IsEven);

        assert(result.GetLength() == 2);
        assert(result.Get(0) == 2);
        assert(result.Get(1) == 4);

        std::cout << "TestWhere OK\n";
    }

    static void TestReduce() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(2);
        seq.Append(3);
        seq.Append(4);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        int result = lazy.Reduce(Sum, 0);

        assert(result == 10);

        std::cout << "TestReduce OK\n";
    }

    static void TestSubsequence() {
        ArraySequence<int> seq;

        seq.Append(10);
        seq.Append(20);
        seq.Append(30);
        seq.Append(40);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        auto result = lazy.GetSubsequence(1, 2);

        assert(result.GetLength() == 2);
        assert(result.Get(0) == 20);
        assert(result.Get(1) == 30);

        std::cout << "TestSubsequence OK\n";
    }

    static void TestInfiniteSequence() {
        auto* gen = new NaturalGenerator<int>();

        LazySequence<int> lazy(gen);

        assert(lazy.Get(1000) == 1000);
        assert(lazy.GetMaterializedCount() == 1001);

        std::cout << "TestInfiniteSequence OK\n";
    }

    static void TestCardinal() {
        auto* gen = new NaturalGenerator<int>();

        LazySequence<int> lazy(gen);

        assert(lazy.GetLength().IsInfinite());

        std::cout << "TestCardinal OK\n";
    }

    static void TestAppend() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(2);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        lazy.Get(0);
        lazy.Get(1);

        lazy.Append(3);

        assert(lazy.Get(0) == 1);
        assert(lazy.Get(1) == 2);
        assert(lazy.Get(2) == 3);

        std::cout << "TestAppend OK\n";
    }

    static void TestPrepend() {
        ArraySequence<int> seq;

        seq.Append(2);
        seq.Append(3);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        lazy.Prepend(1);

        assert(lazy.GetFirst() == 1);
        assert(lazy.Get(1) == 2);
        assert(lazy.Get(2) == 3);

        std::cout << "TestPrepend OK\n";
    }

    static void TestInsertAt() {
        ArraySequence<int> seq;

        seq.Append(1);
        seq.Append(3);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        lazy.InsertAt(2, 1);

        assert(lazy.Get(0) == 1);
        assert(lazy.Get(1) == 2);
        assert(lazy.Get(2) == 3);

        std::cout << "TestInsertAt OK\n";
    }

    static void TestConcat() {
        ArraySequence<int> seq1;
        seq1.Append(1);
        seq1.Append(2);

        ArraySequence<int> seq2;
        seq2.Append(3);
        seq2.Append(4);

        auto* gen1 = new ArrayGenerator<int>(seq1);
        auto* gen2 = new ArrayGenerator<int>(seq2);

        LazySequence<int> lazy1(gen1);
        LazySequence<int> lazy2(gen2);

        auto result = lazy1.Concat(lazy2);

        assert(result.GetLength() == 4);

        assert(result.Get(0) == 1);
        assert(result.Get(1) == 2);
        assert(result.Get(2) == 3);
        assert(result.Get(3) == 4);

        std::cout << "TestConcat OK\n";
    }

    static void TestReadOnlyStream() {
        ArraySequence<int> seq;

        seq.Append(10);
        seq.Append(20);

        auto* gen = new ArrayGenerator<int>(seq);

        LazySequence<int> lazy(gen);

        ReadOnlyStream<int> stream(&lazy);

        assert(stream.Read() == 10);
        assert(stream.Read() == 20);
        assert(stream.GetPosition() == 2);

        std::cout << "TestReadOnlyStream OK\n";
    }

    static void TestWriteOnlyStream() {
        WriteOnlyStream<int> stream;

        stream.Write(10);
        stream.Write(20);

        assert(stream.GetPosition() == 2);

        std::cout << "TestWriteOnlyStream OK\n";
    }

    static void TestStatistics() {
        OnlineStatistics<int> stat;

        stat.Add(10);
        stat.Add(20);
        stat.Add(30);

        assert(stat.GetMin() == 10);
        assert(stat.GetMax() == 30);
        assert(stat.GetAverage() == 20);
        assert(stat.GetCount() == 3);

        std::cout << "TestStatistics OK\n";
    }

    static void RunAll() {
        TestArraySequence();
        TestLazySequence();
        TestMaterialization();

        TestMap();
        TestWhere();
        TestReduce();

        TestSubsequence();

        TestInfiniteSequence();
        TestCardinal();
        TestPrepend();
        TestInsertAt();
        TestConcat();

        TestReadOnlyStream();
        TestWriteOnlyStream();

        TestStatistics();

        std::cout << "\n====================\n";
        std::cout << "ALL TESTS PASSED\n";
        std::cout << "====================\n";
    }
};
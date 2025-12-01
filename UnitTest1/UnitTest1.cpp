#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab7.1.rec/Lab7.1.rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        // ---------------------------------------------------------
        // Тест №1 — рекурсивний Change
        // ---------------------------------------------------------
        TEST_METHOD(TestChangeRec)
        {
            const int rows = 2;
            const int cols = 3;

            int** a = new int* [rows];
            a[0] = new int[cols] {1, 2, 3};
            a[1] = new int[cols] {4, 5, 6};

            Change(a, 0, 1, cols);

            Assert::AreEqual(4, a[0][0]);
            Assert::AreEqual(5, a[0][1]);
            Assert::AreEqual(6, a[0][2]);

            Assert::AreEqual(1, a[1][0]);
            Assert::AreEqual(2, a[1][1]);
            Assert::AreEqual(3, a[1][2]);

            delete[] a[0];
            delete[] a[1];
            delete[] a;
        }


        // ---------------------------------------------------------
        // Тест №2 — рекурсивний Calc
        // ---------------------------------------------------------
        TEST_METHOD(TestCalcRec)
        {
            const int rows = 2;
            const int cols = 3;

            int** a = new int* [rows];
            a[0] = new int[cols] {5, 7, 10};   
            a[1] = new int[cols] {12, 15, 4}; 

            int S = 0, k = 0;

            Calc(a, rows, cols, S, k);

            Assert::AreEqual(23, S);  
            Assert::AreEqual(3, k);   

            // перевірка заміни нулями
            Assert::AreEqual(0, a[0][1]);
            Assert::AreEqual(0, a[1][0]);
            Assert::AreEqual(0, a[1][2]);

            delete[] a[0];
            delete[] a[1];
            delete[] a;
        }


        // ---------------------------------------------------------
        // Тест №3 — рекурсивний Sort
        // ---------------------------------------------------------
        TEST_METHOD(TestSortRec)
        {
            const int rows = 3;
            const int cols = 5;

            int** a = new int* [rows];
            a[0] = new int[cols] {3, 2, 0, 7, 0};
            a[1] = new int[cols] {1, 9, 0, 1, 0};
            a[2] = new int[cols] {3, 5, 0, 4, 0};


            Sort(a, rows, cols);

            Assert::AreEqual(1, a[0][0]);
            Assert::AreEqual(3, a[1][0]);
            Assert::AreEqual(5, a[1][1]);
            Assert::AreEqual(3, a[2][0]); 
            Assert::AreEqual(2, a[2][1]);

            delete[] a[0];
            delete[] a[1];
            delete[] a[2];
            delete[] a;
        }
	};
}

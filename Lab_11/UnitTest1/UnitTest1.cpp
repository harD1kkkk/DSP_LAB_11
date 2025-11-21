#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_11/Lab_11.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
    public:

        TEST_METHOD(TestShortestPaths)
        {
            n = 4;
            m = 5;

            const int INF = 1000000000;

            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    dist[i][j] = INF;
                    nextVertex[i][j] = -1;
                }
                dist[i][i] = 0;
                nextVertex[i][i] = i;
            }


            dist[0][1] = 3;  nextVertex[0][1] = 1;
            dist[0][2] = 10; nextVertex[0][2] = 2;
            dist[1][2] = 1;  nextVertex[1][2] = 2;
            dist[2][3] = 2;  nextVertex[2][3] = 3;
            dist[0][3] = 100; nextVertex[0][3] = 3;

            floydWarshall();

            Assert::AreEqual(4, dist[0][2]);

            Assert::AreEqual(6, dist[0][3]);

            Assert::AreEqual(3, dist[1][3]);

            Assert::AreEqual(INF, dist[2][0]);

            Assert::AreEqual(1, nextVertex[0][3]);

            Assert::AreEqual(2, nextVertex[1][3]);
        }
    };
}

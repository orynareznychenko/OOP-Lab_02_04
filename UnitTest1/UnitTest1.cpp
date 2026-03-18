#include "pch.h"
#include "CppUnitTest.h"
#include "../ООП_РІ-13_Резниченко_ЛР-2.4.1/Matrix.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// Створюємо матрицю 2x2
			Matrix m(2);
			m[0][0] = 10;
			m[0][1] = 2;
			m[1][0] = 5;
			m[1][1] = 20;

			// Норма = |max - min| = |20 - 2| = 18
			Assert::AreEqual(18, m.calculateNorm());
		}
	};
}

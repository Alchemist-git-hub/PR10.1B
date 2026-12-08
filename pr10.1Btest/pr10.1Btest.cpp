#include "pch.h"
#include "CppUnitTest.h"
#include "../PR10.1B/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace pr101Btest
{
	TEST_CLASS(pr101Btest)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			Student students[4] = {
				{"Smith", 1, KN, 5, 5, 5},
				{"Brown", 2, INF, 5, 4, 5},
				{"Wilson", 1, ME, 4, 4, 5},
				{"Taylor", 3, FI, 5, 4, 4}
			};

			double result = AverageAbove45(students, 4);

			Assert::AreEqual(50.0, result, 0.001);
		}
	};
}

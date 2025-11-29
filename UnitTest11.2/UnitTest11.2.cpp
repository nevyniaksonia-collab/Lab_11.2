#include "pch.h"
#include "CppUnitTest.h"
#include <fstream> 
#include <cstdio>
#define UNIT_TEST 

#include "../Lab_11.2/Lab_11.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
	TEST_CLASS(MaxDigitsTests)
	{
	public:


		TEST_METHOD(Test_String_Simple)
		{
			size_t res = MaxLengthInString("text123text");
			Assert::AreEqual((size_t)3, res);
		}

		TEST_METHOD(Test_String_NoDigits)
		{
			size_t res = MaxLengthInString("No digits here");
			Assert::AreEqual((size_t)0, res);
		}

		TEST_METHOD(Test_String_AllDigits)
		{
			size_t res = MaxLengthInString("12345");
			Assert::AreEqual((size_t)5, res);
		}

		TEST_METHOD(Test_String_TwoGroups)
		{
			size_t res = MaxLengthInString("ab12cd1234ef");
			Assert::AreEqual((size_t)4, res);
		}


		void CreateFile(const string& name, const string& content)
		{
			ofstream f(name);
			f << content;
			f.close();
		}

		TEST_METHOD(Test_File_FindMaxInLines)
		{
			string fname = "test_multiline.txt";

			CreateFile(fname, "a11b\nc11111d\ne111f");

			size_t result = FindMaxDigitSequenceInFile(fname);

			Assert::AreEqual((size_t)5, result);

			remove(fname.c_str());
		}

		TEST_METHOD(Test_File_Empty)
		{
			string fname = "test_empty.txt";
			CreateFile(fname, ""); 

			size_t result = FindMaxDigitSequenceInFile(fname);

			Assert::AreEqual((size_t)0, result);
			remove(fname.c_str());
		}

		TEST_METHOD(Test_File_NotExists)
		{
			size_t result = FindMaxDigitSequenceInFile("ghost_file.txt");

			Assert::AreEqual((size_t)0, result);
		}
	};
}

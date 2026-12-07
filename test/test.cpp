#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>

extern "C"
{
#include "../ЛР 12.1 C/BinFile.h"
#include "../ЛР 12.1 C/BinFile.c"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestProcessBIN1)
		{
			char fname[] = "f.bin";
			char gname[] = "g.bin";
			FILE* f;

			// 1. створюємо вхідний файл
			fopen_s(&f, fname, "wb");
			fwrite("abc1d23", sizeof(char), 7, f);
			fclose(f);

			// 2. викликаємо функцію
			ProcessBIN1(fname, gname);

			// 3. читаємо результат
			char s[10] = "";
			fopen_s(&f, gname, "rb");
			size_t n = fread(s, sizeof(char), 9, f);
			fclose(f);

			// 4. перевіряємо
			Assert::AreEqual((size_t)3, n);
			Assert::AreEqual("cd2", s);
		}
	};
}
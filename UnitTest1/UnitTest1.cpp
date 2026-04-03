#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>
#include "../LAB_11.4/lab.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest11_4
{
    TEST_CLASS(UnitTest11_4)
    {
    public:
        TEST_METHOD(TestFileReadWrite)
        {
            const char* testFile = "test_rw.dat";
            fstream f(testFile, ios::binary | ios::out | ios::in | ios::trunc);

            Zodiac z1;
            strcpy_s(z1.name, "Petrov");
            z1.sign = Leo;
            z1.birth[0] = 15;
            z1.birth[1] = 8;
            z1.birth[2] = 2005;

            fWrite(f, 0, z1);

            Zodiac z2 = fRead(f, 0);

            Assert::AreEqual(0, strcmp(z1.name, z2.name));
            Assert::AreEqual((int)Leo, (int)z2.sign);
            Assert::AreEqual(15, z2.birth[0]);
            Assert::AreEqual(8, z2.birth[1]);
            Assert::AreEqual(2005, z2.birth[2]);

            f.close();
        }

        TEST_METHOD(TestFileChange)
        {
            const char* testFile = "test_change.dat";
            fstream f(testFile, ios::binary | ios::out | ios::in | ios::trunc);

            Zodiac z1;
            strcpy_s(z1.name, "AriesMan");
            z1.sign = Aries;

            Zodiac z2;
            strcpy_s(z2.name, "TaurusMan");
            z2.sign = Taurus;

            fWrite(f, 0, z1);
            fWrite(f, 1, z2);

            fChange(f, 0, 1);

            Zodiac z_read0 = fRead(f, 0);
            Zodiac z_read1 = fRead(f, 1);

            Assert::AreEqual(0, strcmp("TaurusMan", z_read0.name));
            Assert::AreEqual((int)Taurus, (int)z_read0.sign);

            Assert::AreEqual(0, strcmp("AriesMan", z_read1.name));
            Assert::AreEqual((int)Aries, (int)z_read1.sign);

            f.close();
        }
    };
}
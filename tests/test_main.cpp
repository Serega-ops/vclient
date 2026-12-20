#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include "../include/interface.h"
#include "../include/data_reader.h"
#include "../include/data_writer.h"
#include "../include/authenticator.h"
#include "../include/errors.h"

SUITE(InterfaceTests) {
    TEST(Help) {
        Interface iface;
        const char* argv[] = {"vclient", "-h"};
        CHECK(!iface.Parser(2, argv));
        CHECK(!iface.getDescription().empty());
    }

    TEST(MissingRequiredParams) {
        Interface iface;
        const char* argv[] = {"vclient", "-a", "127.0.0.1"};
        CHECK_THROW(iface.Parser(3, argv), InterfaceError);
    }

    TEST(ValidParams) {
        Interface iface;
        const char* argv[] = {"vclient", "-a", "127.0.0.1", "-i", "in.txt", "-o", "out.bin"};
        CHECK(iface.Parser(7, argv));
        Params p = iface.getParams();
        CHECK_EQUAL("127.0.0.1", p.address);
        CHECK_EQUAL(33333, p.port);
        CHECK_EQUAL("in.txt", p.inputFile);
        CHECK_EQUAL("out.bin", p.outputFile);
    }
}

SUITE(FileIOTests) {
    TEST(ReadWriteSuccess) {
        std::ofstream("test_in.txt") << "2\n3 1.5 2.5 3.5\n2 -10.0 10.0\n";
        DataReader r("test_in.txt");
        DataVectors v = r.read();
        CHECK_EQUAL(2u, v.size());
        CHECK_EQUAL(3u, v[0].size());
        CHECK_EQUAL(2u, v[1].size());

        DataWriter w("test_out.bin");
        w.write({13.125, -100.0});
        w.close();

        std::ifstream b("test_out.bin", std::ios::binary | std::ios::ate);
        CHECK_EQUAL(20, (size_t)b.tellg());
        std::remove("test_in.txt");
        std::remove("test_out.bin");
    }

    TEST(FileNotFound) {
        DataReader r("non_existent.txt");
        CHECK_THROW(r.read(), IOError);
    }
}

SUITE(AuthTests) {
    TEST(SaltGeneration) {
        std::string s1 = Authenticator::makeSalt();
        std::string s2 = Authenticator::makeSalt();
        CHECK_EQUAL(16u, s1.length());
        CHECK(s1 != s2);
    }

    TEST(HashVerification) {
        std::string salt = "4F9C000000000000";
        std::string pass = "SupErP@$$w0rd";
        std::string h1 = Authenticator::makeHash(salt, pass);
        std::string h2 = Authenticator::makeHash(salt, pass);
        // SHA-224 = 28 байт = 56 hex-символов
        CHECK_EQUAL(56u, h1.length());
        // Стабильность: одинаковые входы → одинаковый хеш
        CHECK_EQUAL(h1, h2);
        // Только заглавные hex-символы (0-9, A-F)
        for (char c : h1) {
            CHECK((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'));
        }
    }
}

int main() {
    return UnitTest::RunAllTests();
}

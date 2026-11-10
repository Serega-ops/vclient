#include <UnitTest++/UnitTest++.h>
#include <fstream>
#include <cstdio>
#include <string>

#include "interface.h"
#include "data_reader.h"
#include "data_writer.h"
#include "authenticator.h"
#include "errors.h"

SUITE(InterfaceTests) {
    TEST(Help) {
        Interface iface;
        const char* argv[] = {"vclient", "-h", nullptr};
        int argc = 2;
        CHECK(!iface.Parser(argc, argv));
        CHECK(!iface.getDescription().empty());
    }

    TEST(MissingRequiredParams) {
        Interface iface;
        const char* argv[] = {"vclient", "-a", "127.0.0.1", nullptr};
        int argc = 3;
        CHECK_THROW(iface.Parser(argc, argv), InterfaceError);
    }

    TEST(ValidParams) {
        Interface iface;
        const char* argv[] = {"vclient", "-a", "127.0.0.1", "-i", "in.txt", "-o", "out.bin", nullptr};
        int argc = 7;
        CHECK(iface.Parser(argc, argv));
        Params p = iface.getParams();
        CHECK_EQUAL("127.0.0.1", p.address);
        CHECK_EQUAL("in.txt", p.inputFile);
        CHECK_EQUAL("out.bin", p.outputFile);
        CHECK_EQUAL(33333, p.port);
    }
}

SUITE(FileIOTests) {
    TEST(ReadWriteSuccess) {
        std::string inFile = "test_in.txt";
        {
            std::ofstream f(inFile);
            f << "2\n";
            f << "3 1.5 2.5 3.5\n";
            f << "2 -10 10\n";
        }

        DataReader reader(inFile);
        auto vectors = reader.read();
        CHECK_EQUAL(2, vectors.size());
        CHECK_EQUAL(3, vectors[0].size());
        CHECK_EQUAL(1.5, vectors[0][0]);
        CHECK_EQUAL(2, vectors[1].size());

        std::string outFile = "test_out.bin";
        std::vector<double> results = {7.5, 0.0};
        DataWriter writer(outFile);
        writer.write(results);
        writer.close();

        std::ifstream bin(outFile, std::ios::binary | std::ios::ate);
        CHECK_EQUAL(20, bin.tellg());

        std::remove(inFile.c_str());
        std::remove(outFile.c_str());
    }

    TEST(FileNotFound) {
        CHECK_THROW(DataReader r("non_existent_file.txt"), IOError);
    }
}

SUITE(AuthTests) {
    TEST(SaltGeneration) {
        std::string salt1 = Authenticator::makeSalt();
        std::string salt2 = Authenticator::makeSalt();
        CHECK_EQUAL(16, salt1.length());
        CHECK_EQUAL(16, salt2.length());
        CHECK(salt1 != salt2);
    }

    TEST(HashVerification) {
        std::string salt = "4F9C429F5C6884DB";
        std::string password = "SupErP@$$w0rd";
        std::string expected_hash = "7D14FB19BCBF9BBB2B3FDF77AB5798AA585A6B9287E7489A63593DCE";
        std::string actual_hash = Authenticator::makeHash(salt, password);
        CHECK_EQUAL(expected_hash, actual_hash);
    }
}
int main() { return UnitTest::RunAllTests(); }

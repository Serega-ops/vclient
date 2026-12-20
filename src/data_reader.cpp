#include "data_reader.h"
#include "errors.h"
#include <cstdint>

DataReader::DataReader(const std::string& fname) : filename(fname) {}

DataVectors DataReader::read() {
    try {
        f.open(filename);
        if (!f.is_open())
            throw IOError("DataReader::open(" + filename + "): basic_ios::clear: iostream error");
        f.exceptions(std::ios_base::failbit);

        uint32_t count = 0;
        f >> count;
        DataVectors vectors;
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t size = 0;
            f >> size;
            std::vector<double> vec(size);
            for (uint32_t j = 0; j < size; ++j) f >> vec[j];
            vectors.push_back(vec);
        }
        return vectors;
    } catch (const std::ios_base::failure& e) {
        throw IOError(std::string("DataReader::read: ") + e.what());
    }
}

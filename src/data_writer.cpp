#include "data_writer.h"
#include "errors.h"
#include <cstdint>

DataWriter::DataWriter(const std::string& fname) : filename(fname) {}

void DataWriter::write(const std::vector<double>& results) {
    f.open(filename, std::ios::binary);
    if (!f.is_open())
        throw IOError("DataWriter::open(" + filename + "): cannot create file");
    uint32_t n = results.size();
    f.write(reinterpret_cast<const char*>(&n), sizeof(n));
    f.write(reinterpret_cast<const char*>(results.data()), n * sizeof(double));
}

void DataWriter::close() {
    if (f.is_open()) f.close();
}

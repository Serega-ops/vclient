#include "interface.h"
#include "errors.h"
#include <string>
#include <sstream>
#include <iostream>

namespace po = boost::program_options;

Interface::Interface() : desc("Параметры:") {
    desc.add_options()
        ("help,h", "справка")
        ("address,a", po::value<std::string>(&params.address)->required(),
            "адрес сервера (обязательный)")
        ("port,p", po::value<uint16_t>(&params.port)->default_value(33333),
            "порт (по умолчанию 33333)")
        ("input,i", po::value<std::string>(&params.inputFile)->required(),
            "файл исходных данных (обязательный)")
        ("output,o", po::value<std::string>(&params.outputFile)->required(),
            "файл результатов (обязательный)")
        ("config,c", po::value<std::string>(&params.configFile)
            ->default_value("~/.config/vclient.conf"),
            "файл LOGIN:PASSWORD (по умолчанию ~/.config/vclient.conf)");
}

bool Interface::Parser(int argc, const char** argv) {
    if (argc <= 1) return false;
    try {
        po::store(po::parse_command_line(argc, argv, desc), vm);
        if (vm.count("help")) return false;
        po::notify(vm);
        return true;
    } catch (const po::required_option& e) {
        throw InterfaceError(std::string("Interface::Parser: missing option: ") + e.what());
    } catch (const po::error& e) {
        throw InterfaceError(std::string("Interface::Parser: ") + e.what());
    }
}

std::string Interface::getDescription() {
    std::ostringstream oss;
    oss << desc;
    return oss.str();
}

Params Interface::getParams() {
    return params;
}

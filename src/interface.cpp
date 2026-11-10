#include "interface.h"
#include "errors.h"
#include <sstream>

Interface::Interface() : desc("Параметры:") {
    desc.add_options()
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
            "файл LOGIN:PASSWORD (по умолчанию ~/.config/vclient.conf)")
        ("help,h", "справка");
}

bool Interface::Parser(int argc, const char** argv) {
    if (argc <= 1) return false;
    
    try {
        po::store(po::parse_command_line(argc, argv, desc), vm);
    } catch (const po::error& e) {
        throw InterfaceError(e.what());
    }

    if (vm.count("help")) return false;
    
    try {
        po::notify(vm);
    } catch (const po::error& e) {
        throw InterfaceError(e.what());
    }
    
    return true;
}

std::string Interface::getDescription() {
    std::ostringstream ss;
    ss << desc;
    return ss.str();
}

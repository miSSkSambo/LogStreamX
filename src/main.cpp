#include "../include/LogStreamX.h"
#include <iostream>

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout << "Usage: ./logstreamx <logfile> [threads] [topN] [--benchmark] [--export file]\n";
        return 1;
    }

    std::string logfile = argv[1];
    LogStreamX engine(logfile);

    if (argc >= 3 && std::string(argv[2]) == "--benchmark") {
        engine.benchmark();
        return 0;
    }

    size_t threads = (argc >= 3) ? std::stoul(argv[2]) : 4;
    size_t topN = (argc >= 4) ? std::stoul(argv[3]) : 5;

    engine.process(threads, topN);

    if (argc >= 6 && std::string(argv[4]) == "--export") {
        engine.exportToJson(argv[5]);
        std::cout << "Exported results to " << argv[5] << "\n";
    }

    return 0;
}

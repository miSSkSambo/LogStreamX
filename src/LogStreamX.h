#ifndef LOGSTREAMX_H
#define LOGSTREAMX_H

#include <string>
#include <vector>
#include <unordered_map>

class LogStreamX {
public:
    LogStreamX(const std::string& filename);

    void process(size_t threadCount, size_t topN);
    void benchmark();
    void exportToJson(const std::string& filename);

private:
    std::string filename;
    std::vector<std::string> lines;
    std::unordered_map<std::string, size_t> globalResults;

    void loadFile();
    void worker(size_t start, size_t end,
                std::unordered_map<std::string, size_t>& localMap);

    void mergeResults(
        const std::vector<std::unordered_map<std::string, size_t>>& localMaps);

    void displayTopN(size_t topN);
};

#endif

#include "../include/LogStreamX.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <algorithm>
#include <chrono>
#include <sstream>

LogStreamX::LogStreamX(const std::string& file)
    : filename(file) {}

void LogStreamX::loadFile() {
    std::ifstream infile(filename);
    if (!infile) {
        throw std::runtime_error("Failed to open file.");
    }

    std::string line;
    while (std::getline(infile, line)) {
        lines.push_back(line);
    }
}

void LogStreamX::worker(size_t start, size_t end,
                        std::unordered_map<std::string, size_t>& localMap) {
    for (size_t i = start; i < end; ++i) {
        std::istringstream iss(lines[i]);
        std::string ip;
        iss >> ip;  // Assume IP is first token
        localMap[ip]++;
    }
}

void LogStreamX::mergeResults(
    const std::vector<std::unordered_map<std::string, size_t>>& localMaps) {

    for (const auto& localMap : localMaps) {
        for (const auto& pair : localMap) {
            globalResults[pair.first] += pair.second;
        }
    }
}

void LogStreamX::displayTopN(size_t topN) {
    std::vector<std::pair<std::string, size_t>> vec(globalResults.begin(), globalResults.end());

    std::sort(vec.begin(), vec.end(),
              [](auto& a, auto& b) { return a.second > b.second; });

    std::cout << "\nTop " << topN << " IP Addresses:\n";
    for (size_t i = 0; i < std::min(topN, vec.size()); ++i) {
        std::cout << vec[i].first << " -> " << vec[i].second << "\n";
    }
}

void LogStreamX::process(size_t threadCount, size_t topN) {

    loadFile();
    globalResults.clear();

    size_t totalLines = lines.size();
    size_t chunkSize = totalLines / threadCount;

    std::vector<std::thread> threads;
    std::vector<std::unordered_map<std::string, size_t>> localMaps(threadCount);

    auto startTime = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < threadCount; ++i) {
        size_t start = i * chunkSize;
        size_t end = (i == threadCount - 1) ? totalLines : start + chunkSize;

        threads.emplace_back(&LogStreamX::worker, this,
                             start, end, std::ref(localMaps[i]));
    }

    for (auto& t : threads) {
        t.join();
    }

    mergeResults(localMaps);

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;

    displayTopN(topN);

    std::cout << "\nExecution Time: " << elapsed.count() << " seconds\n";
}

void LogStreamX::benchmark() {

    loadFile();

    unsigned int maxThreads = std::thread::hardware_concurrency();
    if (maxThreads == 0) maxThreads = 4;

    std::cout << "\nBenchmark Mode\n";
    std::cout << "Detected Cores: " << maxThreads << "\n";

    for (unsigned int t = 1; t <= maxThreads; ++t) {

        globalResults.clear();

        size_t totalLines = lines.size();
        size_t chunkSize = totalLines / t;

        std::vector<std::thread> threads;
        std::vector<std::unordered_map<std::string, size_t>> localMaps(t);

        auto startTime = std::chrono::high_resolution_clock::now();

        for (unsigned int i = 0; i < t; ++i) {
            size_t start = i * chunkSize;
            size_t end = (i == t - 1) ? totalLines : start + chunkSize;

            threads.emplace_back(&LogStreamX::worker, this,
                                 start, end, std::ref(localMaps[i]));
        }

        for (auto& th : threads) th.join();

        mergeResults(localMaps);

        auto endTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = endTime - startTime;

        std::cout << "Threads: " << t
                  << " | Time: " << elapsed.count() << " sec\n";
    }
}

void LogStreamX::exportToJson(const std::string& outputFile) {
    std::ofstream out(outputFile);

    out << "{\n";
    size_t count = 0;

    for (const auto& pair : globalResults) {
        out << "  \"" << pair.first << "\": " << pair.second;
        if (++count < globalResults.size())
            out << ",";
        out << "\n";
    }

    out << "}\n";
}

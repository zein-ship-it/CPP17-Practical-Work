
#pragma once

#include "search.hpp"

#include <filesystem>
#include <string>
#include <vector>
#include <cstdint>

struct ScanResult {
    std::string path;
    std::vector<std::uint64_t> offsets;
};

// Статистика сканирования
struct ScanStats {
    std::size_t checkedFiles = 0;
    std::size_t infectedFiles = 0;
    std::size_t totalOccurrences = 0;
    std::size_t errors = 0;
};

class Scanner {
public:
    Scanner(
        const std::string& signature = "TMP{VIRUS}",
        std::size_t maxDepth = 3,
        std::uint64_t maxEntrySize = 256ULL * 1024 * 1024
    );

    std::vector<ScanResult> scanPath(
        const std::filesystem::path& path
    );

    const ScanStats& getStats() const;

private:
    std::string signature;
    std::size_t maxDepth;
    std::uint64_t maxEntrySize;

    ScanStats stats;

    void scanDirectory(
        const std::filesystem::path& directory,
        std::vector<ScanResult>& results
    );

    void scanRegularFile(
        const std::filesystem::path& file,
        std::vector<ScanResult>& results
    );

    void scanZipFile(
        const std::filesystem::path& file,
        std::size_t depth,
        std::vector<ScanResult>& results
    );

    void scanZipMemory(
        const void* data,
        std::size_t size,
        const std::string& archivePath,
        std::size_t depth,
        std::vector<ScanResult>& results
    );

    void scanEntry(
        const Bytes& data,
        const std::string& entryPath,
        std::size_t depth,
        std::vector<ScanResult>& results
    );
};

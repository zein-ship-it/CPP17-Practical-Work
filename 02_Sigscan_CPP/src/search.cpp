#include "search.hpp"

#include <algorithm>
#include <functional>
#include <fstream>
#include <stdexcept>

std::vector<std::uint64_t> findAll(
    const Bytes& data,
    const std::string& sig
) {
    std::vector<std::uint64_t> result;

    if (sig.empty() || data.size() < sig.size()) {
        return result;
    }

    std::boyer_moore_horspool_searcher searcher(
        sig.begin(), sig.end()
    );

    auto it = data.begin();

    while (it != data.end()) {
        auto found = std::search(it, data.end(), searcher);

        if (found == data.end()) {
            break;
        }

        result.push_back(
            static_cast<std::uint64_t>(found - data.begin())
        );

        it = found + 1;
    }

    return result;
}

std::vector<std::uint64_t> findInFile(
    const std::filesystem::path& file,
    const std::string& sig,
    std::size_t blockSize
) {
    std::vector<std::uint64_t> result;

    if (sig.empty() || blockSize == 0) {
        return result;
    }

    std::ifstream input(file, std::ios::binary);

    if (!input) {
        throw std::runtime_error("Не удалось открыть файл");
    }

    Bytes buffer;
    std::uint64_t bufferStart = 0;

    while (true) {
        Bytes block(blockSize);

        input.read(
            reinterpret_cast<char*>(block.data()),
            static_cast<std::streamsize>(block.size())
        );

        std::size_t bytesRead =
            static_cast<std::size_t>(input.gcount());

        if (bytesRead == 0) {
            break;
        }

        buffer.insert(
            buffer.end(),
            block.begin(),
            block.begin() + bytesRead
        );

        auto positions = findAll(buffer, sig);

        for (auto position : positions) {
            std::uint64_t absolutePosition =
                bufferStart + position;

            if (result.empty() || absolutePosition > result.back()) {
                result.push_back(absolutePosition);
            }
        }

        std::size_t overlap = sig.size() - 1;

        if (buffer.size() > overlap) {
            std::size_t removeCount = buffer.size() - overlap;

            buffer.erase(
                buffer.begin(),
                buffer.begin() + removeCount
            );

            bufferStart += removeCount;
        }
    }

    return result;
}
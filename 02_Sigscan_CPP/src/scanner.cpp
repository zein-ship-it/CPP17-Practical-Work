
#include "scanner.hpp"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>

#include "miniz.h"


// Конструктор класса Scanner
Scanner::Scanner(
    const std::string& signature,
    std::size_t maxDepth,
    std::uint64_t maxEntrySize
)
    : signature(signature),
      maxDepth(maxDepth),
      maxEntrySize(maxEntrySize)
{
}


// Получение статистики сканирования
const ScanStats& Scanner::getStats() const {
    return stats;
}


// Начало сканирования указанного пути
std::vector<ScanResult> Scanner::scanPath(
    const std::filesystem::path& path
) {
    std::vector<ScanResult> results;

    stats = ScanStats{};

    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("Путь не существует");
    }

    if (std::filesystem::is_directory(path)) {
        scanDirectory(path, results);
    }
    else if (std::filesystem::is_regular_file(path)) {
        scanRegularFile(path, results);
    }
    else {
        throw std::runtime_error(
            "Неподдерживаемый тип пути"
        );
    }

    return results;
}


// Сканирование каталога
void Scanner::scanDirectory(
    const std::filesystem::path& directory,
    std::vector<ScanResult>& results
) {
    std::error_code ec;

    std::filesystem::recursive_directory_iterator it(
        directory,
        std::filesystem::directory_options::skip_permission_denied,
        ec
    );

    std::filesystem::recursive_directory_iterator end;

    while (it != end) {

        if (ec) {
            ++stats.errors;
            ec.clear();
        }

        std::error_code fileEc;

        if (it->is_regular_file(fileEc) && !fileEc) {
            try {
                scanRegularFile(it->path(), results);
            }
            catch (const std::exception& e) {
                ++stats.errors;

                std::cerr << "Ошибка: "
                          << it->path().string()
                          << " — " << e.what() << "\n";
            }
        }
        else if (fileEc) {
            ++stats.errors;
        }

        it.increment(ec);

        if (ec) {
            ++stats.errors;
            ec.clear();
        }
    }
}


// Сканирование обычного файла
void Scanner::scanRegularFile(
    const std::filesystem::path& file,
    std::vector<ScanResult>& results
) {
    // Проверяем сигнатуру ZIP в начале файла
    std::ifstream input(file, std::ios::binary);

    if (!input) {
        throw std::runtime_error(
            "Не удалось открыть файл"
        );
    }

    unsigned char header[4]{};

    input.read(
        reinterpret_cast<char*>(header),
        sizeof(header)
    );

    bool isZip =
        input.gcount() == 4 &&
        header[0] == 'P' &&
        header[1] == 'K' &&
        header[2] == 0x03 &&
        header[3] == 0x04;

    input.close();

    // Если файл является ZIP-архивом
    if (isZip) {
        scanZipFile(file, 0, results);
        return;
    }

    // Ищем сигнатуру в обычном файле
    ++stats.checkedFiles;

    auto positions = findInFile(file, signature);

    if (!positions.empty()) {

        ScanResult result;

        result.path = file.string();
        result.offsets = positions;

        results.push_back(result);

        ++stats.infectedFiles;
        stats.totalOccurrences += positions.size();

        std::cout << "\nНАЙДЕНА СИГНАТУРА!\n";
        std::cout << "Путь: " << file.string() << "\n";

        for (auto position : positions) {
            std::cout << "  Offset: "
                      << position << "\n";
        }
    }
}


// Открытие ZIP-архива с диска
void Scanner::scanZipFile(
    const std::filesystem::path& file,
    std::size_t depth,
    std::vector<ScanResult>& results
) {
    mz_zip_archive zip{};

    if (!mz_zip_reader_init_file(
            &zip, file.string().c_str(), 0
        )) {
        throw std::runtime_error(
            "Не удалось открыть ZIP-архив"
        );
    }

    std::size_t fileCount =
        mz_zip_reader_get_num_files(&zip);

    std::cout << "\nАрхив: " << file.string() << "\n";
    std::cout << "Количество записей: "
              << fileCount << "\n";

    for (std::size_t i = 0; i < fileCount; ++i) {

        mz_zip_archive_file_stat stat{};

        if (!mz_zip_reader_file_stat(&zip, i, &stat)) {
            ++stats.errors;
            continue;
        }

        if (stat.m_is_directory) {
            continue;
        }

        if (stat.m_uncomp_size > maxEntrySize) {
            ++stats.errors;
            std::cerr
                << "Пропуск: превышен допустимый размер\n";
            continue;
        }

        std::size_t extractedSize = 0;

        void* extracted =
            mz_zip_reader_extract_to_heap(
                &zip, i, &extractedSize, 0
            );

        if (!extracted) {
            ++stats.errors;
            std::cerr << "Ошибка извлечения: "
                      << stat.m_filename << "\n";
            continue;
        }

        Bytes data(
            static_cast<unsigned char*>(extracted),
            static_cast<unsigned char*>(extracted)
                + extractedSize
        );

        mz_free(extracted);

        std::string entryPath =
            file.string() + "!" + stat.m_filename;

        scanEntry(data, entryPath, depth, results);
    }

    mz_zip_reader_end(&zip);
}


// Открытие ZIP-архива из памяти
void Scanner::scanZipMemory(
    const void* data,
    std::size_t size,
    const std::string& archivePath,
    std::size_t depth,
    std::vector<ScanResult>& results
) {
    mz_zip_archive zip{};

    if (!mz_zip_reader_init_mem(
            &zip, data, size, 0
        )) {
        ++stats.errors;

        std::cerr << "Не удалось открыть вложенный ZIP: "
                  << archivePath << "\n";
        return;
    }

    std::size_t fileCount =
        mz_zip_reader_get_num_files(&zip);

    std::cout << "\nВложенный архив: "
              << archivePath << "\n";

    std::cout << "Количество записей: "
              << fileCount << "\n";

    for (std::size_t i = 0; i < fileCount; ++i) {

        mz_zip_archive_file_stat stat{};

        if (!mz_zip_reader_file_stat(&zip, i, &stat)) {
            ++stats.errors;
            continue;
        }

        if (stat.m_is_directory) {
            continue;
        }

        if (stat.m_uncomp_size > maxEntrySize) {
            ++stats.errors;
            std::cerr
                << "Пропуск: превышен допустимый размер\n";
            continue;
        }

        std::size_t extractedSize = 0;

        void* extracted =
            mz_zip_reader_extract_to_heap(
                &zip, i, &extractedSize, 0
            );

        if (!extracted) {
            ++stats.errors;
            std::cerr << "Ошибка извлечения: "
                      << stat.m_filename << "\n";
            continue;
        }

        Bytes entryData(
            static_cast<unsigned char*>(extracted),
            static_cast<unsigned char*>(extracted)
                + extractedSize
        );

        mz_free(extracted);

        std::string entryPath =
            archivePath + "!" + stat.m_filename;

        scanEntry(entryData, entryPath, depth, results);
    }

    mz_zip_reader_end(&zip);
}


// Проверка содержимого файла архива
void Scanner::scanEntry(
    const Bytes& data,
    const std::string& entryPath,
    std::size_t depth,
    std::vector<ScanResult>& results
) {
    ++stats.checkedFiles;

    bool isZip =
        data.size() >= 4 &&
        data[0] == 'P' &&
        data[1] == 'K' &&
        data[2] == 0x03 &&
        data[3] == 0x04;

    // Обработка вложенного ZIP
    if (isZip) {

        if (depth >= maxDepth) {
            ++stats.errors;

            std::cerr
                << "Превышена максимальная глубина: "
                << entryPath << "\n";

            return;
        }

        scanZipMemory(
            data.data(),
            data.size(),
            entryPath,
            depth + 1,
            results
        );

        return;
    }

    // Поиск сигнатуры в обычном файле архива
    auto positions = findAll(data, signature);

    if (!positions.empty()) {

        ScanResult result;

        result.path = entryPath;
        result.offsets = positions;

        results.push_back(result);

        ++stats.infectedFiles;
        stats.totalOccurrences += positions.size();

        std::cout << "\nНАЙДЕНА СИГНАТУРА!\n";
        std::cout << "Путь: " << entryPath << "\n";

        for (auto position : positions) {
            std::cout << "  Offset: "
                      << position << "\n";
        }
    }
}

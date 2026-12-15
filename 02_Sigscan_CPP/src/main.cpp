
#include <iostream>
#include <string>
#include <exception>
#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>

#include "scanner.hpp"

#ifdef _WIN32
#include <windows.h>
#endif


void printHelp() {
    std::cout
        << "Использование:\n"
        << "sigscan <путь> [--sig STRING] [--depth N] [--report file.csv]\n\n"
        << "Параметры:\n"
        << "  --sig STRING    Сигнатура для поиска\n"
        << "  --depth N       Максимальная глубина ZIP\n"
        << "  --report FILE   Сохранить результаты в CSV\n"
        << "  -h, --help      Показать справку\n";
}


int main(int argc, char* argv[]) {

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc < 2) {
        printHelp();
        return 2;
    }

    std::string path;
    std::string signature = "TMP{VIRUS}";
    std::string reportFile;

    std::size_t maxDepth = 3;

    try {

        for (int i = 1; i < argc; ++i) {

            std::string arg = argv[i];

            if (arg == "-h" || arg == "--help") {
                printHelp();
                return 0;
            }

            else if (arg == "--sig") {

                if (i + 1 >= argc) {
                    throw std::runtime_error(
                        "Не указана сигнатура"
                    );
                }

                signature = argv[++i];
            }

            else if (arg == "--depth") {

                if (i + 1 >= argc) {
                    throw std::runtime_error(
                        "Не указана глубина"
                    );
                }

                std::size_t position = 0;
                std::string value = argv[++i];

                unsigned long parsed = std::stoul(value, &position);

                if (position != value.size() ||
                    parsed > 100) {
                    throw std::runtime_error(
                        "Некорректная глубина"
                    );
                }

                maxDepth = parsed;
            }

            else if (arg == "--report") {

                if (i + 1 >= argc) {
                    throw std::runtime_error(
                        "Не указан файл отчёта"
                    );
                }

                reportFile = argv[++i];
            }

            else if (!arg.empty() && arg[0] == '-') {
                throw std::runtime_error(
                    "Неизвестный параметр: " + arg
                );
            }

            else if (path.empty()) {
                path = arg;
            }

            else {
                throw std::runtime_error(
                    "Указано несколько путей"
                );
            }
        }

        if (path.empty()) {
            throw std::runtime_error(
                "Не указан путь для сканирования"
            );
        }

        Scanner scanner(signature, maxDepth);

        auto start = std::chrono::steady_clock::now();

        auto results = scanner.scanPath(path);

        auto finish = std::chrono::steady_clock::now();

        auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                finish - start
            ).count();

        const ScanStats& stats = scanner.getStats();

        std::cout
            << "\n========== Результаты сканирования ==========\n";

        std::cout << "Проверено файлов: "
                  << stats.checkedFiles << "\n";

        std::cout << "Файлов с сигнатурой: "
                  << stats.infectedFiles << "\n";

        std::cout << "Всего вхождений: "
                  << stats.totalOccurrences << "\n";

        std::cout << "Ошибок: "
                  << stats.errors << "\n";

        std::cout << "Время выполнения: "
                  << elapsed << " мс\n";


        if (!reportFile.empty()) {

            std::ofstream report(
                reportFile,
                std::ios::out | std::ios::trunc
            );

            if (!report) {
                throw std::runtime_error(
                    "Не удалось создать CSV-отчёт"
                );
            }

            report << "path;offsets\n";

            for (const auto& result : results) {

                report << '"'
                       << result.path
                       << "\";\"";

                for (std::size_t i = 0;
                     i < result.offsets.size(); ++i) {

                    if (i > 0) {
                        report << " ";
                    }

                    report << result.offsets[i];
                }

                report << "\"\n";
            }

            report.close();

            std::cout << "CSV-отчёт сохранён: "
                      << reportFile << "\n";
        }

        if (stats.errors > 0) {
            return 2;
        }

        return stats.totalOccurrences > 0 ? 1 : 0;

    }
    catch (const std::exception& e) {

        std::cerr << "\nОшибка: "
                  << e.what() << "\n";

        return 2;
    }
}

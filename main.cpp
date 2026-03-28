#include "experiments.hpp"

#include <cstring>
#include <iostream>

namespace {

void printUsage(const char* program_name) {
    std::cout << "Usage:\n";
    std::cout << "  " << program_name << " single\n";
    std::cout << "  " << program_name << " multi\n";
    std::cout << "  " << program_name << " hilbert\n";
    std::cout << "  " << program_name << " all\n";
    std::cout << "  " << program_name << " selfcheck\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc != 2) {
            printUsage(argv[0]);
            return 1;
        }

        const char* command = argv[1];

        switch (command[0]) {
            case 's':
                if (std::strcmp(command, "selfcheck") == 0) {
                    runSelfChecks();
                    return 0;
                }
                if (std::strcmp(command, "single") == 0) {
                    runSelfChecks();
                    runSingleSystemExperiment();
                    return 0;
                }
                break;

            case 'm':
                if (std::strcmp(command, "multi") == 0) {
                    runSelfChecks();
                    runMultipleBExperiment();
                    return 0;
                }
                break;

            case 'h':
                if (std::strcmp(command, "hilbert") == 0) {
                    runSelfChecks();
                    runHilbertExperiment();
                    return 0;
                }
                break;

            case 'a':
                if (std::strcmp(command, "all") == 0) {
                    runSelfChecks();
                    runAllExperiments();
                    return 0;
                }
                break;

            default:
                break;
        }

        printUsage(argv[0]);
        return 1;
    } catch (const char* error) {
        std::cerr << "Ошибка: " << error << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Ошибка: неизвестное исключение\n";
        return 1;
    }

    return 0;
}

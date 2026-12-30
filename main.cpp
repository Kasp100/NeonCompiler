#include <memory>
#include <string_view>
#include <functional>
#include <sysexits.h>
#include "logging/logger.hpp"
#include "file_reading/file_reader.hpp"
#include "neon_compiler/compiler.hpp"

constexpr const char* TASK_BUILD = "build";
constexpr const char* TASK_ANALYSE = "analyse";

int main(int argc, char** argv)
{
    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();

    if (argc < 3)
    {
        logger->error("Usage: " + std::string(argv[0]) + " <build|analyse> <source file(s)>\n");
        return EX_USAGE;
    }

    neon_compiler::Compiler compiler{logger};

    const std::string_view task{argv[1]};

    std::function<int(void)> task_runnable;
    if(task == TASK_BUILD)
    {
        task_runnable = [&compiler]()
        {
            return compiler.generate_analysis().has_errors() ? EX_DATAERR : EX_OK;
        };
        logger->info("Building...");
    }
    else if(task == TASK_ANALYSE)
    {
        // Analysis reports source diagnostics; they do not make this task fail.
        task_runnable = [&compiler]()
        {
            compiler.generate_analysis();
            return EX_OK;
        };
        logger->info("Analysing...");
    }
    else
    {
        logger->error("No such task: " + std::string(task));
        return EX_USAGE;
    }

    bool file_open_failed = false;
    for (int i = 2; i < argc; ++i)
    {
        const char* file_name = argv[i];

        std::unique_ptr<file_reading::FileReader> file_reader = std::make_unique<file_reading::FileReader>(logger);

        if (!file_reader->open_file(file_name))
        {
            file_open_failed = true;
            continue;
        }

        compiler.read_file(file_reader->move_stream(), std::string_view{file_name});
    }

    const int task_status = task_runnable();
    if(file_open_failed)
    {
        return EX_NOINPUT;
    }
    if(compiler.has_read_errors())
    {
        return EX_IOERR;
    }
    return task_status;
}

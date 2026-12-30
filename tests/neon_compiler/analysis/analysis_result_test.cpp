#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../../../libs/doctest/doctest.hpp"

#include <memory>
#include <sstream>
#include <algorithm>
#include <streambuf>
#include "../../../neon_compiler/analysis/analysis_result.hpp"
#include "../../../neon_compiler/compiler.hpp"
#include "../../../neon_compiler/lexer/lexer.hpp"

using namespace neon_compiler::analysis;

TEST_CASE("Analysis results retain lexical diagnostics and report errors")
{
    AnalysisResult result;
    const neon_compiler::lexer::TokenisationError error{
        reading::SourcePosition{4, 1, 2}, "Invalid character."};
    result.report_lexer_error("example.neon", error);

    REQUIRE(result.entries().size() == 1);
    CHECK(result.entries()[0].file == "example.neon");
    CHECK(result.entries()[0].source_position.offset_in_file == 4);
    CHECK(result.entries()[0].severity == AnalysisSeverity::ERROR);
    CHECK(result.entries()[0].info.value() == "Invalid character.");
    CHECK(result.has_errors());
}

TEST_CASE("Analysis results recognise parser diagnostics")
{
    AnalysisResult result;
    result.report(AnalysisEntry{"example.neon", AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR,
        reading::SourcePosition{7, 0, 7}, 1, std::string{"Expected `;`."}});

    CHECK(result.has_errors());
    CHECK(result.entries()[0].info.value() == "Expected `;`.");
}

TEST_CASE("Compiler returns lexical diagnostics in its analysis result")
{
    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    neon_compiler::Compiler compiler{logger};
    compiler.read_file(std::make_unique<std::istringstream>("'ab'"), "lexical.neon");

    const AnalysisResult result = compiler.generate_analysis();

    REQUIRE(result.has_errors());
    CHECK(result.entries()[0].file == "lexical.neon");
    CHECK(result.entries()[0].severity == AnalysisSeverity::ERROR);
    CHECK(result.entries()[0].source_position.offset_in_file == 0);
    CHECK(result.entries()[0].info.value() == neon_compiler::lexer::error_messages::CHARACTER_LITERAL_TOO_LONG);
}

TEST_CASE("Compiler retains lexical diagnostics without treating analysis as a read failure")
{
    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    neon_compiler::Compiler compiler{logger};

    CHECK(compiler.read_file(std::make_unique<std::istringstream>("'ab'"), "lexical.neon"));
    CHECK_FALSE(compiler.has_read_errors());
}

TEST_CASE("Compiler reports stream read failures through its input status")
{
    class FailingStreamBuffer : public std::streambuf
    {
    protected:
        int_type underflow() override
        {
            throw std::runtime_error("read failed");
        }
    };

    auto stream = std::make_unique<std::istream>(new FailingStreamBuffer{});
    stream->exceptions(std::ios::badbit);

    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    neon_compiler::Compiler compiler{logger};

    CHECK_FALSE(compiler.read_file(std::move(stream), "unreadable.neon"));
    CHECK(compiler.has_read_errors());
}

TEST_CASE("Compiler returns parser diagnostics in its analysis result")
{
    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    neon_compiler::Compiler compiler{logger};
    compiler.read_file(std::make_unique<std::istringstream>("module ;"), "parser.neon");

    const AnalysisResult result = compiler.generate_analysis();

    REQUIRE(result.has_errors());
    const std::vector<AnalysisEntry>::const_iterator error = std::find_if(result.entries().begin(), result.entries().end(), [](const AnalysisEntry& entry)
    {
        return entry.severity == AnalysisSeverity::ERROR;
    });
    REQUIRE(error != result.entries().end());
    CHECK(error->file == "parser.neon");
    CHECK(error->info.value() == neon_compiler::parser::error_messages::INVALID_MODULE_DECLARATION);
}

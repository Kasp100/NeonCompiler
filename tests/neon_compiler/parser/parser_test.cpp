#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../../../libs/doctest/doctest.hpp"

#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "../../../logging/logger.hpp"
#include "../../../neon_compiler/analysis/analysis_result.hpp"
#include "../../../neon_compiler/ast/nodes/nodes.hpp"
#include "../../../neon_compiler/lexer/lexer.hpp"
#include "../../../neon_compiler/parser/parser.hpp"
#include "../../../reading/char_reader.hpp"

using namespace neon_compiler;
using namespace neon_compiler::analysis;
using namespace neon_compiler::ast::nodes;
using namespace neon_compiler::parser;

namespace
{

struct ParsedFile
{
    FileNode file{"test.neon"};
    AnalysisResult analysis;
};

void parse_source(const std::string& source, ParsedFile& parsed_file)
{
    std::unique_ptr<reading::CharReader> character_reader =
        std::make_unique<reading::CharReader>(std::make_unique<std::istringstream>(source));
    lexer::Lexer lexer{std::move(character_reader)};
    lexer.run();
    std::vector<Token> tokens = lexer.take_tokens();

    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    std::shared_ptr<OperatorMap> operator_map = std::make_shared<OperatorMap>();
    std::shared_ptr<AnalysisResult> analysis_reporter{&parsed_file.analysis, [](AnalysisResult*) {}};
    Parser parser{logger, tokens, lexer.get_end_position(), analysis_reporter,
        &parsed_file.file, operator_map};
    parser.parse_operators_and_register_module_declaration();
    parser.parse_and_build_ast(std::make_shared<OperatorTable>());
}

}

TEST_CASE("Valid function and constant declarations are parsed into the AST")
{
    // Arrange
    ParsedFile parsed_file;

    // Act
    parse_source("module example; void main() {} var int count;", parsed_file);

    // Assert
    REQUIRE(parsed_file.file.module_members.size() == 2);
    const ModuleFunctionDeclaration* function =
        dynamic_cast<const ModuleFunctionDeclaration*>(parsed_file.file.module_members[0].get());
    REQUIRE(function != nullptr);
    CHECK(function->id.to_string() == "example::main");
    CHECK_FALSE(function->return_type.has_value());
    CHECK(function->parameters.empty());
    CHECK(function->body.statements.empty());

    const ConstantDeclaration* constant =
        dynamic_cast<const ConstantDeclaration*>(parsed_file.file.module_members[1].get());
    REQUIRE(constant != nullptr);
    CHECK(constant->id.to_string() == "example::count");
    CHECK(constant->constant.var);
    CHECK(constant->constant.reference_type.type_id.to_string() == "int");
    CHECK_FALSE(parsed_file.analysis.has_errors());
}

TEST_CASE("Malformed function input reports an error and parsing continues")
{
    // Arrange
    ParsedFile parsed_file;

    // Act
    parse_source("module example; void broken() nonsense {} void later() {}", parsed_file);

    // Assert
    REQUIRE(parsed_file.analysis.has_errors());
    bool found_invalid_effect = false;
    for(const AnalysisEntry& entry : parsed_file.analysis.entries())
    {
        if(entry.severity == AnalysisSeverity::ERROR && entry.info == std::string{error_messages::INVALID_FUNCTION_EFFECT})
        {
            found_invalid_effect = true;
        }
    }
    CHECK(found_invalid_effect);

    REQUIRE(parsed_file.file.module_members.size() == 2);
    const ModuleFunctionDeclaration* later =
        dynamic_cast<const ModuleFunctionDeclaration*>(parsed_file.file.module_members[1].get());
    REQUIRE(later != nullptr);
    CHECK(later->id.to_string() == "example::later");
}

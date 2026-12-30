#include "../../../libs/doctest/doctest.hpp"

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include "../../../logging/logger.hpp"
#include "../../../neon_compiler/analysis/analysis_result.hpp"
#include "../../../neon_compiler/ast/nodes/nodes.hpp"
#include "../../../neon_compiler/parser/parser.hpp"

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

Token make_token(TokenType type, std::optional<std::string> lexeme = std::nullopt)
{
    return Token{type, reading::SourcePosition{0, 0, 0}, 1, std::move(lexeme)};
}

void parse_tokens
(
    const std::vector<Token>& tokens,
    reading::SourcePosition eof_position,
    ParsedFile& parsed_file
)
{
    std::shared_ptr<logging::Logger> logger = std::make_shared<logging::Logger>();
    std::shared_ptr<OperatorMap> operator_map = std::make_shared<OperatorMap>();
    std::shared_ptr<AnalysisResult> analysis_reporter{&parsed_file.analysis, [](AnalysisResult*) {}};
    Parser parser{logger, tokens, eof_position, analysis_reporter,
        &parsed_file.file, operator_map};
    parser.parse_operators_and_register_module_declaration();
    parser.parse_and_build_ast(std::make_shared<OperatorTable>());
}

TEST_CASE("Parser recovers from malformed function input using tokens directly")
{
    // Arrange
    ParsedFile parsed_file;
    const std::vector<Token> tokens
    {
        make_token(TokenType::MODULE),
        make_token(TokenType::IDENTIFIER, "example"),
        make_token(TokenType::END_STATEMENT),
        make_token(TokenType::RETURN_TYPE_VOID),
        make_token(TokenType::IDENTIFIER, "broken"),
        make_token(TokenType::BRACKET_ROUND_OPEN),
        make_token(TokenType::BRACKET_ROUND_CLOSE),
        make_token(TokenType::IDENTIFIER, "nonsense"),
        make_token(TokenType::BRACKET_CURLY_OPEN),
        make_token(TokenType::BRACKET_CURLY_CLOSE),
        make_token(TokenType::RETURN_TYPE_VOID),
        make_token(TokenType::IDENTIFIER, "later"),
        make_token(TokenType::BRACKET_ROUND_OPEN),
        make_token(TokenType::BRACKET_ROUND_CLOSE),
        make_token(TokenType::BRACKET_CURLY_OPEN),
        make_token(TokenType::BRACKET_CURLY_CLOSE)
    };

    // Act
    parse_tokens(tokens, reading::SourcePosition{0, 0, 0}, parsed_file);

    // Assert
    REQUIRE(parsed_file.analysis.has_errors());
    REQUIRE(parsed_file.file.module_members.size() == 2);
    const ModuleFunctionDeclaration* later =
        dynamic_cast<const ModuleFunctionDeclaration*>(parsed_file.file.module_members[1].get());
    REQUIRE(later != nullptr);
    CHECK(later->id.to_string() == "example::later");
}

}

TEST_CASE("Valid function and constant declarations are parsed into the AST")
{
    // Arrange
    ParsedFile parsed_file;

    // Act
    const std::vector<Token> tokens
    {
        make_token(TokenType::MODULE),
        make_token(TokenType::IDENTIFIER, "example"),
        make_token(TokenType::END_STATEMENT),
        make_token(TokenType::RETURN_TYPE_VOID),
        make_token(TokenType::IDENTIFIER, "main"),
        make_token(TokenType::BRACKET_ROUND_OPEN),
        make_token(TokenType::BRACKET_ROUND_CLOSE),
        make_token(TokenType::BRACKET_CURLY_OPEN),
        make_token(TokenType::BRACKET_CURLY_CLOSE),
        make_token(TokenType::VAR),
        make_token(TokenType::IDENTIFIER, "int"),
        make_token(TokenType::IDENTIFIER, "count"),
        make_token(TokenType::END_STATEMENT)
    };
    parse_tokens(tokens, reading::SourcePosition{0, 0, 0}, parsed_file);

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
    const std::vector<Token> tokens
    {
        make_token(TokenType::MODULE),
        make_token(TokenType::IDENTIFIER, "example"),
        make_token(TokenType::END_STATEMENT),
        make_token(TokenType::RETURN_TYPE_VOID),
        make_token(TokenType::IDENTIFIER, "broken"),
        make_token(TokenType::BRACKET_ROUND_OPEN),
        make_token(TokenType::BRACKET_ROUND_CLOSE),
        make_token(TokenType::IDENTIFIER, "nonsense"),
        make_token(TokenType::BRACKET_CURLY_OPEN),
        make_token(TokenType::BRACKET_CURLY_CLOSE),
        make_token(TokenType::RETURN_TYPE_VOID),
        make_token(TokenType::IDENTIFIER, "later"),
        make_token(TokenType::BRACKET_ROUND_OPEN),
        make_token(TokenType::BRACKET_ROUND_CLOSE),
        make_token(TokenType::BRACKET_CURLY_OPEN),
        make_token(TokenType::BRACKET_CURLY_CLOSE)
    };
    parse_tokens(tokens, reading::SourcePosition{0, 0, 0}, parsed_file);

    // Assert
    REQUIRE(parsed_file.analysis.has_errors());
    bool found_invalid_effect = false;
    for(const AnalysisEntry& entry : parsed_file.analysis.entries())
    {
        if(entry.severity == AnalysisSeverity::ERROR && entry.info == std::string{error_messages::INVALID_FUNCTION_EFFECT})
        {
            found_invalid_effect = true;
            break;
        }
    }
    CHECK(found_invalid_effect);

    REQUIRE(parsed_file.file.module_members.size() == 2);
    const ModuleFunctionDeclaration* later =
        dynamic_cast<const ModuleFunctionDeclaration*>(parsed_file.file.module_members[1].get());
    REQUIRE(later != nullptr);
    CHECK(later->id.to_string() == "example::later");
}

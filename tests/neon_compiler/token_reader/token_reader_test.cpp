#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../../../libs/doctest/doctest.hpp"

#include <vector>
#include <stdexcept>
#include "../../../neon_compiler/token_reader.hpp"

using namespace neon_compiler;

static const std::vector<Token> TEST_TOKENS
{
    Token{TokenType::MODULE, reading::SourcePosition{0, 0, 0}, 0},
    Token{TokenType::IDENTIFIER, reading::SourcePosition{0, 0, 0}, 0},
    Token{TokenType::END_STATEMENT, reading::SourcePosition{0, 0, 0}, 0},
    Token{TokenType::IDENTIFIER, reading::SourcePosition{0, 0, 0}, 0}
};

TEST_CASE("Token reader works")
{
    // Arrange
    std::span<const Token> tokens = std::span{TEST_TOKENS};
    TokenReader tr{tokens, reading::SourcePosition{12, 3, 4}};

    // Act & Assert
    CHECK(tr.peek().get_type() == TokenType::MODULE);
    CHECK(tr.peek(1).get_type() == TokenType::IDENTIFIER);
    CHECK(tr.peek(2).get_type() == TokenType::END_STATEMENT);
    CHECK(tr.peek(9).get_type() == TokenType::END_OF_FILE);
    CHECK(tr.peek(9).get_source_position().offset_in_file == 12);
    CHECK(tr.end_of_file_reached() == false);
    CHECK(tr.consume().get_type() == TokenType::MODULE);
    CHECK(tr.consume(1).get_type() == TokenType::END_STATEMENT);
    CHECK(tr.end_of_file_reached() == false);
    CHECK(tr.consume().get_type() == TokenType::IDENTIFIER);
    CHECK(tr.end_of_file_reached() == true);
    CHECK(tr.consume().get_type() == TokenType::END_OF_FILE);
    CHECK(tr.consume().get_type() == TokenType::END_OF_FILE);
    CHECK(tr.end_of_file_reached() == true);
}

TEST_CASE("Token reader treats an empty token stream as EOF")
{
    const std::vector<Token> tokens{};
    TokenReader tr{std::span<const Token>{tokens}, reading::SourcePosition{5, 1, 2}};
    CHECK(tr.end_of_file_reached());
    CHECK(tr.peek().get_source_position().offset_in_file == 5);
}

TEST_CASE("Token reader uses its own EOF after a token stream without an EOF token")
{
    // Arrange
    const std::vector<Token> tokens
    {
        Token{TokenType::IDENTIFIER, reading::SourcePosition{0, 0, 0}, 0}
    };

    TokenReader tr{std::span<const Token>{tokens}, reading::SourcePosition{8, 2, 1}};
    CHECK(tr.consume().get_type() == TokenType::IDENTIFIER);
    CHECK(tr.peek().get_type() == TokenType::END_OF_FILE);
    CHECK(tr.peek().get_source_position().offset_in_file == 8);
}

TEST_CASE("Token reader rejects EOF tokens in its input span")
{
    // Arrange
    const std::vector<Token> tokens
    {
        Token{TokenType::END_OF_FILE, reading::SourcePosition{0, 0, 0}, 0}
    };

    // Act & Assert
    CHECK_THROWS_AS
    (
        TokenReader(std::span<const Token>{tokens}, reading::SourcePosition{0, 0, 0}),
        std::invalid_argument
    );
}

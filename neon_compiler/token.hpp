#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <cstdint>
#include <optional>
#include <string>
#include "../reading/source_position.hpp"

namespace neon_compiler
{

enum class TokenType
{
    END_OF_FILE,
    IDENTIFIER,
    LITERAL_NUMBER,
    LITERAL_STRING,
    LITERAL_CHARACTER,
    CUSTOM_TOKEN,
    BRACKET_CURLY_OPEN,
    BRACKET_CURLY_CLOSE,
    BRACKET_ROUND_OPEN,
    BRACKET_ROUND_CLOSE,
    SMALLER_THAN,
    GREATER_THAN,
    END_STATEMENT,
    COMMA,
    COLON,
    MEMBER_ACCESS_DOT,
    ASSIGN,
    EQUALS,
    MODULE,
    IMPORT,
    STATIC_ACCESSOR,
    ACCESS_PUBLIC,
    ACCESS_IMPLEMENTERS,
    ACCESS_EXTENSIONS,
    ACCESS_EXCLUSIVE,
    SHALLOW,
    DEEP,
    EFFECT_MUTATING_OR_MUTABLE,
    EFFECT_SHARE_MUT,
    EFFECT_IO,
    VAR,
    OPTIONAL,
    EMPTY,
    AUTO,
    COMPILE_TIME,
    REF_TYPE_OWN,
    REF_TYPE_SHARED,
    REF_TYPE_BORROW,
    MODULE_MEMBER_OPERATOR_MODULE,
    MODULE_MEMBER_TYPE,
    ABSTRACT,
    SEMI_ABSTRACT,
    OPERATOR,
    EMPTY_PARAMETER,
    SUBORDINATION,
    ASSOCIATIVITY,
    LEFT,
    RIGHT,
    CONSTRUCTOR,
    REFERENCE_SUPER,
    REFERENCE_THIS,
    IMPL,
    BOOL_TRUE,
    BOOL_FALSE,
    RETURN_TYPE_VOID,
    STMT_USE,
    STMT_IF,
    STMT_ELSE,
    STMT_FOR,
    STMT_FOR_EACH,
    IN_CLAUSE,
    STMT_WHILE,
    STMT_DO,
    STMT_RETURN,
    GIVE,
    CHECK_PRESENCE,
    CHECK_ABSENCE,
    FALLBACK_OR
};

class Token
{
public:
    explicit Token
    (
        TokenType init_type,
        reading::SourcePosition init_source_position,
        uint init_length,
        std::optional<std::string> init_lexeme = std::nullopt
    );

    TokenType get_type() const;
    reading::SourcePosition get_source_position() const;
    uint get_length() const;
    std::optional<std::string_view> get_lexeme() const;
    std::string get_location() const;

    static std::optional<TokenType> keyword_to_token_type(std::string_view word);

private:
    TokenType type;
    reading::SourcePosition source_position;
    uint length;
    std::optional<std::string> lexeme;
};
}

#endif // TOKEN_HPP
#ifndef OPERATOR_TABLE_HPP
#define OPERATOR_TABLE_HPP

#include <memory>
#include <vector>
#include <functional>
#include "operator.hpp"
#include "../ast/nodes/nodes.hpp"
#include "../token_reader.hpp"

namespace neon_compiler::parser
{

namespace builtin_operators
{
    // `.` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> MEMBER_ACCESS_DOT_PATTERN
    {
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::MEMBER_ACCESS_DOT},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration MEMBER_ACCESS_DOT_DECLARATION
    {
        MEMBER_ACCESS_DOT_PATTERN,
        0,
        neon_compiler::ast::nodes::OperatorAssociativity::LEFT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::MEMBER_ACCESS
    };

    inline const std::shared_ptr<const parser::Operator> MEMBER_ACCESS_DOT =
        std::make_shared<const parser::Operator>(std::move(MEMBER_ACCESS_DOT_DECLARATION));

    // `=` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> ASSIGNMENT_PATTERN
    {
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::ASSIGN},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration ASSIGNMENT_DECLARATION
    {
        ASSIGNMENT_PATTERN,
        1,
        neon_compiler::ast::nodes::OperatorAssociativity::RIGHT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::ASSIGNMENT
    };

    inline const std::shared_ptr<const parser::Operator> ASSIGNMENT =
        std::make_shared<const parser::Operator>(std::move(ASSIGNMENT_DECLARATION));

    // `give` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> GIVE_PATTERN
    {
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::GIVE},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration GIVE_DECLARATION
    {
        GIVE_PATTERN,
        0,
        neon_compiler::ast::nodes::OperatorAssociativity::RIGHT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::GIVE
    };

    inline const std::shared_ptr<const parser::Operator> GIVE =
        std::make_shared<const parser::Operator>(std::move(GIVE_DECLARATION));

    // "give and assign" operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> GIVE_AND_ASSIGN_PATTERN
    {
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::GIVE},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::ASSIGN},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration GIVE_AND_ASSIGN_DECLARATION
    {
        GIVE_AND_ASSIGN_PATTERN,
        1,
        neon_compiler::ast::nodes::OperatorAssociativity::RIGHT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::GIVE_AND_ASSIGN
    };

    inline const std::shared_ptr<const parser::Operator> GIVE_AND_ASSIGN =
        std::make_shared<const parser::Operator>(std::move(GIVE_AND_ASSIGN_DECLARATION));

    // `present` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> CHECK_PRESENCE_PATTERN
    {
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::CHECK_PRESENCE}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration CHECK_PRESENCE_DECLARATION
    {
        CHECK_PRESENCE_PATTERN,
        0,
        neon_compiler::ast::nodes::OperatorAssociativity::LEFT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::CHECK_PRESENCE
    };

    inline const std::shared_ptr<const parser::Operator> CHECK_PRESENCE =
        std::make_shared<const parser::Operator>(std::move(CHECK_PRESENCE_DECLARATION));

    // `absent` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> CHECK_ABSENCE_PATTERN
    {
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::CHECK_ABSENCE}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration CHECK_ABSENCE_DECLARATION
    {
        CHECK_ABSENCE_PATTERN,
        0,
        neon_compiler::ast::nodes::OperatorAssociativity::LEFT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::CHECK_ABSENCE
    };

    inline const std::shared_ptr<const parser::Operator> CHECK_ABSENCE =
        std::make_shared<const parser::Operator>(std::move(CHECK_ABSENCE_DECLARATION));

    // `or` operator

    inline const std::vector<neon_compiler::ast::nodes::OperatorSyntaxPatternElement> FALLBACK_OR_PATTERN
    {
        neon_compiler::ast::nodes::OperatorSyntaxParameter{},
        neon_compiler::ast::nodes::TokenPattern{neon_compiler::TokenType::FALLBACK_OR},
        neon_compiler::ast::nodes::OperatorSyntaxParameter{}
    };

    inline const neon_compiler::ast::nodes::OperatorDeclaration FALLBACK_OR_DECLARATION
    {
        FALLBACK_OR_PATTERN,
        0,
        neon_compiler::ast::nodes::OperatorAssociativity::LEFT,
        neon_compiler::ast::nodes::BuiltinOperatorKind::FALLBACK
    };

    inline const std::shared_ptr<const parser::Operator> FALLBACK_OR =
        std::make_shared<const parser::Operator>(std::move(FALLBACK_OR_DECLARATION));

    inline const std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> PREFIX{GIVE_AND_ASSIGN, GIVE};
    inline const std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> INFIX{MEMBER_ACCESS_DOT, ASSIGNMENT, FALLBACK_OR};
    inline const std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> POSTFIX{CHECK_PRESENCE, CHECK_ABSENCE};
}

namespace operator_table_error_messages
{
    constexpr std::string_view ADD_AFTER_FINALISE =
        "Add after finalise";
    constexpr std::string_view INVALID_FIXITY =
        "Invalid operator fixity";
}

class OperatorTable
{
public:
    void add(std::shared_ptr<const neon_compiler::parser::Operator> op);
    void add_all(std::shared_ptr<const OperatorTable> other);

    std::shared_ptr<const neon_compiler::parser::Operator> match_prefix
    (
        const neon_compiler::TokenReader& reader,
        neon_compiler::parser::PeekCursor peek_cursor,
        const FuncParseExpressionWCursor& func_parse_expression_w_cursor,
        uint max_subordination
    );
    std::shared_ptr<const neon_compiler::parser::Operator> match_infix
    (
        const neon_compiler::TokenReader& reader,
        neon_compiler::parser::PeekCursor peek_cursor,
        const FuncParseExpressionWCursor& func_parse_expression_w_cursor,
        uint max_subordination
    );
    std::shared_ptr<const neon_compiler::parser::Operator> match_postfix
    (
        const neon_compiler::TokenReader& reader,
        neon_compiler::parser::PeekCursor peek_cursor,
        const FuncParseExpressionWCursor& func_parse_expression_w_cursor,
        uint max_subordination
    );
private:
    std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> prefix_operators;
    std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> infix_operators;
    std::vector<std::shared_ptr<const neon_compiler::parser::Operator>> postfix_operators;
    bool finalised{false};

    void finalise();
    void check_not_finalised() const;
    void sort_operator_list(std::vector<std::shared_ptr<const neon_compiler::parser::Operator>>& list);

    std::shared_ptr<const neon_compiler::parser::Operator> match
    (
        const std::vector<std::shared_ptr<const neon_compiler::parser::Operator>>& operators,
        const neon_compiler::TokenReader& reader,
        PeekCursor peek_cursor,
        const FuncParseExpressionWCursor& func_parse_expression_w_cursor,
        uint max_subordination,
        bool skip_fist
    );
};

}

#endif // OPERATOR_TABLE_HPP
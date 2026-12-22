#include "expression_parser.hpp"

using namespace neon_compiler;
using namespace neon_compiler::parser;
using namespace neon_compiler::ast::nodes;
using namespace neon_compiler::analysis;

ExpressionParser::ExpressionParser
(
    std::shared_ptr<logging::Logger> init_logger,
    neon_compiler::TokenReader* init_reader,
    FuncReportToken* init_func_report_token,
    neon_compiler::parser::OperatorTable* init_operator_table
) :
    logger{init_logger},
    reader{init_reader},
    func_report_token{init_func_report_token},
    operator_table{init_operator_table}
{}

const Token& ExpressionParser::peek_w_peek_cursor(PeekCursor peek_cursor, uint offset)
{
    return reader->peek((peek_cursor ? *peek_cursor : 0) + offset);
}

const Token& ExpressionParser::consume_w_peek_cursor(PeekCursor peek_cursor, uint offset)
{
    if(peek_cursor)
    {
        const Token& token = peek_w_peek_cursor(peek_cursor, offset);
        *peek_cursor += offset + 1;
        return token;
    }
    else
    {
        const Token& token = reader->consume(offset);
        return token;
    }
}

const neon_compiler::Token& ExpressionParser::consume_w_peek_cursor_and_report
(
    AnalysisEntryType type,
    AnalysisSeverity severity,
    PeekCursor peek_cursor,
    std::optional<std::string> info
)
{
    if(peek_cursor)
    {
        return consume_w_peek_cursor(peek_cursor);
    }
    else
    {
        const Token& token = consume_w_peek_cursor(peek_cursor);
        (*func_report_token)(type, severity, token, info);
        return token;
    }
}

std::optional<neon_compiler::ast::ModuleMemberID> ExpressionParser::parse_identifier(AnalysisEntryType type, AnalysisSeverity severity, PeekCursor peek_cursor)
{
    std::vector<std::string> parts;
    std::vector<Token> tokens;

    bool continue_reading{true};
    do
    {
        if(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::IDENTIFIER)
        {
            return std::nullopt;
        }

        Token token = consume_w_peek_cursor(peek_cursor);
        tokens.push_back(token);
        parts.emplace_back(token.get_lexeme().value());

        continue_reading = peek_w_peek_cursor(peek_cursor).get_type() == TokenType::STATIC_ACCESSOR;
        if(continue_reading)
        {
            tokens.push_back(consume_w_peek_cursor(peek_cursor));
        }
    }
    while(continue_reading);

    neon_compiler::ast::ModuleMemberID id{parts};
    std::string id_string = id.to_string();

    if(!peek_cursor)
    {
        for(const Token& token : tokens)
        {
            (*func_report_token)(type, severity, token, id_string);
        }
    }

    return id;
}

std::vector<GenericArgument> ExpressionParser::parse_generic_arguments(PeekCursor peek_cursor)
{
    std::vector<GenericArgument> args;

    if(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::SMALLER_THAN)
    {
        return args;
    }

    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);

    while(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::END_OF_FILE)
    {
        TokenType tt = peek_w_peek_cursor(peek_cursor).get_type();

        if(tt == TokenType::LITERAL_NUMBER)
        {
            const Token& token = consume_w_peek_cursor_and_report(AnalysisEntryType::LITERAL_NUMBER, AnalysisSeverity::INFO, peek_cursor);
            args.emplace_back(std::string{token.get_lexeme().value()});
        }
        else if(tt == TokenType::BOOL_FALSE)
        {
            consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
            args.emplace_back(std::string{VALUE_FALSE});
        }
        else if(tt == TokenType::BOOL_TRUE)
        {
            consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
            args.emplace_back(std::string{VALUE_TRUE});
        }
        else if(tt == TokenType::IDENTIFIER)
        {
            const neon_compiler::ast::ModuleMemberID reference =
                parse_identifier(AnalysisEntryType::REFERENCE, AnalysisSeverity::INFO, peek_cursor).value();

            args.emplace_back(reference.to_string(), true, parse_generic_arguments(peek_cursor));
        }

        tt = peek_w_peek_cursor(peek_cursor).get_type();

        if(tt == TokenType::GREATER_THAN)
        {
            break;
        }
        else while(tt != TokenType::COMMA && tt != TokenType::END_OF_FILE)
        {
            consume_w_peek_cursor_and_report(AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR, peek_cursor,
                std::string{expression_error_messages::INVALID_GENERIC_ARGUMENT});

            tt = peek_w_peek_cursor(peek_cursor).get_type();
        }

        consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor); // Consume `,`
    }

    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor); // Consume `>`

    return args;
}

std::unique_ptr<Expression> ExpressionParser::parse_expression(PeekCursor peek_cursor, uint max_subordination)
{
    // Implements Pratt parsing, but with subordination instead of precedence

    FuncParseExpressionWCursor func_parse_expression_w_cursor = [this] (uint peek_offset, uint expression_max_subordination)
    {
        parse_expression(&peek_offset, expression_max_subordination);
        return peek_offset;
    };

    std::unique_ptr<Expression> left = parse_prefix_expression(peek_cursor, func_parse_expression_w_cursor, max_subordination);

    if(!left)
    {
        logger->info("Parsing encountered an invalid expression. (prefix)");
        return nullptr;
    }

    while(true)
    {
        std::shared_ptr<const Operator> op = operator_table->match_infix(*reader, peek_cursor, func_parse_expression_w_cursor, max_subordination);

        if(!op)
        {
            op = operator_table->match_postfix(*reader, peek_cursor, func_parse_expression_w_cursor, max_subordination);
        }

        if(!op)
        {
            break;
        }

        left = parse_operator_call_expression(peek_cursor, op, std::move(left));

        if(!left)
        {
            logger->info("Parsing encountered an invalid expression. (infix/postfix)");
            return nullptr;
        }
    }

    return left;
}

std::unique_ptr<Expression> ExpressionParser::parse_prefix_expression
(
    PeekCursor peek_cursor,
    FuncParseExpressionWCursor func_parse_expression_w_cursor,
    uint max_subordination
)
{
    {
        std::unique_ptr<Expression> expr = parse_parenthesised_expression(peek_cursor);
        if(expr) { return expr; }
    }

    {
        // Handle prefix operators
        std::shared_ptr<const Operator> op = operator_table->match_prefix(*reader, peek_cursor, func_parse_expression_w_cursor, max_subordination);
        if(op) { return parse_operator_call_expression(peek_cursor, op); }
    }

    {
        std::unique_ptr<Expression> expr = parse_terminating_expression(peek_cursor);
        if(expr) { return expr; }
    }

    consume_w_peek_cursor_and_report(AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR, peek_cursor,
        std::string{expression_error_messages::INVALID_EXPRESSION});

    return nullptr;
}


std::unique_ptr<Expression> ExpressionParser::parse_terminating_expression(PeekCursor peek_cursor)
{
    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::LITERAL_NUMBER)
    {
        return std::make_unique<LiteralNumberExpression>
        (
            std::string{consume_w_peek_cursor_and_report(AnalysisEntryType::LITERAL_NUMBER, AnalysisSeverity::INFO, peek_cursor)
                .get_lexeme().value()}
        );
    }

    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::LITERAL_STRING)
    {
        return std::make_unique<LiteralStringExpression>
        (
            std::string{consume_w_peek_cursor_and_report(AnalysisEntryType::LITERAL_STRING, AnalysisSeverity::INFO, peek_cursor)
                .get_lexeme().value()}
        );
    }

    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::BOOL_TRUE)
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
        return std::make_unique<LiteralBooleanExpression>(true);
    }

    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::BOOL_FALSE)
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
        return std::make_unique<LiteralBooleanExpression>(false);
    }

    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::EMPTY)
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
        return std::make_unique<OptionalEmpty>();
    }

    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::IDENTIFIER)
    {
        return parse_named_expression(peek_cursor);
    }

    return nullptr;
}

std::unique_ptr<Expression> ExpressionParser::parse_parenthesised_expression(PeekCursor peek_cursor)
{
    if(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::BRACKET_ROUND_OPEN)
    {
        return nullptr;
    }
    
    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);

    std::unique_ptr<Expression> expr = parse_expression(peek_cursor);
    if(peek_w_peek_cursor(peek_cursor).get_type() == TokenType::BRACKET_ROUND_CLOSE)
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);
    }
    else
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR, peek_cursor,
            std::string{expression_error_messages::INVALID_PARENTHESISED_EXPRESSION__EXPECTED_CLOSING_BRACKET});
    }

    return expr;
}

std::unique_ptr<Expression> ExpressionParser::parse_named_expression(PeekCursor peek_cursor)
{
    // At this point, an identifier should be guaranteed.
    neon_compiler::ast::ModuleMemberID id{parse_identifier(AnalysisEntryType::REFERENCE, AnalysisSeverity::INFO, peek_cursor).value()};

    TokenType token_type = peek_w_peek_cursor(peek_cursor).get_type();

    if(token_type != TokenType::BRACKET_ROUND_OPEN && token_type != TokenType::SMALLER_THAN)
    {
        return std::make_unique<SimpleRead>(id.to_string());
    }

    std::vector<GenericArgument> generic_args;

    if(token_type == TokenType::SMALLER_THAN)
    {
        generic_args = parse_generic_arguments(peek_cursor);
    }

    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);

    std::vector<std::unique_ptr<Expression>> argument_expressions;
    
    if(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::BRACKET_ROUND_CLOSE)
    {
        argument_expressions = parse_argument_expressions(peek_cursor);
    }

    // Consume `)`
    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);

    return std::make_unique<FunctionCall>(id.to_string(), std::move(generic_args), std::move(argument_expressions));
}

std::vector<std::unique_ptr<Expression>> ExpressionParser::parse_argument_expressions(PeekCursor peek_cursor)
{
    std::vector<std::unique_ptr<Expression>> argument_expressions;

    while(!reader->end_of_file_reached(peek_cursor ? *peek_cursor : 0))
    {
        std::unique_ptr<Expression> arg_expr = parse_expression(peek_cursor);

        if(arg_expr)
        {
            argument_expressions.push_back(std::move(arg_expr));
        }

        TokenType token_type = peek_w_peek_cursor(peek_cursor).get_type();

        while(!reader->end_of_file_reached() && token_type != TokenType::COMMA)
        {
            if(token_type == TokenType::BRACKET_ROUND_CLOSE)
            {
                return argument_expressions;
            }

            consume_w_peek_cursor_and_report(AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR, peek_cursor,
                std::string{expression_error_messages::INVALID_ARGUMENT_EXPRESSION});

            token_type = peek_w_peek_cursor(peek_cursor).get_type();
        }

        consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::INFO, peek_cursor);
    }

    consume_w_peek_cursor_and_report(AnalysisEntryType::SEPARATOR, AnalysisSeverity::ERROR, peek_cursor,
        std::string{expression_error_messages::UNEXPECTED_END_OF_FILE_IN_ARGUMENT_LIST});

    return argument_expressions;
}

std::unique_ptr<Expression> ExpressionParser::parse_operator_call_expression
(
    PeekCursor peek_cursor,
    std::shared_ptr<const Operator> op,
    std::unique_ptr<Expression> first_argument
)
{
    const OperatorDeclaration* declaration = op->get_declaration();

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::MEMBER_ACCESS)
    {
        return parse_member_access_dot_expression(peek_cursor, std::move(first_argument));
    }

    std::vector<std::unique_ptr<Expression>> arguments;

    bool first_argument_passed{first_argument};

    if(first_argument_passed) { arguments.push_back(std::move(first_argument)); }
    const std::vector<OperatorSyntaxPatternElement>& pattern = declaration->pattern;

    for(std::size_t i = (first_argument_passed ? 1 : 0); i < pattern.size(); ++i)
    {
        const OperatorSyntaxPatternElement& elem = pattern[i];

        if(std::holds_alternative<TokenPattern>(elem))
        {
            consume_w_peek_cursor_and_report(AnalysisEntryType::KEYWORD, AnalysisSeverity::INFO, peek_cursor);
            continue;
        }

        uint max_subordination = declaration->subordination - 1;
        if(i == pattern.size() - 1 && declaration->associativity == OperatorAssociativity::RIGHT) { ++max_subordination; }

        std::unique_ptr<Expression> argument = parse_expression(peek_cursor, max_subordination);

        if(!argument)
        {
            logger->info("Operator call expression failed to parse argument. (pattern element index: " + std::to_string(i) + ")");
            return nullptr;
        }

        arguments.push_back(std::move(argument));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::ASSIGNMENT)
    {
        // The assignment operator must be declared so arguments[0] and arguments[1] always has a value here.
        return std::make_unique<Assignment>(std::move(arguments[0]), std::move(arguments[1]));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::GIVE)
    {
        // The `give` operator must be declared so arguments[0] always has a value here.
        return std::make_unique<Give>(std::move(arguments[0]));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::GIVE_AND_ASSIGN)
    {
        // The "give and assign" operator must be declared so arguments[0] and arguments[1] always has a value here.
        return std::make_unique<GiveAndAssign>(std::move(arguments[0]), std::move(arguments[1]));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::CHECK_PRESENCE)
    {
        // The `present` operator must be declared so arguments[0] always has a value here.
        return std::make_unique<CheckPresence>(std::move(arguments[0]));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::CHECK_ABSENCE)
    {
        // The `absent` operator must be declared so arguments[0] always has a value here.
        return std::make_unique<CheckAbsence>(std::move(arguments[0]));
    }

    if(declaration->builtin_operator_kind == BuiltinOperatorKind::FALLBACK)
    {
        // The fallback operator must be declared so arguments[0] and arguments[1] always has a value here.
        return std::make_unique<Fallback>(std::move(arguments[0]), std::move(arguments[1]));
    }

    return std::make_unique<OperatorCallExpression>(std::move(arguments), op);
}

std::unique_ptr<Expression> ExpressionParser::parse_member_access_dot_expression
(
    PeekCursor peek_cursor,
    std::unique_ptr<Expression> first_argument
)
{
    // Consume `.`
    consume_w_peek_cursor_and_report(AnalysisEntryType::OPERATOR, AnalysisSeverity::INFO, peek_cursor);

    // The dot operator must be declared so first_argument always has a value here.

    if(peek_w_peek_cursor(peek_cursor).get_type() != TokenType::IDENTIFIER)
    {
        consume_w_peek_cursor_and_report(AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR, peek_cursor);
        return nullptr;
    }

    std::unique_ptr<Expression> second_argument = parse_named_expression(peek_cursor);

    if(dynamic_cast<SimpleRead*>(second_argument.get()))
    {
        std::unique_ptr<SimpleRead> read =
            std::unique_ptr<SimpleRead>
            (
                static_cast<SimpleRead*>(second_argument.release())
            );
        return std::make_unique<ObjectRead>(std::move(first_argument), read->reference_name);
    }
    else
    {
        std::unique_ptr<FunctionCall> call =
            std::unique_ptr<FunctionCall>
            (
                static_cast<FunctionCall*>(second_argument.release())
            );

        return std::make_unique<ObjectFunctionCall>
        (
            std::move(first_argument),
            call->function_name,
            std::move(call->generic_arguments),
            std::move(call->arguments)
        );
    }
}

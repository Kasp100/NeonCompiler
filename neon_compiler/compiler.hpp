#ifndef COMPILER_HPP
#define COMPILER_HPP

#include <memory>
#include <vector>
#include <string>
#include "../logging/logger.hpp"
#include "ast/nodes/nodes.hpp"
#include "analysis/analysis_result.hpp"
#include "lexer/tokenisation_error.hpp"
#include "parser/parser.hpp"
#include "token.hpp"
#include "../reading/source_position.hpp"

namespace neon_compiler
{

class Compiler
{
public:
    explicit Compiler(std::shared_ptr<logging::Logger> init_logger);

    bool read_file(std::unique_ptr<std::istream> stream, std::string_view file_name);
    bool has_input_errors() const;
    void build() const;
    neon_compiler::analysis::AnalysisResult generate_analysis() const;

private:
    std::shared_ptr<logging::Logger> logger;
    std::unordered_map<std::string, std::vector<neon_compiler::Token>> file_tokens;
    std::unordered_map<std::string, reading::SourcePosition> file_end_positions;
    std::unordered_map<std::string, std::vector<lexer::TokenisationError>> file_lexer_errors;
    std::shared_ptr<neon_compiler::ast::nodes::Root> root_node;
    std::shared_ptr<neon_compiler::parser::OperatorMap> operator_map;
    bool input_errors = false;
};

}

#endif // COMPILER_HPP

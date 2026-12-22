#ifndef DECLARATION_KEY_HPP
#define DECLARATION_KEY_HPP

#include <string_view>
#include <variant>
#include <vector>
#include "symbols.hpp"

namespace neon_compiler::semantic_analyser
{

using DeclarationKey = std::variant
<
    Name,
    NameWithParamTypes,
    OperatorIDWithParamTypes
>;

struct Name
{
    std::string_view value;
};

struct NameWithParamTypes
{
    std::string_view name;
    std::vector<neon_compiler::semantic_analyser::TypeID> param_types;
};

struct OperatorIDWithParamTypes
{
    std::string_view operator_id;
    std::vector<neon_compiler::semantic_analyser::TypeID> param_types;
};

}

#endif // DECLARATION_KEY_HPP
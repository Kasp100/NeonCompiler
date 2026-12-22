#ifndef ANALYSIS_ENTRY_HPP
#define ANALYSIS_ENTRY_HPP

#include <string_view>
#include "../token.hpp"

namespace neon_compiler::analysis
{

enum class AnalysisEntryType
{
    UNKNOWN,
    KEYWORD,
    SEPARATOR,
    OPERATOR,
    LITERAL_NUMBER,
    LITERAL_CHAR,
    LITERAL_STRING,
    DECLARATION,
    REFERENCE,
    MODULE
};

enum class AnalysisSeverity
{
    INFO,
    WARNING,
    ERROR
};

struct AnalysisEntry
{
    const std::string_view file;
    const AnalysisEntryType type;
    const AnalysisSeverity severity;
    const reading::SourcePosition source_position;
    const uint32_t length;
    const std::optional<std::string> info;
};

}

#endif // ANALYSIS_ENTRY_HPP
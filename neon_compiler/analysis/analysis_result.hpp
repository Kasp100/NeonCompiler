#ifndef ANALYSIS_RESULT_HPP
#define ANALYSIS_RESULT_HPP

#include <vector>
#include "analysis_reporter.hpp"
#include "../lexer/tokenisation_error.hpp"

namespace neon_compiler::analysis
{

class AnalysisResult : public AnalysisReporter
{
public:
    void report_lexer_error(const std::string& file, const lexer::TokenisationError& error)
    {
        report(AnalysisEntry{file, AnalysisEntryType::UNKNOWN, AnalysisSeverity::ERROR,
            error.source_position, 0, std::string{error.message}});
    }

    void report(const AnalysisEntry& entry) override
    {
        entries_.push_back(entry);
        if (entry.severity == AnalysisSeverity::ERROR)
        {
            has_errors_ = true;
        }
    }

    const std::vector<AnalysisEntry>& entries() const
    {
        return entries_;
    }

    bool has_errors() const
    {
        return has_errors_;
    }

private:
    std::vector<AnalysisEntry> entries_;
    bool has_errors_{false};
};

}

#endif // ANALYSIS_RESULT_HPP

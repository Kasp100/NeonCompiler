#include "module_member_id.hpp"

using namespace neon_compiler::ast;

ModuleMemberID::ModuleMemberID
(
    std::vector<std::string> init_parts
) :
    parts{std::move(init_parts)}
{}

std::string ModuleMemberID::to_string() const
{
    std::string s{};
    bool first = true;
    for(const std::string& part : parts)
    {
        if(first)
        {
            first = false;
        }
        else
        {
            s += "::";
        }
        s += part;
    }
    return s;
}

std::size_t ModuleMemberID::get_length() const
{
    return parts.size();
}

std::string ModuleMemberID::get_last_part() const
{
    return parts[parts.size() - 1];
}

ModuleMemberID ModuleMemberID::append(std::string part) const
{
    std::vector<std::string> new_parts{parts};
    new_parts.push_back(std::move(part));
    return ModuleMemberID{new_parts};
}

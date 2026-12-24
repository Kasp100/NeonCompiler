#include "token_reader.hpp"

#include <stdexcept>

using namespace neon_compiler;

TokenReader::TokenReader
(
    std::span<const neon_compiler::Token> init_tokens
) :
    tokens{init_tokens}
{
    if(tokens.empty())
    {
        throw std::invalid_argument{"Token stream must not be empty"};
    }

    for(uint index = 0; index < static_cast<uint>(tokens.size()); ++index)
    {
        const bool is_last_token = index + 1 == static_cast<uint>(tokens.size());
        const bool is_eof_token = tokens[index].get_type() == TokenType::END_OF_FILE;

        if(is_eof_token != is_last_token)
        {
            throw std::invalid_argument{"Token stream must end with exactly one EOF token"};
        }
    }
}

const Token& TokenReader::consume(uint offset)
{
    reading_index += offset;
    const Token& token = peek();
    ++reading_index;
    return token;
}

const Token& TokenReader::peek(uint offset) const
{
    uint peek_reading_index = reading_index + offset;
    uint tokens_size = static_cast<uint>(tokens.size());

    if(peek_reading_index >= tokens_size)
    {
        peek_reading_index = tokens_size - 1;
    }

    return tokens[peek_reading_index];
}

bool TokenReader::end_of_file_reached(uint offset) const
{
    return peek(offset).get_type() == TokenType::END_OF_FILE;
}

void TokenReader::reset()
{
    reading_index = 0;
}

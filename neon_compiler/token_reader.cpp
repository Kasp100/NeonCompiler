#include "token_reader.hpp"

#include <stdexcept>

using namespace neon_compiler;

TokenReader::TokenReader
(
    std::span<const neon_compiler::Token> init_tokens,
    reading::SourcePosition eof_position
) :
    tokens{init_tokens},
    eof_token{TokenType::END_OF_FILE, eof_position, 0}
{
    for(uint index = 0; index < static_cast<uint>(tokens.size()); ++index)
    {
        if(tokens[index].get_type() == TokenType::END_OF_FILE)
        {
            throw std::invalid_argument{"TokenReader input must not contain EOF tokens"};
        }
    }
}

const Token& TokenReader::consume(uint offset)
{
    const uint tokens_size = static_cast<uint>(tokens.size());
    if(offset > tokens_size - reading_index)
    {
        reading_index = tokens_size;
    }
    else
    {
        reading_index += offset;
    }
    const Token& token = peek();
    if(reading_index < tokens_size)
    {
        ++reading_index;
    }
    return token;
}

const Token& TokenReader::peek(uint offset) const
{
    const uint tokens_size = static_cast<uint>(tokens.size());

    if(offset >= tokens_size - reading_index)
    {
        return eof_token;
    }

    return tokens[reading_index + offset];
}

bool TokenReader::end_of_file_reached(uint offset) const
{
    return peek(offset).get_type() == TokenType::END_OF_FILE;
}

void TokenReader::reset()
{
    reading_index = 0;
}

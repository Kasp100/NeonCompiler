#include "token_reader.hpp"

using namespace neon_compiler;

TokenReader::TokenReader
(
    std::span<const neon_compiler::Token> init_tokens
) :
    tokens{init_tokens}
{}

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

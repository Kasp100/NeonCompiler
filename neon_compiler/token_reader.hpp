#ifndef TOKEN_READER_HPP
#define TOKEN_READER_HPP

#include <memory>
#include <span>
#include "token.hpp"

namespace neon_compiler
{
    class TokenReader
    {
    public:
        TokenReader
        (
            std::span<const neon_compiler::Token> init_tokens,
            reading::SourcePosition eof_position
        );

        const neon_compiler::Token& consume(uint offset = 0);
        const neon_compiler::Token& peek(uint offset = 0) const;
        bool end_of_file_reached(uint offset = 0) const;
        void reset();

    private:
        std::span<const neon_compiler::Token> tokens;
        neon_compiler::Token eof_token;
        uint reading_index{0};
    };

}

#endif // TOKEN_READER_HPP

#ifndef _MSCE_COMPRESS_I_COMPRESSOR_HPP_
#define _MSCE_COMPRESS_I_COMPRESSOR_HPP_
#include <cstddef>

namespace msce::compress
{
    class ICompressor
    {
    public:
        virtual ~ICompressor() = default;
        virtual char *compress(const char *buffer, std::size_t input_size, std::size_t &output_size) = 0;
        virtual char *decompress(const char *buffer, std::size_t input_size, std::size_t &output_size) = 0;
    };
}

#endif //_MSCE_COMPRESS_I_COMPRESSOR_HPP_
#ifndef _MSCE_COMPRESS_HUFFMAN_HPP_
#define _MSCE_COMPRESS_HUFFMAN_HPP_
#include <cstddef>
#include <queue>
#include <stack>
#include <cstring>
#include <unistd.h>
#include <map>
#include <memory>
#include "iCompressor.hpp"
#include "binary_tree.hpp"
using namespace std;
namespace msce::compress
{
    class HuffmanCompressor
    {

    private:
        map<char, size_t> get_char_frequencies(const char *buffer, size_t input_size);

        void build_huffman_tree(BinaryTree<size_t> &tree, map<char, size_t> freqs, map<Node<size_t> *, char> &char_nodes);

        void get_char_codes_helper(Node<size_t> *node, string &code, map<char, string> &char_codes, map<Node<size_t> *, char> &char_nodes);

        map<char, string> get_char_codes(BinaryTree<size_t> &tree, map<Node<size_t> *, char> &char_nodes);

    public:
        char *compress(const char *buffer, size_t input_size, size_t &output_size, map<char, size_t> &frequencies);

        /// @brief Decompresses the input buffer.
        /// @param buffer The input binary buffer
        /// @param input_size The input buffer size
        /// @param output_size The output buffer size
        /// @param frequencies The char-frequency pair used to rebuild binnary tree
        /// @return A buffer containing decompressed data.
        char *decompress(const char *buffer, size_t input_size, size_t &output_size, map<char, size_t> frequencies);
    };
}

#endif //_MSCE_COMPRESS_HUFFMAN_HPP_
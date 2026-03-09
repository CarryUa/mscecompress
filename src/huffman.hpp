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
        map<char, size_t> get_char_frequencies(const char *buffer, size_t input_size)
        {
            // Time complexity: O(n log n)
            // Space complexity: O(n)
            map<char, size_t> m{};
            for (size_t i = 0; i < input_size; i++)
            {
                m[buffer[i]]++;
            }
            return m;
        }

        void build_huffman_tree(BinaryTree<size_t> &tree, map<char, size_t> freqs, map<Node<size_t> *, char> &char_nodes)
        {

            auto cmp_func = [](const pair<Node<size_t> *, size_t> &a, const pair<Node<size_t> *, size_t> &b)
            {
                if (a.first->data != b.first->data)
                    return a.first->data > b.first->data;

                return a.second > b.second;
            };
            priority_queue<pair<Node<size_t> *, size_t>, vector<pair<Node<size_t> *, size_t>>, decltype(cmp_func)> roots(cmp_func);

            size_t cur_node_id = 0;

            // create leafs
            for (const auto &[ch, freq] : freqs)
            {
                auto node = tree.insert(freq);
                char_nodes[node] = ch;
                roots.push(pair<Node<size_t> *, size_t>(node, cur_node_id));
                cur_node_id++;
            }

            // loop until all are merged into one
            while (roots.size() > 1)
            {
                auto node1 = roots.top();
                roots.pop();
                auto node2 = roots.top();
                roots.pop();

                auto new_root = tree.insert(node1.first->data + node2.first->data);
                new_root->link_left(*(node1.first));
                new_root->link_right(*(node2.first));
                roots.push(pair<Node<size_t> *, size_t>(new_root, cur_node_id));
                cur_node_id++;
            }
        }

        void get_char_codes_helper(Node<size_t> *node, string &code, map<char, string> &char_codes, map<Node<size_t> *, char> &char_nodes)
        {
            if (node == nullptr)
                return;

            if (node->is_leaf())
            {
                char_codes[char_nodes[node]] = code;
            }

            code.push_back('0');
            get_char_codes_helper(node->left_child, code, char_codes, char_nodes);
            code.pop_back();

            code.push_back('1');
            get_char_codes_helper(node->right_child, code, char_codes, char_nodes);
            code.pop_back();
        }

        map<char, string> get_char_codes(BinaryTree<size_t> &tree, map<Node<size_t> *, char> &char_nodes)
        {
            map<char, string> result{};
            string code = "";
            get_char_codes_helper(tree.get_root_node(), code, result, char_nodes);

            return result;
        }

    public:
        char *compress(const char *buffer, size_t input_size, size_t &output_size, map<char, size_t> &frequencies)
        {
            string compressed;
            output_size = 0;

            frequencies = get_char_frequencies(buffer, input_size);

            map<Node<size_t> *, char> char_nodes;

            BinaryTree<size_t> tree;
            build_huffman_tree(tree, frequencies, char_nodes);

            auto codes = get_char_codes(tree, char_nodes);

            for (size_t i = 0; i < input_size; i++)
            {
                compressed += codes[buffer[i]];
            }

            output_size = compressed.length();

            char *target = new char[output_size]();
            memcpy(target, compressed.c_str(), output_size);
            return target;
        }

        /// @brief Decompresses the input buffer.
        /// @param buffer The input binary buffer
        /// @param input_size The input buffer size
        /// @param output_size The output buffer size
        /// @param frequencies The char-frequency pair used to rebuild binnary tree
        /// @return A buffer containing decompressed data.
        char *decompress(const char *buffer, size_t input_size, size_t &output_size, map<char, size_t> frequencies)
        {
            if (input_size == 0)
                return new char[0];

            string out_str = "";

            map<Node<size_t> *, char> leafs;
            BinaryTree<size_t> tree;
            this->build_huffman_tree(tree, frequencies, leafs);
            Node<size_t> *current_node = tree.get_root_node();

            size_t in_buffer_position = 0;
            size_t out_buffer_position = 0;
            unsigned char distance_since_last_leaf = 0;
            while (in_buffer_position < input_size)
            {
                if (current_node->is_leaf())
                {
                    out_str += leafs[current_node];
                    out_buffer_position++;
                    cout << "Decoded: '" << leafs[current_node] << "' (ASCII " << (int)leafs[current_node] << ")" << endl;
                    current_node = tree.get_root_node();
                    distance_since_last_leaf = 0;
                }

                if (buffer[in_buffer_position] == '0')
                {
                    current_node = current_node->left_child;
                }

                if (buffer[in_buffer_position] == '1')
                {
                    current_node = current_node->right_child;
                }

                if (current_node == nullptr)
                    break;

                ++in_buffer_position;
                ++distance_since_last_leaf;
            }

            output_size = out_str.length();
            char *output_buffer = new char[output_size]{};
            memcpy(output_buffer, out_str.c_str(), output_size);
            return output_buffer;
        }
    };
}

#endif //_MSCE_COMPRESS_HUFFMAN_HPP_
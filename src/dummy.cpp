#include "binary_tree.hpp"
#include "huffman.hpp"
#include "iCompressor.hpp"

#include <iostream>
#include <fstream>
#include <bitset>

using namespace std;
int main(int argc, char **argv)
{
    if (argc < 2)
        return -1;

    string output_file_name = argv[1];
    output_file_name += ".compressed";

    ifstream source_file(argv[1]);
    if (!source_file)
    {
        cerr << "Couldn't open file '" << argv[1] << "'" << endl;
        return -1;
    }

    source_file.seekg(0, ios::end);
    const size_t source_file_len = source_file.tellg();
    source_file.seekg(0, ios::beg);

    fstream output_file(output_file_name, ios::in | ios::out | ios::binary | ios::trunc);
    if (!output_file)
    {
        cerr << "Couldn't create file '" << argv[1] << "'" << endl;
        return -1;
    }

    msce::compress::HuffmanCompressor huffman_compressor;

    char *source_file_content = new char[source_file_len];
    source_file.read(source_file_content, source_file_len);

    size_t compressed_size = 0;
    map<char, size_t> frequencies;
    char *compressed_content = huffman_compressor.compress(source_file_content, source_file_len, compressed_size, frequencies);

    size_t bit_pos = 0;
    char byte = 0;
    for (size_t i = 0; i < compressed_size; i++)
    {
        unsigned char bit = compressed_content[i] == '1' ? 0x01 : 0x00;
        byte |= (bit << (7 - bit_pos));
        ++bit_pos;

        if (bit_pos == 8)
        {
            output_file.write(&byte, 1);
            byte = 0;
            bit_pos = 0;
        }
    }

    if (bit_pos > 0)
    {
        output_file.write(&byte, 1);
    }

    output_file.seekg(0, ios::end);
    size_t output_file_size = output_file.tellg();
    output_file.seekg(0, ios::beg);
    char *output_file_content = new char[output_file_size];
    output_file.read(output_file_content, output_file_size);

    string output_bitstring = "";
    for (size_t i = 0; i < output_file_size; ++i)
    {
        char byte = output_file_content[i];
        for (char bit_pos = 7; bit_pos >= 0; --bit_pos)
        {
            output_bitstring += ((byte >> bit_pos) & 0x01) ? '1' : '0';
        }
    }

    size_t decompressed_size = 0;
    char *decompressed = huffman_compressor.decompress(output_bitstring.c_str(), output_bitstring.length(), decompressed_size, frequencies);

    cout << decompressed << endl;

    source_file.close();
    output_file.close();

    delete[] decompressed;
    delete[] source_file_content;
    delete[] output_file_content;
    delete[] compressed_content;
}
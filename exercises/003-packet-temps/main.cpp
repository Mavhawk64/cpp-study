#include <cassert>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

std::string hex_decoder(std::string);
int stringcomp(std::string, std::string);
bool is_valid_hex_number(std::string);
bool is_valid_hex_character_from_ascii_val(int);
bool is_valid_hex_code(std::string);
int hex_value(char);

int main()
{
    assert(hex_value('0') == 0);
    assert(hex_value('1') == 1);
    assert(hex_value('2') == 2);
    assert(hex_value('3') == 3);
    assert(hex_value('4') == 4);
    assert(hex_value('5') == 5);
    assert(hex_value('6') == 6);
    assert(hex_value('7') == 7);
    assert(hex_value('8') == 8);
    assert(hex_value('9') == 9);
    assert(hex_value('A') == 10);
    assert(hex_value('B') == 11);
    assert(hex_value('C') == 12);
    assert(hex_value('D') == 13);
    assert(hex_value('E') == 14);
    assert(hex_value('F') == 15);

    assert(stringcomp(hex_decoder("00 2A 00 19"), "42, 2.5°C") == 0);
    assert(stringcomp(hex_decoder("00 2B FF F6"), "43, -1.0°C") == 0);
    assert(stringcomp(hex_decoder("FF FF 80 00"), "65535, -3276.8°C") == 0);
    assert(stringcomp(hex_decoder("00 00 7F FF"), "0, 3276.7°C") == 0);
    assert(stringcomp(hex_decoder("00 00 00 00"), "0, 0.0°C") == 0);
    // assert(stringcomp(hex_decoder("00 2A 00"), "?") == 0); // should throw error
    return 0;
}

int stringcomp(std::string lhs, std::string rhs)
{
    return std::strcmp(lhs.c_str(), rhs.c_str());
}

std::string hex_decoder(std::string hex)
{
    if (!is_valid_hex_code(hex))
    {
        throw std::invalid_argument("Hex code invalid.");
    }

    int sequence = 16 * 16 * 16 * hex_value(hex.at(0)) + 16 * 16 * hex_value(hex.at(1)) + 16 * hex_value(hex.at(3)) +
                   hex_value(hex.at(4));
    float raw_temp = (16 * 16 * 16 * hex_value(hex.at(6)) + 16 * 16 * hex_value(hex.at(7)) + 16 * hex_value(hex.at(9)) +
                      hex_value(hex.at(10)) - (hex_value(hex.at(6)) >= 8 ? 65536 : 0)) /
                     10.0;

    std::ostringstream oss;
    oss << sequence << ", " << std::fixed << std::setprecision(1) << raw_temp << "°C";
    std::string output = oss.str();

    // std::cout << output << "\n";
    return output;
}

bool is_valid_hex_code(std::string code)
{
    if (code.length() != 11)
    {
        return false;
    }
    for (int i = 0; i < code.length(); i++)
    {
        int ascii_val = static_cast<unsigned char>(code.at(i));
        // check if valid OR if we're on a legal Space character at specific spots.
        if (i % 3 == 2)
        {
            if (ascii_val != 32)
            {
                return false;
            }
        }
        else if (!is_valid_hex_character_from_ascii_val(ascii_val))
        {
            return false;
        }
    }
    return true;
}

bool is_valid_hex_number(std::string hex)
{
    if (hex.length() == 0)
    {
        return false;
    }
    for (int i = 0; i < hex.length(); i++)
    {
        int ascii_val = static_cast<unsigned char>(hex.at(i));
        if (!is_valid_hex_character_from_ascii_val(ascii_val))
        {
            return false;
        }
    }
    return true;
}

bool is_valid_hex_character_from_ascii_val(int ord)
{
    return (65 <= ord && ord <= 70) || (97 <= ord && ord <= 102) || (48 <= ord && ord <= 57);
}

int hex_value(char h)
{
    int ord = static_cast<unsigned char>(h);
    if (48 <= ord && ord <= 57)
    {
        return ord - 48;
    }
    if (65 <= ord && ord <= 70)
    {
        return ord - 65 + 10;
    }
    if (97 <= ord && ord <= 102)
    {
        return ord - 97 + 10;
    }
    std::string errval = "Character '" + std::string(1, h) + "' not a valid hex number.";
    throw std::invalid_argument(errval);
}
#include "Commit.h"
#include <cstdlib>

std::string FCommit::GenerateHash()
{
    const char* HexDigits = "0123456789abcdef";
    std::string Result;

    for (int Index = 0; Index < 7; ++Index)
    {
        Result += HexDigits[std::rand() % 16];
    }

    return Result;
}

// Prints the HEAD state block, then walks history from the current commit.
#include "PrintFunctions.h"
#include "Commit.h"
#include "Head.h"
#include "Branch.h"
#include <iostream>
#include <iomanip>

// ANSI color codes.
const char* Green = "\033[32m";
const char* Red = "\033[31m";
const char* Reset = "\033[0m";


std::string Colorize(const std::string& InText, const char* InColor, int InWidth)
{
    std::string Padded = InText;

    while (static_cast<int>(Padded.size()) < InWidth)
    {
        Padded += ' ';
    }

    return std::string(InColor) + Padded + Reset;
}

void PrintHistory(std::shared_ptr<FHead> InHead)
{
    std::shared_ptr<FCommit> Start = InHead->GetCurrentCommit();

    if (InHead->IsAttached())
    {
        std::shared_ptr<FBranch> Branch = InHead->GetBranch();
        std::string TipHash = "N/a";

        if (Branch->GetLatestCommit() != nullptr)
        {
            TipHash = Branch->GetLatestCommit()->mHash;
        }

        std::cout << "HEAD (" << Colorize("attached", Red, 8) << ")   "
            << "points at [" << Colorize(Branch->GetName(), Green, 10) << "]: " << TipHash << std::endl;

        std::cout << "Current branch: " << Colorize(Branch->GetName(), Green, 12)
            << "HashID of latest commit: " << TipHash << std::endl;
    }
    else
    {
        std::string CommitHash = "N/a";

        if (Start != nullptr)
        {
            CommitHash = Start->mHash;
        }

        std::cout << "HEAD (" << Colorize("detached", Red, 8) << ")   "
            << "points at [" << Colorize("commit", Green, 10) << "]: " << CommitHash << std::endl;

        std::cout << "Current branch: " << Colorize("no branch", Green, 12)
            << "HashID of latest commit: N/a" << std::endl;
    }

    std::cout << std::endl;

    // Walk backward from the current commit.
    std::shared_ptr<FCommit> Current = Start;

    while (Current != nullptr)
    {
        std::string BranchName = "no branch";

        if (std::shared_ptr<FBranch> OwningBranch = Current->mBranch.lock())
        {
            BranchName = OwningBranch->GetName();
        }

        std::string ParentHash = "N/a";

        if (Current->mParent != nullptr)
        {
            ParentHash = Current->mParent->mHash;
        }

        std::cout << "HashID of this commit: " << std::left << std::setw(10) << Current->mHash
            << "message: " << std::left << std::setw(30) << Current->mMessage
            << "branch: [" << Colorize(BranchName, Green, 10) << "]  "
            << "HashID of parent: " << ParentHash << std::endl;

        Current = Current->mParent;
    }

    std::cout << std::endl;
}
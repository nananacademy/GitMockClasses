#pragma once
#include <string>
#include <memory>
#include "UserInfo.h"

class FBranch;


// A single commit. Forms a singly linked list where each commit points back at
// its parent. Everything on a commit is immutable once created, so the members
// are public const and there are no getters. The hash is generated internally.
class FCommit
{
public:

    FCommit(const std::string& InMessage, const UserInfo& InUserInfo, std::shared_ptr<FCommit> InParent, std::weak_ptr<FBranch> InBranch)
        : mMessage(InMessage)
        , mAuthor(InUserInfo.GetAuthor())
        , mDate(InUserInfo.GetDate())
        , mParent(InParent)
        , mBranch(InBranch)
        , mHash(GenerateHash())
    {
    }

    const std::string mMessage;
    const std::string mAuthor;
    const std::string mDate;

    // Points back at the previous commit. Null for the first commit.
    const std::shared_ptr<FCommit> mParent;

    // A non-owning back-reference to the branch this commit was made on. Set
    // when committed in an attached state, expired or empty when committed
    // detached. Weak because a commit must never keep a branch alive.
    const std::weak_ptr<FBranch> mBranch;

    // A fake hash. In real Git this is a content hash, but a random value is
    // enough to give each commit a distinct identity for teaching.
    const std::string mHash;

private:

    static std::string GenerateHash();
};


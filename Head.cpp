#include "Head.h"
#include "Commit.h"
#include "Branch.h"

FHead::FHead(std::shared_ptr<FBranch> InBranch)
    : mBranch(InBranch), mDetachedCommit(nullptr)
{
}

void FHead::PointAtCommit(std::shared_ptr<FCommit> InCommit)
{
    mDetachedCommit = InCommit;
    mBranch = nullptr;
}

void FHead::AttachToBranch(std::shared_ptr<FBranch> InBranch)
{
    mBranch = InBranch;
    mDetachedCommit = nullptr;
}

void FHead::Commit(const std::string& InMessage, const UserInfo& InUserInfo)
{
    std::shared_ptr<FCommit> Parent = GetCurrentCommit();

    if (IsAttached())
    {
        std::shared_ptr<FCommit> NewCommit = std::make_shared<FCommit>(InMessage, InUserInfo, Parent, mBranch);
        mBranch->SetLatestCommit(NewCommit);
    }
    else
    {
        std::shared_ptr<FCommit> NewCommit = std::make_shared<FCommit>(InMessage, InUserInfo, Parent, std::weak_ptr<FBranch>());
        mDetachedCommit = NewCommit;
    }
}

std::shared_ptr<FCommit> FHead::GetCurrentCommit() const
{
    if (IsAttached())
    {
        return mBranch->GetLatestCommit();
    }

    return mDetachedCommit;
}

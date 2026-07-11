#pragma once
#include <string>
#include <memory>

class FBranch;
class FCommit;
class UserInfo;


// HEAD is a single pointer that points at either a branch (attached) or a
// commit (detached). Exactly one target is set. When attached, moving the
// branch tip is seen through HEAD automatically, so a commit never reassigns
// HEAD in that state. When detached, a commit reassigns HEAD's own target.
class FHead
{
public:
    FHead(std::shared_ptr<FBranch> InBranch);

private:
    // Set when HEAD is attached to a branch. Null when detached.
    std::shared_ptr<FBranch> mBranch;

    // Set when HEAD is detached. Null when attached to a branch.
    std::shared_ptr<FCommit> mDetachedCommit;

public:

    // Detached: HEAD points straight at a commit.
    void PointAtCommit(std::shared_ptr<FCommit> InCommit);

    // Attached: HEAD points at a branch.
    void AttachToBranch(std::shared_ptr<FBranch> InBranch);

    bool IsAttached() const 
    {
        return mBranch != nullptr;
    }

    // Making a commit. The parent is the current commit in either state. If
    // attached, the new commit is associated with the branch and the branch
    // tip moves forward, which HEAD sees for free. If detached, the commit is
    // associated with no branch and HEAD's own commit target moves forward,
    // leaving the new commit reachable only through HEAD until HEAD moves off.
    void Commit(const std::string& InMessage, const UserInfo& InUserInfo);

    // Resolves HEAD down to the actual commit it currently refers to.
    std::shared_ptr<FCommit> GetCurrentCommit() const;

    std::shared_ptr<FBranch> GetBranch() const 
    { 
        return mBranch;
    }

};
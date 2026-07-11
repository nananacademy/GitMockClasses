#pragma once
#include <string>
#include <memory>

class FCommit;

class FBranch
{
public:
    FBranch(const std::string& InName);

private:
    std::string mName;

    // Points at the tip of the branch. Null before the first commit.
    std::shared_ptr<FCommit> mLatestCommit;

public:
    std::string GetName() const
    {
        return mName;
    }

    std::shared_ptr<FCommit> GetLatestCommit() const 
    {
        return mLatestCommit;
    }

    void SetLatestCommit(std::shared_ptr<FCommit> InCommit);
};


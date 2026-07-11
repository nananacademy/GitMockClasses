#include "Branch.h"

FBranch::FBranch(const std::string& InName)
	:  mName(InName), mLatestCommit(nullptr)
{
}

void FBranch::SetLatestCommit(std::shared_ptr<FCommit> InCommit)
{
	mLatestCommit = InCommit;
}




#include "Head.h"
#include "Branch.h"
#include "Commit.h"
#include "memory.h"
#include "UserInfo.h"
#include "PrintFunctions.h"

int main()
{
    UserInfo User("Reid", "2026-07-01");

    std::shared_ptr<FBranch> mainBranch = std::make_shared<FBranch>("main");
    std::shared_ptr<FHead> head = std::make_shared<FHead>(mainBranch);

    // Attached commits. Each advances the branch tip, seen through HEAD for free.
    head->Commit("Initial commit", User);
    head->Commit("Add player movement", User);
    head->Commit("Fix jump height", User);

    PrintHistory(head);

    // Detach onto the parent of the tip.
    std::shared_ptr<FCommit> OlderCommit = mainBranch->GetLatestCommit()->mParent;
    head->PointAtCommit(OlderCommit);

    PrintHistory(head);

    // Commit while detached. Associated with no branch, reachable only through HEAD.
    head->Commit("commit on  detached HEAD", User);

    PrintHistory(head);

    head->AttachToBranch(mainBranch);
    head->Commit("commit once attached", User);

    PrintHistory(head);

    return 0;
}



#include "Head.h"
#include "Branch.h"
#include "Commit.h"
#include "memory.h"
#include "UserInfo.h"
#include "PrintFunctions.h"

#define COMMITATTACHED 0
#define COMMITINITIAL 0
#define DETACHHEAD 0

int main()
{
    UserInfo User("Reid", "2026-07-01");

    std::shared_ptr<FBranch> mainBranch = std::make_shared<FBranch>("main");
    std::shared_ptr<FHead> head = std::make_shared<FHead>(mainBranch);
    PrintHistory(head);

#if COMMITINITIAL
    head->Commit("commit A", User);
    PrintHistory(head);
#endif

#if COMMITATTACHED
    // Attached commits. Each advances the branch tip, seen through HEAD for free.
    head->Commit("commit B", User);
    head->Commit("commit C", User);
    PrintHistory(head);
#endif

#if DETACHHEAD
    // Detach onto the parent of the tip.
    std::shared_ptr<FCommit> OlderCommit = mainBranch->GetLatestCommit()->mParent;
    head->PointAtCommit(OlderCommit);

    PrintHistory(head);

    // Commit while detached. Associated with no branch, reachable only through HEAD.
    head->Commit("commit while detached", User);

    PrintHistory(head);

    head->AttachToBranch(mainBranch);
    PrintHistory(head);
#endif

#if COMMITATTACHED
    head->Commit("commit D", User);
    head->Commit("commit E", User);
    PrintHistory(head);
#endif

}



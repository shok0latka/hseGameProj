#include "BTTask_ForgetKeyKnownLocation.h"

#include "BehaviorTree/BlackboardComponent.h"

UBTTask_ForgetKeyKnownLocation::UBTTask_ForgetKeyKnownLocation()
{
    NodeName = "Forget Last Known Location";
}

EBTNodeResult::Type UBTTask_ForgetKeyKnownLocation::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory
)
{
    UBlackboardComponent* Blackboard =
        OwnerComp.GetBlackboardComponent();

    if (!Blackboard)
    {
        return EBTNodeResult::Failed;
    }

    Blackboard->SetValueAsBool(
        TEXT("HasLastKnownLocation"),
        false
    );

    Blackboard->ClearValue(
        TEXT("LastKnownLocation")
    );

    return EBTNodeResult::Succeeded;
}
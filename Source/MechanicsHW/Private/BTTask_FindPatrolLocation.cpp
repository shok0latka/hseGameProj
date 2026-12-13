#include "BTTask_FindPatrolLocation.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTTask_FindPatrolLocation::UBTTask_FindPatrolLocation()
{
    NodeName = "Find Patrol Location";

    BlackboardKey.AddVectorFilter(
        this,
        GET_MEMBER_NAME_CHECKED(
            UBTTask_FindPatrolLocation,
            BlackboardKey
        )
    );
}

EBTNodeResult::Type UBTTask_FindPatrolLocation::ExecuteTask(
    UBehaviorTreeComponent& OwnerComp,
    uint8* NodeMemory
)
{
    AAIController* AIController = OwnerComp.GetAIOwner();

    if (!AIController)
    {
        return EBTNodeResult::Failed;
    }

    APawn* Pawn = AIController->GetPawn();

    if (!Pawn)
    {
        return EBTNodeResult::Failed;
    }

    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();

    if (!Blackboard)
    {
        return EBTNodeResult::Failed;
    }

    const FVector HomeLocation =
        Blackboard->GetValueAsVector(HomeLocationKey);

    UNavigationSystemV1* NavSystem =
        UNavigationSystemV1::GetCurrent(GetWorld());

    if (!NavSystem)
    {
        return EBTNodeResult::Failed;
    }

    FNavLocation RandomLocation;

    const bool bFoundLocation =
        NavSystem->GetRandomReachablePointInRadius(
            HomeLocation,
            SearchRadius,
            RandomLocation
        );

    if (!bFoundLocation)
    {
        return EBTNodeResult::Failed;
    }

    Blackboard->SetValueAsVector(
        BlackboardKey.SelectedKeyName,
        RandomLocation.Location
    );

    return EBTNodeResult::Succeeded;
}
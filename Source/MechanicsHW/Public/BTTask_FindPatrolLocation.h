#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_FindPatrolLocation.generated.h"

UCLASS()
class MECHANICSHW_API UBTTask_FindPatrolLocation : public UBTTask_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTTask_FindPatrolLocation();

protected:
    UPROPERTY(EditAnywhere, Category = "AI")
    float SearchRadius = 1000.0f;

    UPROPERTY(EditAnywhere, Category = "AI")
    FName HomeLocationKey = "HomeLocation";

    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;
};
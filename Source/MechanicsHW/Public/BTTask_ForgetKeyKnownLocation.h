#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_ForgetKeyKnownLocation.generated.h"

UCLASS()
class MECHANICSHW_API UBTTask_ForgetKeyKnownLocation
    : public UBTTask_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTTask_ForgetKeyKnownLocation();

protected:
    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;
};
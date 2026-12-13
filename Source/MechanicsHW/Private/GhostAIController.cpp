
#include "GhostAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISense.h"
#include "GameFramework/Pawn.h"

AGhostAIController::AGhostAIController()
{
    AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(
        TEXT("AIPerception")
    );

    SetPerceptionComponent(*AIPerception);

    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(
        TEXT("SightConfig")
    );

    SightConfig->SightRadius = 1500.0f;
    SightConfig->LoseSightRadius = 1800.0f;
    SightConfig->PeripheralVisionAngleDegrees = 70.0f;

    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

    AIPerception->ConfigureSense(*SightConfig);

    AIPerception->SetDominantSense(
        UAISense_Sight::StaticClass()
    );

    HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(
    TEXT("HearingConfig")
    );

    HearingConfig->HearingRange = 100000.0f;

    HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
    HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
    HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;

    AIPerception->ConfigureSense(*HearingConfig);

    AIPerception->OnTargetPerceptionUpdated.AddDynamic(
        this,
        &AGhostAIController::HandleTargetPerceptionUpdated
    );
}

void AGhostAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (!BehaviorTreeAsset)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("GhostAIController: BehaviorTreeAsset is missing!"));
        return;
    }

    if (!BehaviorTreeAsset->BlackboardAsset)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("GhostAIController: BlackboardAsset is missing!"));
        return;
    }

    UBlackboardComponent* BlackboardComp = nullptr;

    if (UseBlackboard(
        BehaviorTreeAsset->BlackboardAsset,
        BlackboardComp))
    {
        BlackboardComp->SetValueAsVector(
            TEXT("HomeLocation"),
            InPawn->GetActorLocation()
        );

        RunBehaviorTree(BehaviorTreeAsset);
    }
}

void AGhostAIController::HandleTargetPerceptionUpdated(
    AActor* Actor,
    FAIStimulus Stimulus
)
{
    if (!Actor)
    {
        return;
    }

    UBlackboardComponent* BlackboardComp = GetBlackboardComponent();

    if (!BlackboardComp)
    {
        return;
    }

    const FAISenseID SenseID = Stimulus.Type;

    const FAISenseID SightID =
        UAISense::GetSenseID(UAISense_Sight::StaticClass());

    const FAISenseID HearingID =
        UAISense::GetSenseID(UAISense_Hearing::StaticClass());

    if (SenseID == SightID)
    {
        APawn* DetectedPawn = Cast<APawn>(Actor);

        if (!DetectedPawn || !DetectedPawn->IsPlayerControlled())
        {
            return;
        }

        if (Stimulus.WasSuccessfullySensed())
        {
            BlackboardComp->SetValueAsObject(
                TEXT("TargetActor"),
                Actor
            );

            BlackboardComp->SetValueAsVector(
                TEXT("LastKnownLocation"),
                Actor->GetActorLocation()
            );

            BlackboardComp->SetValueAsBool(
                TEXT("HasLastKnownLocation"),
                true
            );

            UE_LOG(LogTemp, Log, TEXT("Ghost detected player!"));
        }
        else
        {
            if (BlackboardComp->GetValueAsObject(
                TEXT("TargetActor")) == Actor)
            {
                BlackboardComp->ClearValue(TEXT("TargetActor"));

                UE_LOG(LogTemp, Log, TEXT("Ghost lost player!"));
            }
        }
        
    }

    else if (SenseID == HearingID)
    {
        if (!Stimulus.WasSuccessfullySensed())
        {
            return;
        }

        if (BlackboardComp->GetValueAsObject(
            TEXT("TargetActor")) != nullptr)
        {
            return;
        }

        BlackboardComp->SetValueAsVector(
            TEXT("LastKnownLocation"),
            Stimulus.StimulusLocation
        );

        BlackboardComp->SetValueAsBool(
            TEXT("HasLastKnownLocation"),
            true
        );
        UE_LOG(
    LogTemp,
    Warning,
    TEXT("INVESTIGATE DATA: HasLastKnownLocation=%s, Location=%s"),
    BlackboardComp->GetValueAsBool(TEXT("HasLastKnownLocation")) ? TEXT("TRUE") : TEXT("FALSE"),
    *Stimulus.StimulusLocation.ToString()
);

        UE_LOG(LogTemp, Log, TEXT("Ghost heard a noise!"));
    }
}

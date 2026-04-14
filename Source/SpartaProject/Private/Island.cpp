#include "Island.h"

AIsland::AIsland()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    
    StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
    StaticMeshComp->SetupAttachment(SceneRoot);
    
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/LearningKit_Games/Assets/Environment/Islands/SM_FloatingIsland_S.SM_FloatingIsland_S"));

    if (MeshAsset.Succeeded())
    {
        StaticMeshComp->SetStaticMesh(MeshAsset.Object);
    }
    
    RotationSpeed = 30.0f;
}

void AIsland::BeginPlay()
{
    Super::BeginPlay();
    
    StartLocation = GetActorLocation();
    
    MoveDirection = FVector(FMath::FRand(), FMath::FRand(), FMath::FRand()).GetSafeNormal();
    MoveSpeed = FMath::RandRange(0.5f, 2.0f);
    RotationSpeed = FMath::RandRange(-45.0f, 45.0f);
    RunningTime = FMath::RandRange(0.0f, 100.0f);
    
    GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &AIsland::UpdateMovement, 0.01f, true);
    
    GetWorldTimerManager().SetTimer(ResetTimerHandle, this, &AIsland::TriggerRandomEvent, 5.0f, true);
}

void AIsland::UpdateMovement()
{
    const float DeltaTime = 0.01f;
    RunningTime += DeltaTime;
    
    float SineValue = FMath::Sin(RunningTime * MoveSpeed);
    FVector NewLocation = StartLocation + (MoveDirection * SineValue * MaxRange);
    SetActorLocation(NewLocation);
    
    AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
}

void AIsland::TriggerRandomEvent()
{
    if (FMath::RandBool())
    {
        StartLocation += FVector(FMath::RandRange(-100, 100), FMath::RandRange(-100, 100), 0);
    }
    else
    {
        bool bIsHidden = IsHidden();
        SetActorHiddenInGame(!bIsHidden);
        SetActorEnableCollision(bIsHidden);
    }
}
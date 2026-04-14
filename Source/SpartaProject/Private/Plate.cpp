#include "Plate.h"

APlate::APlate()
{
 	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/LearningKit_Games/Assets/Environment/KitGround/SM_KitGround_Sidewalk.SM_KitGround_Sidewalk"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}
	
	PrimaryActorTick.bCanEverTick = true;
	LocationSpeedX = 0.0f;
	LocationSpeedY = 0.0f;
	LocationSpeedZ = 250.0f;
	RotationSpeed = 45.0f;
}

void APlate::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorScale3D(FVector(0.5f, 0.5f, 0.5f));
	
	StartLocation = GetActorLocation();
	
	LocationSpeedY = FMath::RandRange(0.0f, 50.0f);
	
	MoveSpeed = FMath::RandRange(0.5f, 2.0f);
	
	RotationSpeed = FMath::RandRange(-200.0f, 200.0f);
	
	RunningTime = FMath::RandRange(0.0f, 100.0f);
}

void APlate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RunningTime += DeltaTime;
	
	float SineValue = FMath::Sin(RunningTime * MoveSpeed);
	
	FVector NewLocation = StartLocation;
	
	NewLocation.Z += LocationSpeedZ * SineValue;
	
	SetActorLocation(NewLocation);
	
	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(RotationSpeed * DeltaTime, RotationSpeed * DeltaTime, RotationSpeed * DeltaTime));
	}
}


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Plate.generated.h"

UCLASS()
class SPARTAPROJECT_API APlate : public AActor
{
	GENERATED_BODY()
	
public:	
	APlate();

protected:
	USceneComponent* SceneRoot;
	UStaticMeshComponent* StaticMeshComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	FVector StartLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float RunningTime = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float MoveSpeed = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float LocationSpeedX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float LocationSpeedY;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float LocationSpeedZ;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plate|Properties")
	float RotationSpeed;
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};

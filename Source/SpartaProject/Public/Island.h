#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Island.generated.h"

UCLASS()
class SPARTAPROJECT_API AIsland : public AActor
{
	GENERATED_BODY()
    
public: 
	AIsland();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Properties")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Properties")
	UStaticMeshComponent* StaticMeshComp;
	
	FVector StartLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Properties")
	float RunningTime = 0.0f;
    
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Move")
	float MoveSpeed = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Move")
	float MaxRange = 200.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Move")
	FVector MoveDirection;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Island|Move")
	float RotationSpeed;
	
	FTimerHandle MoveTimerHandle;
	FTimerHandle ResetTimerHandle;

	void UpdateMovement();
	void TriggerRandomEvent();

	virtual void BeginPlay() override;
};
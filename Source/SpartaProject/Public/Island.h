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
	UPROPERTY(VisibleAnywhere)
	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* StaticMeshComp;
	
	FVector StartLocation;
	float RunningTime = 0.0f;
    
	UPROPERTY(EditAnywhere, Category="Island|Move")
	float MoveSpeed = 1.0f;
	UPROPERTY(EditAnywhere, Category="Island|Move")
	float MaxRange = 200.0f;

	FVector MoveDirection;
	float RotationSpeed;
	
	FTimerHandle MoveTimerHandle;
	FTimerHandle ResetTimerHandle;

	void UpdateMovement();
	void TriggerRandomEvent();

	virtual void BeginPlay() override;
};
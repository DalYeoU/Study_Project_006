// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class STUDY_PROJECT_006_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Factory|Components")
	class USceneComponent* RootScene;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Factory|Components")
	class UStaticMeshComponent* MeshComp;
	float RunningTime;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Factory|Settings")
	float MoveSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Factory|Settings")
	float MaxRange;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Factory|Settings")
	float RotationSpeed;
	
	FVector StartLocation;
	
	/// 도전 기능 헤더 선언
	
	FTimerHandle FlipFlopTimerHandle;
	
	UFUNCTION()
	void TogglePlatform();
	
	/// 기어가 천천히 사라지게 만들기 위한 도구
	UPROPERTY()
	class UMaterialInstanceDynamic* DynamicMaterial;
	
	float TargetOpacity = 1.0f;
	float CurrentOpacity = 1.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

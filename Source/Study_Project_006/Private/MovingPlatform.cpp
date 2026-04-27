// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	MeshComp->SetupAttachment(RootComponent);
	
	MoveSpeed = 100.0f;
	MaxRange = 500.0f;
	RotationSpeed = 100.0f;

}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	/// 현재 위치를 시작 위치로 기억하기
	StartLocation = GetActorLocation();
	
	/// [타이머 맞추기]
	GetWorld()->GetTimerManager().SetTimer(FlipFlopTimerHandle, this, &AMovingPlatform::TogglePlatform, 5.0f, true);
	
	/// 머티리얼 투명도 수치를 조절하기 위한 도구
	DynamicMaterial = MeshComp->CreateDynamicMaterialInstance(0);
	
}

void AMovingPlatform::TogglePlatform()
{
	TargetOpacity = (TargetOpacity > 0.5f) ? 0.0f : 1.0f;
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	/// 스르륵 사라지는 투명도 조절기
	CurrentOpacity = FMath::FInterpTo(CurrentOpacity, TargetOpacity, DeltaTime, 2.0f);
	
	if (DynamicMaterial)
	{
		DynamicMaterial->SetScalarParameterValue("Opacity", CurrentOpacity);
	}
	
	/// ----- 1. 부드러운 왕복 로직 (위치 이동) -----
	if (CurrentOpacity > 0.1f)
	{
		RunningTime += (DeltaTime * CurrentOpacity);
		float TimeValue = RunningTime * (MoveSpeed / 100.0f);
		float SineValue = FMath::Sin(TimeValue);
	
		FVector NewLocation = StartLocation + (GetActorForwardVector() * (SineValue * MaxRange));
		SetActorLocation(NewLocation);
	
		/// ----- 2. 기어의 회전을 추가함 (액터 회전) -----
		if (MeshComp)
		{
			FRotator NewRotation = FRotator(0.0f, RotationSpeed * DeltaTime * CurrentOpacity, 0.0f);
			MeshComp->AddLocalRotation(NewRotation);
		}
	}
	
	///			아래의 방법으로 하게 되니 액터 자체를 회전시키다보니 액터가 바라보는 방향도 틀어지게됨
	///			그래서 위의 방법으로 개선함
	// FRotator NewRotation = FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f);
	// AddActorLocalRotation(NewRotation);
	
	///			DotProduct(내적)을 활용한 코드
	///			시작점에서 얼마나 멀어져있는지를 읽어와서 왕복운동하게 만듬
	///			딱딱하게 움직이는 방식이라 폐기하고 가감속 적용한 버전으로 새롭게 구현함
	// FVector CurrentLocation = GetActorLocation();
	// FVector ForwardDir = GetActorForwardVector();
	//
	// CurrentLocation += (GetActorForwardVector() * MoveSpeed * DeltaTime);
	// SetActorLocation(CurrentLocation);
	//
	// FVector Offset = CurrentLocation - StartLocation;
	//
	// float CurrentDistance = FVector::DotProduct(Offset, ForwardDir);
 //    
	// if (CurrentDistance >= MaxRange && MoveSpeed > 0)
	// {
	// 	MoveSpeed *= -1.0f;
	// 	
	// 	SetActorLocation(StartLocation + (ForwardDir * MaxRange));
	// }
	// else if (CurrentDistance <= -MaxRange && MoveSpeed < 0)
	// {
	// 	MoveSpeed *= -1.0f;
	// 	
	// 	SetActorLocation(StartLocation + (ForwardDir * -MaxRange));
	// }
}


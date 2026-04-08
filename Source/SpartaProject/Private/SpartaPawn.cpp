// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaPawn.h"
#include "SpartaPlayerController.h"
#include "EnhancedInputcomponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

// Sets default values
ASpartaPawn::ASpartaPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->SetSimulatePhysics(false);
	
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMeshComp->SetupAttachment(RootComponent);
	SkeletalMeshComp->SetSimulatePhysics(false);


	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = false; //카메라 캐릭터에 고정
	

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	MoveSpeed = 300.0f;
	RotationSpeed = 90.0f;
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ASpartaPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpartaPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ASpartaPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ASpartaPlayerController* PlayerController = Cast<ASpartaPlayerController>(GetController()))
		{
			UE_LOG(LogTemp, Warning, TEXT("MoveAction: %s"),
				PlayerController->MoveAction ? *PlayerController->MoveAction->GetName() : TEXT("None"));
			if (PlayerController->MoveAction)
			{
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaPawn::Move
				);
			}

			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaPawn::Look
				);
			}
		}
	}

}

void ASpartaPawn::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	const FVector2D MoveInput = value.Get<FVector2D>();

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	FVector Forward = GetActorForwardVector()*MoveInput.X;
	FVector Right = GetActorRightVector()*MoveInput.Y;

	FVector Move = (Forward + Right) * MoveSpeed * DeltaTime;

	AddActorWorldOffset(Move, true);

}

void ASpartaPawn::Look(const FInputActionValue& value)
{

	FVector2D LookInput = value.Get<FVector2D>();

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	float RotationYaw = LookInput.X * RotationSpeed * DeltaTime;
	FRotator CurrentRotation = GetActorRotation();
	SetActorRotation(FRotator(CurrentRotation.Pitch, CurrentRotation.Yaw + RotationYaw, 0.f));

	float RotationPitch = LookInput.Y * RotationSpeed * DeltaTime;
	FRotator CurrentBoomRotation = SpringArmComp->GetRelativeRotation();
	float NewPitch = FMath::Clamp(CurrentBoomRotation.Pitch + RotationPitch, -80.f, 80.f); // pitch 범위 제한
	SpringArmComp->SetRelativeRotation(FRotator(NewPitch, CurrentBoomRotation.Yaw, 0.f));
}

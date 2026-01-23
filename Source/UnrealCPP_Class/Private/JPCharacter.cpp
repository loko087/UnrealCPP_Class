// Fill out your copyright notice in the Description page of Project Settings.


#include "JPCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "JPCharacter.h"

// Sets default values
AJPCharacter::AJPCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->SetupAttachment(RootComponent);

	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	CameraComp->SetupAttachment(SpringArmComp);

}

// Called when the game starts or when spawned
void AJPCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AJPCharacter::MoveForward(const FInputActionInstance& Instance)
{
	//This function exists in the characters!
	AddMovementInput(GetActorForwardVector(),Instance.GetValue().Get<FVector2d>().Y);
}

void AJPCharacter::Look(const FInputActionInstance& Instance)
{
	FVector2d value = Instance.GetValue().Get<FVector2d>(); 
	UE_LOG(LogTemp, Warning, TEXT("This is X value %f And this is Y value %f"),value.X,value.Y);
	
	
	AddControllerYawInput(Instance.GetValue().Get<FVector2D>().X);
	AddControllerPitchInput(Instance.GetValue().Get<FVector2D>().Y);
	
}

// Called every frame
void AJPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AJPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	const APlayerController* PC = GetController<APlayerController>();
	const ULocalPlayer* LP = PC->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

	subsystem->ClearAllMappings();

	subsystem->AddMappingContext(IMC_DefaultPlayer,0);


	UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	InputComp->BindAction(IA_Move,ETriggerEvent::Triggered,this, &AJPCharacter::MoveForward);
	//PlayerInputComponent->BindAxis("MoveForward",this,&AJPCharacter::MoveForward);
	InputComp->BindAction(IA_Look,ETriggerEvent::Triggered,this, &AJPCharacter::Look);
}


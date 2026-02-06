// Fill out your copyright notice in the Description page of Project Settings.


#include "JPCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DrawDebugHelpers.h"
#include "JPCharacter.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
AJPCharacter::AJPCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->bUsePawnControlRotation = true;
	SpringArmComp->SetupAttachment(RootComponent);

	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	CameraComp->SetupAttachment(SpringArmComp);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;

}

// Called when the game starts or when spawned
void AJPCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AJPCharacter::MoveForward(const FInputActionInstance& Instance)
{
	FRotator controlRot = GetControlRotation();
	controlRot.Pitch = 0.0f;
	controlRot.Roll = 0.0f;
	
	//This function exists in the characters!
	//AddMovementInput(GetActorForwardVector(),Instance.GetValue().Get<FVector2d>().Y);
	AddMovementInput(controlRot.Vector(),Instance.GetValue().Get<FVector2d>().Y);
	
	AddMovementInput(UKismetMathLibrary::GetRightVector(controlRot),Instance.GetValue().Get<FVector2D>().X);
}

void AJPCharacter::Look(const FInputActionInstance& Instance)
{
	FVector2d value = Instance.GetValue().Get<FVector2d>(); 
	UE_LOG(LogTemp, Warning, TEXT("This is X value %f And this is Y value %f"),value.X,value.Y);
	
	
	AddControllerYawInput(Instance.GetValue().Get<FVector2D>().X);
	AddControllerPitchInput(Instance.GetValue().Get<FVector2D>().Y);
	
}

void AJPCharacter::PrimaryAttack()
{
	//UE_LOG(LogTemp, Warning, TEXT("Primary Attack Invoked"));
	FVector HandLocation = GetMesh()->GetSocketLocation("Muzzle_01");
	FTransform SpawnTM = FTransform(GetControlRotation(),HandLocation);//GetActorLocation());
	FActorSpawnParameters  SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	GetWorld()->SpawnActor<AActor>(ProjectileClass,SpawnTM,SpawnParams);
}

// Called every frame
void AJPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// -- Rotation Visualization -- //
	const float DrawScale = 100.0f;
	const float Thickness = 5.0f;

	FVector LineStart = GetActorLocation();
	// Offset to the right of pawn
	LineStart += GetActorRightVector() * 100.0f;
	// Set line end in direction of the actor's forward
	FVector ActorDirection_LineEnd = LineStart + (GetActorForwardVector() * 100.0f);
	// Draw Actor's Direction
	DrawDebugDirectionalArrow(GetWorld(), LineStart, ActorDirection_LineEnd, DrawScale, FColor::Yellow, false, 0.0f, 0, Thickness);

	FVector ControllerDirection_LineEnd = LineStart + (GetControlRotation().Vector() * 100.0f);
	// Draw 'Controller' Rotation ('PlayerController' that 'possessed' this character)
	DrawDebugDirectionalArrow(GetWorld(), LineStart, ControllerDirection_LineEnd, DrawScale, FColor::Green, false, 0.0f, 0, Thickness);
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
	InputComp->BindAction(IA_PrimaryAttack,ETriggerEvent::Triggered,this,&AJPCharacter::PrimaryAttack);
	InputComp->BindAction(IA_Jump,ETriggerEvent::Triggered,this,&AJPCharacter::Jump);
}


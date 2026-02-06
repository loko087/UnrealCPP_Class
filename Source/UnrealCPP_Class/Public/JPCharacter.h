// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "JPCharacter.generated.h"

//This is a forward declaration, we do this when we are sure that we WILL find the class during the compilation process.
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class UNREALCPP_CLASS_API AJPCharacter : public ACharacter
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> ProjectileClass;

public:
	// Sets default values for this character's properties
	AJPCharacter();

protected:

	UPROPERTY(EditDefaultsOnly, Category="Actions")
	TObjectPtr<UInputMappingContext> IMC_DefaultPlayer;
	
	//TArray<TSubclassOf<URogueAction>> DefaultActions;
	
	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputAction> IA_PrimaryAttack;

	UPROPERTY(EditDefaultsOnly,Category="Input")
	TObjectPtr<UInputAction> IA_Jump;
	
	

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* CameraComp;
	
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArmComp;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void MoveForward(const FInputActionInstance&);
	void Look(const FInputActionInstance&);
	void PrimaryAttack();
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};

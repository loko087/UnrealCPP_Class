// Fill out your copyright notice in the Description page of Project Settings.


#include "AExplodingBarrel.h"

// Sets default values
AAExplodingBarrel::AAExplodingBarrel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("Mesh Component");
	MeshComp->SetupAttachment(RootComponent);
	
	RadialForceComp = CreateDefaultSubobject<URadialForceComponent>("Radial Force Component");
	RadialForceComp->SetupAttachment(MeshComp);

}

// Called when the game starts or when spawned
void AAExplodingBarrel::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAExplodingBarrel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


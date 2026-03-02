// Copyright SiJunyu


#include "Actor/MyEffactActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystem/MyAttributeSet.h"

AMyEffactActor::AMyEffactActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	SetRootComponent(StaticMesh);
	
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(RootComponent);
}

void AMyEffactActor::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	/** The Actor need impl IAbilitySystemInterface by override UAbilitySystemComponent* GetAbilitySystemComponent()
	*	and init in Actor::PossessedBy() && Actor::OnRep_PlayerState()			-For Player
	*	or init in Actor::beginPlay()											-For AI
	*/
	
	IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(OtherActor);
	if (ASCInterface)
	{
		const UMyAttributeSet* MyAttributeSet = Cast<UMyAttributeSet>(ASCInterface->GetAbilitySystemComponent()->GetAttributeSet(UMyAttributeSet::StaticClass()));
		if (MyAttributeSet)
		{
			// TODO: impl value change
			
			Destroy();
		}
	}
}

void AMyEffactActor::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}


void AMyEffactActor::BeginPlay()
{
	Super::BeginPlay();
	
	// DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_SixParams( FComponentBeginOverlapSignature, UPrimitiveComponent, OnComponentBeginOverlap, UPrimitiveComponent*, OverlappedComponent, AActor*, OtherActor, UPrimitiveComponent*, OtherComp, int32, OtherBodyIndex, bool, bFromSweep, const FHitResult &, SweepResult);

	Sphere->OnComponentBeginOverlap.AddDynamic(this,&AMyEffactActor::OnOverlap);
	Sphere->OnComponentEndOverlap.AddDynamic(this,&AMyEffactActor::EndOverlap);
}



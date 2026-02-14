// Fill out your copyright notice in the Description page of Project Settings.


#include "PlaytimeCounter.h"

#include "AchievementInfo.h"
#include "AchievementSubsystem.h"

// Sets default values
APlaytimeCounter::APlaytimeCounter()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APlaytimeCounter::BeginPlay()
{
	Super::BeginPlay();
	
	UGameInstance* GameInstance = GetGameInstance();
	AchievementSubsystem = GameInstance->GetSubsystem<UAchievementSubsystem>();
	
	FTimerHandle TimerHandle = FTimerHandle();
	GetWorld()->GetTimerManager().SetTimer(
	TimerHandle,
	this,
	&APlaytimeCounter::AddPlaytime,
	1,
	true,
	1
	);
	
}

void APlaytimeCounter::AddPlaytime()
{
	Count++;
	UpdateAchievements();
}

void APlaytimeCounter::UpdateAchievements()
{
	for (UAchievementInfo* AchievementInfo : AchievementsInfo)
	{
		if (AchievementSubsystem->IsUnlocked(AchievementInfo->ID))
		{
			continue;
		}
		
		AchievementSubsystem->AddProgress(AchievementInfo->ID, 1);
		break;
	}
}


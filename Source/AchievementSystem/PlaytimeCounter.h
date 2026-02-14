// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlaytimeCounter.generated.h"

class UAchievementInfo;
class UAchievementSubsystem;

UCLASS()
class ACHIEVEMENTSYSTEM_API APlaytimeCounter : public AActor
{
	GENERATED_BODY()
	
public:	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TArray<TObjectPtr<UAchievementInfo>> AchievementsInfo;
	
	// Sets default values for this actor's properties
	APlaytimeCounter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:	
	UAchievementSubsystem* AchievementSubsystem;
	
	int Count;
	void AddPlaytime();
	void UpdateAchievements();

};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EditorSubsystem.h"
#include "EditorAchievementSubsystem.generated.h"

class UAchievementSubsystem;

UCLASS()
class ACHIEVEMENTSYSTEM_API UEditorAchievementSubsystem : public UEditorSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void DisplayProgress(int ID) const;

	UFUNCTION(BlueprintCallable)
	void ForceUnlockAchievement(int ID) const;

	UFUNCTION(BlueprintCallable)
	void ResetAllAchievements() const;

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	
private:
	UAchievementSubsystem* GetAchievementSubsystem() const;
};
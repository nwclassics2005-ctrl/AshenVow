#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AshenRules.h"
#include "AshenVitalComponent.generated.h"

UENUM(BlueprintType)
enum class EAshenDeath : uint8 { None, Damage, FullMutation, LastBreath };

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAshenVitalsChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAshenDeathEvent, EAshenDeath, Cause);

// Blueprint bridge for the deterministic rules. Attach to a player pawn in a level.
UCLASS(ClassGroup=(AshenVow), meta=(BlueprintSpawnableComponent))
class ASHENVOW_API UAshenVitalComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UAshenVitalComponent();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="1")) float BaseHealth = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="1")) float Tolerance = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="0")) float HealFlat = 15.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="0")) float HealFraction = 0.35f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="0.01")) float HealExposure = 22.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="1")) float LastBreathDuration = 90.f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="0")) float LastBreathExtraHealthFraction = 0.4f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ashen|Balance", meta=(ClampMin="1")) float LastBreathDamageMultiplier = 1.25f;
    UPROPERTY(BlueprintAssignable, Category="Ashen") FAshenVitalsChanged OnVitalsChanged;
    UPROPERTY(BlueprintAssignable, Category="Ashen") FAshenDeathEvent OnDeath;

    UFUNCTION(BlueprintPure, Category="Ashen") float GetHealth() const;
    UFUNCTION(BlueprintPure, Category="Ashen") float GetMaxHealth() const;
    UFUNCTION(BlueprintPure, Category="Ashen") float GetMutationFraction() const;
    UFUNCTION(BlueprintPure, Category="Ashen") int32 GetMutationStage() const;
    UFUNCTION(BlueprintPure, Category="Ashen") bool IsAlive() const;
    UFUNCTION(BlueprintPure, Category="Ashen") bool IsLastBreathActive() const;
    UFUNCTION(BlueprintPure, Category="Ashen") float GetLastBreathSeconds() const;
    UFUNCTION(BlueprintPure, Category="Ashen") float GetOutgoingDamageMultiplier() const;
    UFUNCTION(BlueprintPure, Category="Ashen") EAshenDeath GetDeathCause() const;
    UFUNCTION(BlueprintPure, Category="Ashen") bool ShouldLeaveEcho() const;
    UFUNCTION(BlueprintPure, Category="Ashen") bool IsEmpoweredEcho() const;
    UFUNCTION(BlueprintCallable, Category="Ashen") bool CommitAshHeal(float ConcentrationMultiplier = 1.f);
    UFUNCTION(BlueprintCallable, Category="Ashen") bool StartLastBreath();
    UFUNCTION(BlueprintCallable, Category="Ashen") void ApplyIncomingDamage(float Damage);
    UFUNCTION(BlueprintCallable, Category="Ashen") void ApplyAmbientExposure(float Intensity, float MaskCoverage, float Seconds);
    UFUNCTION(BlueprintCallable, Category="Ashen") bool ApplySuppressant(float Amount);
    UFUNCTION(BlueprintCallable, Category="Ashen") bool RestAtGeyser();
    UFUNCTION(BlueprintCallable, Category="Ashen") void RespawnAtCheckpoint();

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
private:
    Ashen::VitalState State;
    void Publish(bool WasAlive);
};

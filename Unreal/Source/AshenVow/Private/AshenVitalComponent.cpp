#include "AshenVitalComponent.h"

UAshenVitalComponent::UAshenVitalComponent() { PrimaryComponentTick.bCanEverTick = true; }
void UAshenVitalComponent::BeginPlay()
{
    Super::BeginPlay();
    State = Ashen::VitalState({BaseHealth, Tolerance, HealFlat, HealFraction, HealExposure,
                               LastBreathDuration, LastBreathExtraHealthFraction, LastBreathDamageMultiplier});
    OnVitalsChanged.Broadcast();
}
void UAshenVitalComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (State.LastBreath()) { State.Advance(DeltaTime); Publish(true); }
}
float UAshenVitalComponent::GetHealth() const { return static_cast<float>(State.HP()); }
float UAshenVitalComponent::GetMaxHealth() const { return static_cast<float>(State.MaxHP()); }
float UAshenVitalComponent::GetMutationFraction() const { return static_cast<float>(State.MutationFraction()); }
int32 UAshenVitalComponent::GetMutationStage() const { return State.Stage(); }
bool UAshenVitalComponent::IsAlive() const { return State.Alive(); }
bool UAshenVitalComponent::IsLastBreathActive() const { return State.LastBreath(); }
float UAshenVitalComponent::GetLastBreathSeconds() const { return static_cast<float>(State.TimeLeft()); }
float UAshenVitalComponent::GetOutgoingDamageMultiplier() const { return static_cast<float>(State.DamageMultiplier()); }
EAshenDeath UAshenVitalComponent::GetDeathCause() const
{
    switch (State.Death()) {
        case Ashen::DeathCause::Damage: return EAshenDeath::Damage;
        case Ashen::DeathCause::FullMutation: return EAshenDeath::FullMutation;
        case Ashen::DeathCause::LastBreath: return EAshenDeath::LastBreath;
        default: return EAshenDeath::None;
    }
}
bool UAshenVitalComponent::ShouldLeaveEcho() const { return State.LeavesEcho(); }
bool UAshenVitalComponent::IsEmpoweredEcho() const { return State.EmpoweredEcho(); }
void UAshenVitalComponent::Publish(bool WasAlive)
{
    if (WasAlive && !State.Alive()) OnDeath.Broadcast(GetDeathCause());
    OnVitalsChanged.Broadcast();
}
bool UAshenVitalComponent::CommitAshHeal(float ConcentrationMultiplier)
{ const bool Changed = State.Heal(ConcentrationMultiplier); if (Changed) Publish(true); return Changed; }
bool UAshenVitalComponent::StartLastBreath()
{ const bool Changed = State.BeginLastBreath(); if (Changed) Publish(true); return Changed; }
void UAshenVitalComponent::ApplyIncomingDamage(float Damage)
{ const bool WasAlive = State.Alive(); State.TakeDamage(Damage); if (WasAlive) Publish(WasAlive); }
void UAshenVitalComponent::ApplyAmbientExposure(float Intensity, float MaskCoverage, float Seconds)
{ const bool WasAlive = State.Alive(); State.Expose(Intensity, MaskCoverage, Seconds); if (WasAlive) Publish(WasAlive); }
bool UAshenVitalComponent::ApplySuppressant(float Amount)
{ const bool Changed = State.Suppress(Amount); if (Changed) Publish(true); return Changed; }
bool UAshenVitalComponent::RestAtGeyser()
{ const bool Changed = State.Rest(); if (Changed) Publish(true); return Changed; }
void UAshenVitalComponent::RespawnAtCheckpoint()
{ if (!State.Alive()) { State.Respawn(); Publish(false); } }

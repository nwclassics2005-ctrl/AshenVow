#pragma once
#include <algorithm>
#include <cmath>

namespace Ashen
{
enum class DeathCause { None, Damage, FullMutation, LastBreath };

struct Balance {
    double BaseHealth = 100.0;
    double Tolerance = 100.0;
    double HealFlat = 15.0;
    double HealFraction = 0.35;
    double HealExposure = 22.0;
    double LastBreathSeconds = 90.0;
    double LastBreathExtraHealthFraction = 0.40;
    double LastBreathDamageMultiplier = 1.25;
};

// Pure, deterministic domain rules: no Unreal dependency; safe to test headlessly.
// All values are provisional and should be replaced with play-tested balance data.
class VitalState {
public:
    explicit VitalState(Balance In = {}) : B(Normalize(In)), Health(B.BaseHealth) {}
    double HP() const { return Health; }
    double MaxHP() const { return B.BaseHealth * (Overclocked ? 1.0 + B.LastBreathExtraHealthFraction : 1.0); }
    double Mutation() const { return Burden; }
    double MutationFraction() const { return Burden / B.Tolerance; }
    int Stage() const {
        const double F = MutationFraction();
        return F >= 0.75 ? 3 : F >= 0.5 ? 2 : F >= 0.25 ? 1 : 0;
    }
    bool Alive() const { return Cause == DeathCause::None; }
    bool LastBreath() const { return Overclocked && Alive(); }
    double TimeLeft() const { return LastBreath() ? Remaining : 0.0; }
    double DamageMultiplier() const { return LastBreath() ? B.LastBreathDamageMultiplier : 1.0; }
    DeathCause Death() const { return Cause; }
    bool LeavesEcho() const { return Cause == DeathCause::FullMutation || Cause == DeathCause::LastBreath; }
    bool EmpoweredEcho() const { return Cause == DeathCause::LastBreath; }

    // Called at the animation's uninterrupted heal event, never on button press.
    bool Heal(double concentrationMultiplier = 1.0) {
        if (!Alive() || Overclocked || Health >= MaxHP()) return false;
        const double Cost = B.HealExposure * std::max(1.0, Positive(concentrationMultiplier));
        // Refuse unsafe regular healing; Last Breath requires a separate deliberate input.
        if (Burden + Cost >= B.Tolerance) return false;
        Burden += Cost;
        Health = std::min(MaxHP(), Health + B.HealFlat + MaxHP() * B.HealFraction);
        return true;
    }
    bool BeginLastBreath() {
        if (!Alive() || Overclocked) return false;
        Overclocked = true;
        Remaining = B.LastBreathSeconds;
        Burden = B.Tolerance;
        // Fill only the added temporary health, not missing ordinary health.
        Health = std::min(MaxHP(), Health + B.BaseHealth * B.LastBreathExtraHealthFraction);
        return true;
    }
    void TakeDamage(double Amount) {
        if (!Alive()) return;
        Health = std::max(0.0, Health - Positive(Amount));
        if (Health <= 0.0) Die(Overclocked ? DeathCause::LastBreath : DeathCause::Damage);
    }
    void Expose(double Ambient, double MaskCoverage, double Seconds) {
        if (!Alive() || Overclocked) return;
        // Equal/better coverage blocks ALL passive mutation.
        Burden = std::min(B.Tolerance, Burden + std::max(0.0, Positive(Ambient) - Positive(MaskCoverage)) * Positive(Seconds));
        if (Burden >= B.Tolerance) Die(DeathCause::FullMutation);
    }
    bool Suppress(double Amount) {
        if (!Alive() || Overclocked || Burden <= 0 || Positive(Amount) <= 0) return false;
        Burden = std::max(0.0, Burden - Positive(Amount));
        return true;
    }
    void Advance(double Seconds) {
        if (!LastBreath()) return;
        Remaining = std::max(0.0, Remaining - Positive(Seconds));
        if (Remaining <= 0.0) Die(DeathCause::LastBreath);
    }
    bool Rest() {
        if (!Alive()) return false;
        Reset();
        return true;
    }
    void Respawn() { if (!Alive()) Reset(); }

private:
    Balance B;
    double Health;
    double Burden = 0;
    double Remaining = 0;
    bool Overclocked = false;
    DeathCause Cause = DeathCause::None;
    static double Positive(double V) { return std::isfinite(V) ? std::max(0.0, V) : 0.0; }
    static Balance Normalize(Balance V) {
        V.BaseHealth = std::max(1.0, Positive(V.BaseHealth));
        V.Tolerance = std::max(1.0, Positive(V.Tolerance));
        V.HealFlat = Positive(V.HealFlat);
        V.HealFraction = Positive(V.HealFraction);
        V.HealExposure = std::max(0.01, Positive(V.HealExposure));
        V.LastBreathSeconds = std::max(1.0, Positive(V.LastBreathSeconds));
        V.LastBreathExtraHealthFraction = Positive(V.LastBreathExtraHealthFraction);
        V.LastBreathDamageMultiplier = std::max(1.0, Positive(V.LastBreathDamageMultiplier));
        return V;
    }
    void Die(DeathCause Why) { Cause = Why; Health = 0.0; Remaining = 0.0; }
    void Reset() { Overclocked = false; Remaining = 0.0; Burden = 0.0; Cause = DeathCause::None; Health = B.BaseHealth; }
};
}

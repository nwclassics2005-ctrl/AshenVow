#pragma once
#include <array>
#include <cstdint>
#include <limits>
#include "AshenRules.h"

namespace Ashen
{
enum class Hub : std::size_t { Concord, Adapted, Physicians, Isolationists, Count };
enum class RecoveryType { None, Marker, Echo };
struct Recovery {
    RecoveryType Type = RecoveryType::None;
    std::uint64_t Token = 0;
    std::uint64_t Amount = 0;
};
struct EchoRecord { std::uint64_t Token = 0; bool Empowered = false; };

// One carried balance, four independent faction vaults, one claimable death loss,
// and at most one active Echo. World actors will persist the token + gear snapshot.
class RemnantLedger {
public:
    std::uint64_t Carried() const { return Pocket; }
    Hub CurrentHub() const { return Home; }
    std::uint64_t HubStored() const { return Vaults[Index(Home)]; }
    Recovery PendingRecovery() const { return Lost; }
    EchoRecord ActiveEcho() const { return Echo; }
    bool JoinHub(Hub Next) {
        if (Index(Next) >= Vaults.size()) return false;
        Home = Next; // balances never transfer; former vault remains at its own faction
        return true;
    }
    bool Earn(std::uint64_t Amount) { return Add(Pocket, Amount); }
    // Call only from a rested geyser interaction or current hub service.
    bool BankAtGeyser(std::uint64_t Amount) { return Transfer(Pocket, Vaults[Index(Home)], Amount); }
    bool WithdrawAtHub(std::uint64_t Amount) { return Transfer(Vaults[Index(Home)], Pocket, Amount); }
    bool SpendStoredAtHub(std::uint64_t Amount) { return Subtract(Vaults[Index(Home)], Amount); }
    bool SpendCarried(std::uint64_t Amount) { return Subtract(Pocket, Amount); }

    Recovery RecordDeath(DeathCause Cause) {
        if (Cause == DeathCause::None) return Lost;
        const bool Mutation = Cause == DeathCause::FullMutation || Cause == DeathCause::LastBreath;
        const auto Token = ++Sequence;
        Lost = {Mutation ? RecoveryType::Echo : RecoveryType::Marker, Token, Pocket};
        Pocket = 0;
        if (Mutation) Echo = {Token, Cause == DeathCause::LastBreath};
        return Lost;
    }
    bool RecoverMarker(std::uint64_t Token) {
        if (Lost.Type != RecoveryType::Marker || Lost.Token != Token || !Add(Pocket, Lost.Amount)) return false;
        Lost = {}; return true;
    }
    bool DefeatEcho(std::uint64_t Token) {
        if (Echo.Token == 0 || Echo.Token != Token) return false;
        // Ordinary death after a mutation death erases the old claim but not the old Echo.
        if (Lost.Type == RecoveryType::Echo && Lost.Token == Token) {
            if (!Add(Pocket, Lost.Amount)) return false;
            Lost = {};
        }
        Echo = {};
        return true;
    }

private:
    Hub Home = Hub::Concord;
    std::array<std::uint64_t, static_cast<std::size_t>(Hub::Count)> Vaults{};
    std::uint64_t Pocket = 0;
    std::uint64_t Sequence = 0;
    Recovery Lost{};
    EchoRecord Echo{};
    static std::size_t Index(Hub H) { return static_cast<std::size_t>(H); }
    static bool Add(std::uint64_t& Value, std::uint64_t Amount) {
        if (Amount > std::numeric_limits<std::uint64_t>::max() - Value) return false;
        Value += Amount; return true;
    }
    static bool Subtract(std::uint64_t& Value, std::uint64_t Amount) {
        if (Amount > Value) return false;
        Value -= Amount; return true;
    }
    static bool Transfer(std::uint64_t& From, std::uint64_t& To, std::uint64_t Amount) {
        if (Amount > From || !Add(To, Amount)) return false;
        From -= Amount; return true;
    }
};
}

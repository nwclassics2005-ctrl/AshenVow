#include "AshenRules.h"
#include "AshenRemnants.h"
#include <cassert>
#include <iostream>
#include <limits>
using namespace Ashen;
int main() {
    VitalState S;
    assert(S.HP() == 100 && S.Stage() == 0);
    S.Expose(5,5,40); assert(S.Mutation() == 0);
    S.Expose(5,6,40); assert(S.Mutation() == 0);
    S.TakeDamage(60); assert(S.Heal() && S.HP() == 90 && S.Mutation() == 22);
    S.Expose(4,3,3); assert(S.Stage() == 1);
    S.Expose(6,1,5); assert(S.Stage() == 2);
    S.Expose(6,1,5); assert(S.Stage() == 3);
    S.Expose(3,1,2); assert(!S.Heal() && S.Alive());
    assert(S.Suppress(40) && S.Stage() == 1);
    assert(S.Rest() && S.HP() == 100 && S.Mutation() == 0);
    S.TakeDamage(60);
    assert(S.BeginLastBreath() && S.HP() == 80 && S.MaxHP() == 140);
    assert(S.DamageMultiplier() == 1.25 && S.TimeLeft() == 90);
    assert(!S.Heal() && !S.Suppress(100) && !S.BeginLastBreath());
    S.Advance(89.9); assert(S.Alive() && S.LastBreath());
    assert(S.Rest() && !S.LastBreath() && S.MaxHP() == 100);
    assert(S.BeginLastBreath()); S.Advance(90);
    assert(!S.Alive() && S.Death() == DeathCause::LastBreath && S.EmpoweredEcho());
    assert(!S.Rest()); S.Respawn(); assert(S.Alive() && !S.LeavesEcho());
    S.Expose(101,1,1); assert(!S.Alive() && S.LeavesEcho() && !S.EmpoweredEcho());
    S.Respawn(); S.TakeDamage(100);
    assert(S.Death() == DeathCause::Damage && !S.LeavesEcho());
    S.Respawn(); S.BeginLastBreath(); S.TakeDamage(500);
    assert(S.EmpoweredEcho()); S.Respawn();
    S.TakeDamage(-100); S.Expose(100,-1,-100); S.Advance(-10);
    S.TakeDamage(std::numeric_limits<double>::quiet_NaN()); assert(S.HP() == 100 && S.Mutation() == 0);
    assert(!S.Heal()); S.TakeDamage(10); assert(S.Heal(2) && S.Mutation() == 44);
    S.TakeDamage(15); S.Respawn(); assert(S.HP() == 85);
    S.TakeDamage(20); assert(S.Heal(0) && S.Mutation() == 66);
    RemnantLedger L;
    assert(L.Earn(1000) && L.BankAtGeyser(600) && L.Carried() == 400 && L.HubStored() == 600);
    assert(!L.BankAtGeyser(401) && !L.SpendCarried(500));
    assert(L.JoinHub(Hub::Adapted) && L.Carried() == 400 && L.HubStored() == 0);
    assert(!L.WithdrawAtHub(1) && L.BankAtGeyser(100));
    assert(L.JoinHub(Hub::Concord) && L.HubStored() == 600 && L.Carried() == 300);
    assert(L.SpendStoredAtHub(100) && L.WithdrawAtHub(100) && L.HubStored() == 400);
    auto First = L.RecordDeath(DeathCause::FullMutation);
    assert(First.Amount == 400 && L.Carried() == 0 && L.ActiveEcho().Token == First.Token);
    assert(!L.RecoverMarker(First.Token));
    assert(L.Earn(50));
    auto Second = L.RecordDeath(DeathCause::Damage);
    assert(Second.Amount == 50 && L.DefeatEcho(First.Token) && L.Carried() == 0);
    assert(L.RecoverMarker(Second.Token) && L.Carried() == 50 && !L.RecoverMarker(Second.Token));
    auto Third = L.RecordDeath(DeathCause::LastBreath);
    assert(L.ActiveEcho().Empowered && L.Earn(20));
    auto Fourth = L.RecordDeath(DeathCause::FullMutation);
    assert(!L.DefeatEcho(Third.Token) && L.DefeatEcho(Fourth.Token) && L.Carried() == 20);
    assert(L.HubStored() == 400 && !L.JoinHub(Hub::Count));
    std::cout << "Vitality, mutation, Last Breath, Remnants and Echo ledger assertions passed.\n";
}

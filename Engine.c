#include "Engine.h"
#include "Values.h"
#include "stddef.h"

#define MATCH_RED "red"
#define MATCH_BLUE "blue"

typedef enum {
  NONE = 0,
  BONUS  = 1,
  GRAV = 2
} EndLocation_t;

u32 cmp(size_t maxLen, const s8 *cc, const s8 *bb) {
  s8 *c = (s8*)cc;
  s8 *b = (s8*)bb;
  size_t i = 0;
  while(*c  && *b) {
    if(i++ == maxLen) {
      return -1; // overflow unsigned to 255
    }
    if(*c != *b) break;
    c++;
    b++;
  }
  return (u32)(*c - *b);
}

u64 Engine_Calculate_Helper_CalculateNodes(struct TransmissionNodeData_t data) {
  u64 total = 0;
  total += (data.bonusLocation * 3) * 2;
  total += data.unstacked;
  total += data.stacked * 3;
  return total;
}

u64 Engine_Calcule_Helper_CalculateOrb(struct PowerOrbData_t data) {
  u64 total = 0;
  total += data.unstacked;
  total += data.stacked * 3;
  return total;
}

// formatted for readibilty
u64 Engine_Calculate_Auton(struct AutoPhaseData_t data) {
  u64 total = 0; 
  if(data.leave) total += VALUES_LEAVE;
  total += Engine_Calcule_Helper_CalculateOrb(data.powerOrb);
  total += data.stabilizerCrate.unstacked;
  total += data.stabilizerCrate.stacked * 3;
  total += Engine_Calculate_Helper_CalculateNodes(data.red);
  total += Engine_Calculate_Helper_CalculateNodes(data.blue);
  return total;
}

u64 Engine_CalculateTele(struct TelePhaseData_t data) {
  u64 total = 0;
  total += data.stabilizerCrate.stacked * 3;
  total += data.stabilizerCrate.unstacked;
  
  total += Engine_Calculate_Helper_CalculateNodes(data.red);
  total += Engine_Calculate_Helper_CalculateNodes(data.blue);
  total += Engine_Calcule_Helper_CalculateOrb(data.powerOrb);
  
  return total;
}

u64 Engine_CaluclateEndgame(struct EndgamePhaseData_t data) {
  if(data.docked) return 5;
  if(data.semiDocked) return 2;
  return 0;
}

u64 Engine_Calculate(struct OrbitalReactData_t data) {
  return Engine_Calculate_Auton(data.autoPhase) + Engine_CalculateTele(data.telePhase) + Engine_CaluclateEndgame(data.endgame);
}

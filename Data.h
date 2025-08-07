#ifndef DATA_H
#define DATA_H

#include "bitdefs.h"

struct StackedData_t {
  u64 scored;
  u64 unscored;
  u8 bonusLocation;
};

struct PowerOrbData_t {
  s32 stacked;
  s32 unstacked;
};

struct TransmissionNodeData_t {
  u64 stacked;
  u64 unstacked;
  s8 bonusLocation;
};

struct AutoPhaseData_t {
  u8 leave;
  struct TransmissionNodeData_t red;
  struct TransmissionNodeData_t blue;
  struct PowerOrbData_t powerOrb;
  struct PowerOrbData_t stabilizerCrate;
  struct StackedData_t stack;
};

struct TelePhaseData_t {
  struct TransmissionNodeData_t red;
  struct TransmissionNodeData_t blue;
  struct PowerOrbData_t powerOrb;
  struct PowerOrbData_t stabilizerCrate;
  struct StackedData_t stack;
};

struct EndgamePhaseData_t {
  bool docked;
  bool semiDocked;
};

struct OrbitalReactData_t {
  s8 team[1024];
  struct AutoPhaseData_t autoPhase;
  struct TelePhaseData_t telePhase;
  struct EndgamePhaseData_t endgame;
};

#endif

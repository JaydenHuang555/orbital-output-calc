#include "Data.h"
#include "string.h"
#include <stdlib.h>
#include <stdbool.h>
#include "cjson/cJSON.h"

int ParseOrbital_TransmissionNodeChildToObj(cJSON *obj, struct TransmissionNodeData_t *outputData) {
  cJSON *bonusLocation = cJSON_GetObjectItem(obj, "bonus location");
  if(!bonusLocation) {
    return 3;
  }

  cJSON *stacked = cJSON_GetObjectItem(obj, "stacked");
  cJSON *unstacked = cJSON_GetObjectItem(obj, "unstacked");

  if(!stacked || !unstacked) {
    return 2;
  }

  if(cJSON_IsNumber(bonusLocation)) {
    outputData->bonusLocation = bonusLocation->valueint;
  }

  if(cJSON_IsNumber(stacked)) {
    outputData->stacked = stacked->valueint;
  }

  if(cJSON_IsNumber(unstacked)) {
    outputData->unstacked = unstacked->valueint;
  }

  return 0;
}

s32 ParseOrbitalJson_PowerOrbToObj(cJSON *obj, struct PowerOrbData_t *outputData) {
  cJSON *stacked, *unstacked;
  if(!(stacked = cJSON_GetObjectItem(obj, "stacked"))) {
    return 1;
  }
  if(!(unstacked = cJSON_GetObjectItem(obj, "unstacked"))) {
    return 2;
  }
  if(cJSON_IsNumber(stacked)) {
    outputData->stacked = stacked->valueint;
  }
  if(cJSON_IsNumber(unstacked)) {
    outputData->unstacked = unstacked->valueint;
  }
  return 0;
}

struct AutoPhaseData_t ParseOrbitalJson_Auton(cJSON *obj) {
  struct AutoPhaseData_t outputData = {0};
  cJSON *transmitNode = cJSON_GetObjectItem(obj, "transmission node");
  cJSON *red = cJSON_GetObjectItem(transmitNode, "red"), 
  *blue = cJSON_GetObjectItem(transmitNode, "blue");
  ParseOrbital_TransmissionNodeChildToObj(blue, &outputData.blue);
  ParseOrbital_TransmissionNodeChildToObj(red, &outputData.red);
  cJSON *powerOrb = cJSON_GetObjectItem(obj, "power orb");
  ParseOrbitalJson_PowerOrbToObj(powerOrb, &(outputData.powerOrb));
  cJSON *crate = cJSON_GetObjectItem(obj, "stablizer crate");
  ParseOrbitalJson_PowerOrbToObj(crate, &outputData.stabilizerCrate);
  return outputData;
}

struct TelePhaseData_t ParseOrbitalJson_Tele(cJSON *obj) {
  struct TelePhaseData_t outputData = {0};
  cJSON *transmissionNode = cJSON_GetObjectItem(obj, "transmission node");
  cJSON *red = cJSON_GetObjectItem(transmissionNode, "red");
  cJSON *blue = cJSON_GetObjectItem(transmissionNode, "blue");
  ParseOrbital_TransmissionNodeChildToObj(red, &outputData.red);
  ParseOrbital_TransmissionNodeChildToObj(blue, &outputData.blue);
  cJSON *powerOrb = cJSON_GetObjectItem(obj, "power orb");
  ParseOrbitalJson_PowerOrbToObj(powerOrb, &outputData.powerOrb);
  cJSON *stabilzerCrate = cJSON_GetObjectItem(obj, "stablizer crate");
  ParseOrbitalJson_PowerOrbToObj(stabilzerCrate, &outputData.stabilizerCrate);
  return outputData;
}

struct EndgamePhaseData_t ParseOrbitalJson_Endgame(cJSON *obj) {
  struct EndgamePhaseData_t outputData = {0};
  cJSON *docked = cJSON_GetObjectItem(obj, "docked");
  cJSON *semiDocked = cJSON_GetObjectItem(obj, "semidocked");
  if(cJSON_IsBool(docked)) {
    outputData.docked = docked->valueint;
  }
  if(cJSON_IsBool(semiDocked)) {
    outputData.semiDocked = semiDocked->valueint;
  }
  return outputData;
}

struct OrbitalReactData_t ParseOrbitalJson(const char *contents) {
  struct OrbitalReactData_t outputData = {0};
  cJSON *root = cJSON_Parse(contents);
  if (!root) return outputData;

  // Team
  cJSON *team = cJSON_GetObjectItem(root, "team");
  if (team && cJSON_IsString(team)) {
    strcpy(outputData.team, team->valuestring);
  }

  // Auto phase
  cJSON *auto_obj = cJSON_GetObjectItem(root, "auto");
  if(auto_obj) {
    outputData.autoPhase = ParseOrbitalJson_Auton(auto_obj);  
  }

  cJSON *tele = cJSON_GetObjectItem(root, "tele");
  if(tele) {
    outputData.telePhase = ParseOrbitalJson_Tele(tele);
  }

  cJSON *end = cJSON_GetObjectItem(root, "endgame");
  if(end) {
    outputData.endgame = ParseOrbitalJson_Endgame(end);
  }

  cJSON_Delete(root);
  return outputData;
}

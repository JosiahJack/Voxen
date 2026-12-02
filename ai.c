// ai.c - NPC logic
#include "common.h"
u16 npcCountInWorldPerType[NUM_AI_TYPES],AddLightSimple(V3,Color3,float,float,u16); void TextureSequenceStart(u16,u8),GrenadeInit(u16);    bool PositionVisibleFromPlayerCell(float,float),XZPairInBounds(u16,u16),IsLiveGrenade(u16),PSysHasParentEmitter(u16);    Quaternion quat_normalize(Quaternion);    float GetDamageTakeAmount(DamageData*);
const NPCTable npcTable[NUM_AI_TYPES] = { // Name, attacks[3] (type,damage,range,speed,timeToActual,timeBetween,waitMin,waitMax,waitChance,projectileSpeed,hasLaser,projectilePrefab), moveType,type, health,healthCyb,def,yawSpeed,fov,fovStartMovement,distSeeBhnd,sightRange,walkSpeed,runSpeed,attack3Force,attack3Radius,tToPain,tBtwPain,tTillDead,tToChangeEnemy,tIdleSFXMin,tIdleSFXMax,huntTime,flightHt,hearingRange,timeForTranq, explodeOnAttack3,flightHtIsPerc,hops
    /* 0*/{"AUTOBOMB",{{0,0,0,0,0,0,0.5f,1,0.1f,0,0,0},{0,0,0,0,0,0,1,3,0.5f,0,0,0},{1,200,2.4f,0,0,0,0,0,0,0,0,0}},1,2,50,0,1,300,180,55,3.84f,50,2.5f,2.5f,100,6,0,0,0.1f,3,5,12,20,0,10,3,1,0,0},
    /* 1*/{"CYBORG ASSASSIN",{{0,30,3.3f,0,0,0.91f,0.5f,1,0.1f,0,0,0},{5,50,10,0,0.25f,0.91f,1,2,0.5f,0,0,0},{8,35,20,0,0.2f,1.58f,1,2,0.5f,3,0,489}},1,3,65,0,4,180,180,15,3.2f,50,2,2,0,0,0.45f,5,2.083f,3,5,12,60,0,10,3,0,0,0},
    /* 2*/{"AVIAN MUTANT",{{1,40,3.3f,3.5f,0.1f,1,0.5f,1,0.1f,0,0,0},{0,40,10,0,0,0,0,0,0,0,0,0},{0,0,20,0,0,0,0,0,0,0,0,0}},2,1,125,0,2,180,180,15,5.12f,50,2,2,0,0,2,5,1,3,5,12,60,0.65f,10,3,0,1,0},
    /* 3*/{"EXEC-BOT",{{0,30,3.3f,0,0,0,0,0,0,0,0,0},{5,35,10,0,0.2f,1.5f,0.97f,2,0.3f,0,0,0},{0,0,20,0,0,0,0,0,0,0,0,0}},1,2,225,0,2,200,180,30,4.12f,50,1.5f,1.5f,0,0,0.45f,7,0.15f,3,5,12,180,0,10,3,0,0,0},
    /* 4*/{"CYBORG DRONE",{{0,20,3.3f,0,0,0,0,0,0,0,0,0},{5,20,25,0,0.1f,1,1,2,0.5f,0,0,0},{0,20,50,0,0,0,0,0,0,0,0,0}},1,3,60,0,2,65,180,15,3.2f,50,1.6f,2.2f,0,0,0.542f,15,0.958f,3,20,45,60,0,10,3,0,0,0},
    /* 5*/{"CORTEX REAVER",{{0,80,3.3f,0,0,0,0,0,0,0,0,0},{5,325,20,0,0.35244f,1,0.2f,1,0.5f,0,0,0},{8,125,30,0,0.324f,1,8,15,1,10,0,372}},1,2,580,0,2,180,180,15,3.84f,50,2,2,0,0,0.583f,5,0.333f,3,15,30,600,0,10,3,0,0,0},
    /* 6*/{"CYBORG WARRIOR",{{0,35,3.3f,0,0,0,0,0,0,0,0,0},{5,35,20,0,0.339f,0.83f,1,2,0.5f,0,0,0},{8,150,20,0,0.201f,0.542f,10,20,1,10,0,370}},1,3,120,0,4,180,180,15,3.2f,50,2.4f,2.4f,0,0,0.5f,5,2.2f,3,15,30,180,0,10,3,0,0,0},
    /* 7*/{"CYBORG ENFORCER",{{1,60,3.3f,2.8f,0.23471f,0.958f,0.1f,0.3f,0.1f,0,0,0},{5,60,15,0,0.393738f,0.958f,0.1f,0.5f,0.5f,0,0,0},{8,80,30,0.3f,0.313266f,0.958f,10,25,1,10,0,387}},1,4,285,0,5,180,180,15,3.2f,50,2.8f,2.8f,0,0,2,5,1.5f,5,15,30,600,0,10,3,0,0,0},
    /* 8*/{"CYBORG ELITE GUARD",{{1,70,3.3f,1.5f,0.5f,0.733f,0.05f,0.2f,0.1f,0,0,0},{8,75,10,0,0.2653f,0.7f,0.5f,2,0.8f,2,1,490},{5,0,50,0,0.117045f,0.867f,2,3,0.5f,0,0,0}},1,4,380,0,6,180,180,15,3.2f,50,3,3,0,0,0.4665f,5,1.5f,5,15,30,600,0,15,3,0,0,0},
    /* 9*/{"CYBORG OF EDWARD DIEGO",{{1,80,3.3f,0,0.28f,1.4f,0.5f,1,0.1f,0,0,0},{8,95,40,0,0.363188f,0.833f,1,2,0.5f,2.5f,0,490},{0,0,50,0,0.2f,3,1,2,0.5f,0,0,0}},1,4,900,0,6,180,180,15,3.2f,50,2.8f,2.8f,0,0,0,0,0,5,15,30,600,0,15,3,0,0,0},
    /*10*/{"SECURITY-1 ROBOT",{{0,35,3.3f,1.5f,0.5f,1.2f,0.5f,1,0.1f,0,0,0},{5,35,10,0,0.1f,1.5f,1,2,0.5f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},2,2,170,0,4,180,180,15,4.12f,50,2.5f,2.5f,0,0,2,5,0.05f,3,5,12,600,1.28f,10,3,0,0,0},
    /*11*/{"SECURITY-2 ROBOT",{{0,65,3.3f,1.5f,0.5f,1.2f,0.5f,1,0.1f,0,0,0},{5,65,5,0,0.39f,1,3,3.5f,1,0,0,0},{5,15,35,0,0.1f,1.5f,2.5f,3.5f,1,0,0,0}},1,2,300,0,5,180,180,25,4.12f,50,1.5f,1.5f,0,0,0.75f,5,0.25f,3,5,12,600,0,10,3,0,0,0},
    /*12*/{"MAINTENANCE ROBOT",{{1,25,3.3f,0.02f,3,2,0.5f,1,0.1f,0,0,0},{0,25,3.3f,0.02f,0.7f,1.3f,1,2,0.3f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,2,75,0,3,180,180,15,3.84f,50,2.2f,2.6f,0,0,0,0,1.6f,3,5,12,180,0,10,3,0,0,0},
    /*13*/{"MUTANT CYBORG",{{1,35,2,0,0.265f,0.625f,0.5f,1,0.1f,0,0,0},{8,75,30,0,0.285f,0.75f,1,2,0.5f,2.8f,0,491},{0,50,49,0,0.2f,3,1,2,0.5f,0,0,0}},1,5,340,0,6,180,180,15,3.2f,50,1.5f,1.5f,0,0,0.583f,3.5f,3.41f,3,5,12,180,0,10,3,0,0,0},
    /*14*/{"HOPPER",{{0,35,0,0,0.5f,0.5f,0.5f,1,0.1f,0,0,0},{5,35,17.92f,0,0.1f,0.5f,0.5f,1,0.5f,0,1,0},{0,0,17.92f,0,0.5f,0.5f,1,2,0.5f,0,0,0}},1,2,150,0,4,180,160,15,3.84f,50,7,7,0,0,0.708f,5,0,3,5,12,180,0,10,3,0,0,1},
    /*15*/{"HUMANOID MUTANT",{{1,12,3.3f,0.5f,0.5f,1.2f,0.5f,1,0.1f,0,0,0},{0,12,10,0,0.1f,1.5f,1,2,0.5f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,0,50,0,3,60,180,15,2.56f,50,1.4f,2,0,0,0.42f,5,0.967f,3,5,12,20,0,10,3,0,0,0},
    /*16*/{"INVISIBLE MUTANT",{{0,10,3.3f,1.5f,0.875f,1.2f,0.5f,1,0.1f,0,0,0},{8,35,20,0.7f,0.4f,0.875f,1,2,0.5f,2,0,486},{0,0,20,0.7f,0.2f,3,1,2,0.5f,0,0,0}},2,0,350,0,2,180,180,15,2.56f,50,0.7f,0.7f,0,0,0.875f,5,1.125f,3,5,12,60,0.32f,10,3,0,0,0},
    /*17*/{"VIRUS MUTANT",{{0,45,3.3f,2.5f,0.2874f,0.958f,0.5f,1,0.1f,0,0,0},{8,30,20,0.3f,0.2874f,0.958f,0.5f,0,0.5f,1.75f,0,481},{0,0,20,0,0.2874f,0.958f,1,2,0.5f,0,0,0}},1,1,140,0,3,180,180,15,2.56f,50,2.5f,2.5f,0,0,0.542f,3,1.792f,3,5,12,20,0,10,3,0,0,0},
    /*18*/{"SERV-BOT",{{1,8,3.3f,1.2f,0.2f,0.834f,0.5f,1,0.1f,0,0,0},{0,0,10,0,0.1f,1.5f,1,2,0.5f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,2,20,0,2,180,180,15,3.84f,50,2,2,0,0,1.125f,2,0.98f,3,5,12,180,0,10,3,0,0,0},
    /*19*/{"FLIER BOT",{{0,30,3.3f,1.5f,0.1f,1,0.5f,1,0.1f,0,0,0},{5,150,35,0,0.1f,1.5f,1,2,0.5f,0,0,0},{8,0,40,0,0.2f,3,10,12,1,10,0,404}},2,2,75,0,2,180,180,15,5.12f,50,1.5f,1.5f,0,0,1.375f,5,0.6f,3,5,12,180,0.85f,10,3,0,1,0},
    /*20*/{"ZERO-G MUTANT",{{0,20,3.3f,0,0.5f,1.2f,0.5f,1,0.1f,0,0,0},{8,20,20,0.8f,0.05f,1.5f,1,2,0.5f,2,0,488},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},2,0,90,0,2,180,180,15,2.56f,50,0.8f,1.4f,0,0,0.1f,0,1.4f,3,5,12,60,1.96f,10,3,0,0,0},
    /*21*/{"GORILLA TIGER MUTANT",{{1,60,3.3f,1,0.5f,0.958f,0.5f,1,0.1f,0,0,0},{0,60,3.84f,2,0.1f,1.042f,1,2,0.5f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,1,200,0,3,180,180,15,2.56f,50,3,3.5f,0,0,0.667f,5,1.625f,3,15,30,60,0,10,3,0,0,0},
    /*22*/{"REPAIR BOT",{{0,12,3.3f,0.5f,0.2f,1.25f,0.5f,1,0.1f,0,0,0},{5,12,3.3f,0,0.1f,1.5f,1,2,0.5f,0,0,0},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,2,65,0,3,180,180,15,3.84f,50,2.25f,3,0,0,0,0,0.05f,3,5,12,180,0,10,3,0,0,0},
    /*23*/{"PLANT MUTANT",{{0,35,3.3f,0.1f,0.89f,1.91f,0.5f,1,0.1f,0,0,0},{8,25,20,0,0.82f,1.027f,1,2,0.5f,3.5f,0,487},{0,0,20,0,0.2f,3,1,2,0.5f,0,0,0}},1,0,115,0,1,180,180,15,2.56f,50,0.8f,1.2f,0,0,0.375f,2,2.208f,3,5,12,20,0,10,3,0,0,0},
    /*24*/{"CYBER DOG",{{0,0,0,0,0,0,0,0,0,0,0,0},{8,25,20,0,0,0.3f,0,0,0,1.5f,0,493},{0,0,0,0,0,0,0,0,0,0,0,0}},4,6,0,20,1,250,240,15,20.48f,25.6f,2,2,0,0,0.1f,0,0.5f,2,0,0,500,0.75f,10,0,0,0,0},
    /*25*/{"CYBER GUARD",{{0,0,0,0,0,0,0,0,0,0,0,0},{8,25,20,0,0,0.2f,0,0,0,0.8f,0,493},{0,0,0,0,0,0,0,0,0,0,0,0}},4,6,0,35,1,250,240,15,20.48f,25.6f,2,2,0,0,0.1f,0,0.5f,2,998,999,500,0.75f,10,0,0,0,0},
    /*26*/{"CYBER RAM",{{0,0,0,0,0,0,0,0,0,0,0,0},{8,35,20,0,0,0.2f,0,0,0,1.2f,0,494},{0,0,0,0,0,0,0,0,0,0,0,0}},4,6,0,40,1,80,240,15,20.48f,25.6f,4,4,0,0,0.1f,0,0.5f,2,998,999,500,0.75f,10,0,0,0,0},
    /*27*/{"CYBER CORTEX REAVER",{{0,0,0,0,0,0,0,0,0,0,0,0},{8,45,20,0,0,0.2f,0,0,0,2,0,494},{0,0,0,0,0,0,0,0,0,0,0,0}},4,6,0,80,1,80,240,15,20.48f,25.6f,4,4,0,0,0.1f,0,0.5f,2,998,999,500,0.75f,10,0,0,0,0},
    /*28*/{"SHODAN",{{0,0,0,0,0,0,0,0,0,0,0,0},{8,55,20,0,0,0.05f,0,0,0,2,0,494},{0,0,0,0,0,0,0,0,0,0,0,0}},4,6,0,500,1,360,280,15,20.48f,25.6f,0,0,0,0,0.1f,0,0.5f,2,998,999,500,0.75f,10,0,0,0,0}};
static const char* const aiSFX[6][NUM_AI_TYPES] = {
/*idle   */{"","","","","cyborgs/yourlevelsareterrible","","cyborgs/yourweaponsareshoddybadweapons","","cyborgs/yourweaponsareshoddybadweapons","cyborgs/diego_blubber","","","","","","","mutants/invisiblemut_idle1","","","","mutants/invisiblemut_idle1","mutants/gortiger_idle1","","","","","","",""},
/*sight  */{"","","mutants/avianmut_sightsound","robots/bot_sight1","cyborgs/yourlevelsareterrible","robots/bot_sight1","cyborgs/yourweaponsareshoddybadweapons","robots/bot_sight3","robots/bot_sight3","","robots/bot_sight1","robots/bot_sight1","robots/bot_sight2","robots/bot_sight3","robots/bot_sight1","","mutants/invisiblemut_idle1","","robots/bot_sight2","robots/bot_sight1","mutants/invisiblemut_idle1","mutants/gortiger_sightsound","robots/bot_sight2","","","","","",""},
/*attack1*/{"","","mutants/avianmut_attack","","","robots/bot_pincherattack","","robots/bot_pincherattack","weapons/wpipe_dmg","weapons/wlaserrapier_swing","","","","","","mutants/mutant_attack","","mutants/avianmut_attack","robots/bot_pincherattack","","","mutants/gortiger_idle1","","mutants/plantmut_throw","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser"},
/*attack2*/{"","weapons/wpistolsilenced","","robots/bot_shoot2","cyborgs/cyborg_shoot","cyborgs/cyborg_shoot","cyborgs/cyborg_shoot","cyborgs/cyborg_shoot","cyborgs/cyborg_shoot","weapons/wmagpulse","cyborgs/cyborg_shoot","cyborgs/cyborg_shoot","robots/bot_pincherattack","weapons/wrailgun","robots/bot_shoot2","","mutants/invisiblemut_idle1","","","robots/bot_shoot1","","","robots/bot_pincherattack","","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser"},
/*attack3*/{"","","","","","weapons/wgrenade_arm","weapons/wgrenade_arm","weapons/wgrenade_arm","weapons/wion","","","robots/bot_shoot3","","","","","","","","weapons/wgrenade_arm","","","","","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser","weapons/wpulser"},
/*death  */{"","cyborgs/cyborg_die2","mutants/avianmut_die2","robots/bot_destroy3","cyborgs/cyborg_die2","robots/bot_destroybig","cyborgs/cyborg_die2","cyborgs/cyborgwarrior_die","cyborgs/cyborg_die","cyborgs/cyborg_die","robots/bot_destroy2","robots/bot_destroy3","robots/bot_destroy4","cyborgs/cyborg_die","robots/hopper_die","mutants/mutant_die","mutants/invisiblemut_die","mutants/virusmut_die","robots/bot_destroy4","robots/bot_destroy4","mutants/invisiblemut_die","mutants/gortiger_die","robots/bot_destroy4","mutants/plantmut_die2","","","","",""}
};
typedef struct { u8 p[6], n; } AIPresetSet;        typedef struct { V3 offset; Color3 color; float range, intensity, duration; } AIDeathBurstLight;        typedef struct { u16 first, last, primary; } NPCGibRange;
static const NPCGibRange npcGibRanges[NUM_AI_TYPES] = { [3]={779,787,779},/* EXEC-BOT*/ [5]={768,778,768},/* CORTEX REAVER*/ [10]={814,820,814},/* SEC-1*/ [11]={821,830,826},/* SECURITY-2*/ [12]={794,803,795},/* MAINTENANCE*/ [18]={831,839,839},/* SERV-BOT (search collider is gib9)*/ [19]={788,793,792},/* FLIER BOT*/ [22]={804,813,810},/* REPAIR BOT*/ };
static void AISetHuntFinished(u16 idx) { u16 npcID = World.instances[idx].index - 419; u8 diff = npcTable[npcID].type == NPCType_Cyber ? World.diffCyb : World.diffCbt; World.instances[idx].huntFinished = World.pauseRelativeTime + vmax((npcTable[npcID].huntTime + 5.0f) * (diff <= 1u ? 0.75f : diff >= 3u ? 2.0f : 1.0f),60); }
typedef struct { u8 def, count; } AICyberFx;
static const AICyberFx aiCyberFx[NUM_AI_TYPES][4] = { [24]={{68,1},{65,2},{66,2},{67,1}}, [25]={{67,2}}, [27]={{64,2},{62,6},{63,1}}, [28]={{72,4},{69,1},{70,1},{71,1}} };
static const u16 aiCyberFxMesh[NUM_AI_TYPES] = { [24]=302, [27]=305, [28]=305 };
static void AICyberBodyFxSpawn(u16 idx) {
    u16 npc = World.instances[idx].index - 419;
    for (u8 s = 0; s < 4; s++) { u8 defIdx = aiCyberFx[npc][s].def, count = aiCyberFx[npc][s].count; if (!count) continue; const PSysDef* preset = PSysTypeGet(defIdx); if (!preset) continue; PSysDef def = *preset; if (def.useMesh && aiCyberFxMesh[npc]) def.meshModel = aiCyberFxMesh[npc]; def.pos = World.position[idx]; def.emitRate = preset->emitRate * (float)count; float avgLife = 0.5f * (preset->lifetimeMin + preset->lifetimeMax); float want = def.emitRate * avgLife, cap = 1000.0f * (float)count; if (want > cap) def.emitRate *= cap / want; PSysAddInternal(&def,U16_MAX,idx); }
}
void InitNPC(u16 i) {
    World.layer[i] = L_NPC; u16 npcID = World.instances[i].index - 419; if (npcID >= NUM_AI_TYPES) { DualLogError("Invalid NPC index %u\n", npcID); OS_Exit(1); }
    const u8 npcBloodTypes[NUM_AI_TYPES]={4,1,2,4,1,4,1,1,1,1,4,4,4,2,4,1,2,2,4,4,1,1,4,3,0,0,0,0,0}; World.instances[i].bloodType = (BloodType)npcBloodTypes[npcID];
    const u8 npcDeathBurstPreset[NUM_AI_TYPES] = { [0]=5,/*fragexp CentralFireball*/ [3]=100,[5]=54/*deathSubBurst*/,[7]=80/*deathBurst*/,[10]=138/*deathSubBurst*/, [11]=54/*deathSubBurst*/,[12]=123/*deathSubBurst(1)*/,[15]=115/*deathBurstTempFX*/,[17]=16/*yellow spurt*/, [18]=145/*deathBurst*/,[19]=80/*deathBurst*/,[22]=100,[23]=127}; World.instances[i].deathBurst = npcDeathBurstPreset[npcID] ? npcDeathBurstPreset[npcID] : U16_MAX;
    flag_set(&World.instances[i].entflags,EF_FIRST_SIGHTING,true);
    World.instances[i].currentDestination = World.instances[i].lastPosition = World.instances[i].idealPos = World.position[i]; World.instances[i].idealTransformForward = World.instances[i].forward; World.instances[i].aiThinkFinished = World.pauseRelativeTime + 0.1f + random_range(0.0f,1.0f); World.instances[i].idleTime = World.pauseRelativeTime + random_range(npcTable[npcID].tIdleSFXMin,npcTable[npcID].tIdleSFXMax);
    AISetHuntFinished(i);
    World.instances[i].constLight = U16_MAX;
    if (npcID == 10 && World.loadedLights < LIGHT_CNT - 1) { World.instances[i].constLight = AddLightSimple(World.position[i],(Color3){0.8018868f,0.0f,0.0f},2.0f,0.64f,LIGHTON); }
    else if (npcID == 0 && World.loadedLights < LIGHT_CNT - 2) { World.instances[i].constLight = AddLightSimple(World.position[i],(Color3){0.9450981f,0.18823531f,0.22352943f},1.5f,3.5f,LIGHTON); AddLightSimple(World.position[i],(Color3){0.9450981f,0.18823531f,0.22352943f},1.5f,3.5f,LIGHTON); }
    World.instances[i].attackFinished = World.pauseRelativeTime + 1.0f;
    World.instances[i].attack1SoundTime = World.instances[i].attack2SoundTime = World.instances[i].attack3SoundTime = World.instances[i].timeTillPainFinished = World.instances[i].tTillDeadFinished = World.instances[i].gracePeriodFinished = World.instances[i].randWaitAtt1Finished = World.instances[i].randWaitAtt2Finished = World.instances[i].randWaitAtt3Finished = World.instances[i].tranquilizeFinished = World.instances[i].deathBurstFinished
                                        = World.instances[i].wanderFinished = World.instances[i].posCheckFinished = World.instances[i].timeTillEnemyChangeFinished = World.pauseRelativeTime;
    World.instances[i].currentFrameFinished = 0.0f; World.instances[i].currentState = AIState_Idle;
    if (npcID == 20 && !World.instances[i].textureAnimating) { TextureSequenceStart(i, 47); }
    if ((World.instances[i].entflags & EF_WANDERING) && !(World.instances[i].entflags & EF_ASLEEP) && (random_range(0.0f,1.0f) < 0.5f)) { World.instances[i].currentState = AIState_Walk; } else { flag_set(&World.instances[i].entflags,EF_WANDERING, false); }
    World.instances[i].clip = World.instances[i].currentState; World.instances[i].frame = mdlAnimClips[World.instances[i].animationNum][World.instances[i].currentState].frameStart; /*Only A_DYING index that doesn't match the AIState_Dying, only dead, idle, walk are the 3 at init.*/
    if (npcCountInWorldPerType[npcID] < U16_MAX) npcCountInWorldPerType[npcID]++; World.instances[i].npcNumber = npcCountInWorldPerType[npcID]; if (npcTable[npcID].type == NPCType_Cyber) { if (World.instances[i].cyberHealth <= 0.0f) { World.instances[i].cyberHealth = npcTable[npcID].healthCyb; } } else if (World.instances[i].health <= 0.0f) { World.instances[i].health = npcTable[npcID].health; }
    if (npcTable[npcID].type == NPCType_Cyber) AICyberBodyFxSpawn(i);
}
float Tranquilize(u16 i, float amount, bool energy) { const NPCTable* npc = &npcTable[World.instances[i].index - 419]; if(npc->type == NPCType_Robot && !energy){return 0.0f;} float tranqSecs = (amount < 3.0f) ? npc->timeForTranq : amount; World.instances[i].tranquilizeFinished = vmax(World.pauseRelativeTime + tranqSecs, World.instances[i].tranquilizeFinished + tranqSecs); return tranqSecs; }
bool HasHealth(u16 i) { return npcTable[World.instances[i].index - 419].type == NPCType_Cyber ? (World.instances[i].cyberHealth > 0.0f) : (World.instances[i].health > 0.0f); }
static void AISetEnemy(u16, u16);
const V3 sightPointOffsets[NUM_AI_TYPES]={{0.0f,1.066f,0.654f}/*0 AUTOBOMB*/,{0.0f,1.824f,0.0f}/*1 CYBORG ASSASSIN*/,{0.0f,1.041f,0.0f}/*2 AVIAN MUTANT*/,{0.0f,1.89f,0.0f}/*3 EXEC-BOT*/,{0.0f,0.86f,0.0f}/*4 CYBORG DRONE*/,{0.0f,1.875f,0.0f}/*5 CORTEX REAVER*/,{0.0f,1.736f,0.0f}/*6 CYBORG WARRIOR*/,{0.0f,1.913f,0.144f}/*7 CYBORG ENFORCER*/,{0.0f,2.082f,0.174f}/*8 CYBORG ELITE GUARD*/,{0.0f,2.014f,0.105f}/*9 CYBORG OF ED DIEGO*/,{0.0f,1.338f,0.0f}/*10 SECURITY-1 ROBOT*/,{0.0f,1.797f,0.0f}/*11 SECURITY-2 ROBOT*/,{0.447f,0.965f,0.477f}/*12 MAINTENANCE ROBOT*/,{0.011f,2.185f,0.117f}/*13 MUTANT CYBORG*/,{0.0f,1.759f,0.215f}/*14 HOPPER*/,{0.0f,1.843f,0.0f}/*15 HUMANOID MUTANT*/,{0.0f,0.605f,0.0f}/*16 INVISIBLE MUTANT*/,{0.161f,1.651f,0.223f}/*17 VIRUS MUTANT*/,{0.0f,0.323f,0.0f}/*18 SERV-BOT*/,{0.0f,0.0f,0.0f}/*19 FLIER BOT*/,{0.0f,0.0f,0.0f}/*20 ZERO-G MUTANT*/,{0.0f,1.45f,1.222f}/*21 GORILLA TIGER MUTANT*/,{0.0f,0.618f,0.0f}/*22 REPAIR BOT*/,{0.0f,1.0f,0.0f}/*23 PLANT MUTANT*/,{0.0f,-0.14f,0.0f}/*24 CYBER DOG*/,{-0.465f,0.0f,0.212f}/*25 CYBER GUARD*/,{0.0f,-0.343f,0.151f}/*26 CYBER RAM*/,{0.0f,0.0f,0.0f}/*27 CYBER CORTEX REAVER*/,{0.0f,0.0f,-0.017f}/*28 SHODAN*/};
INLINE V3 ai_sight_pos(Entity* e);
typedef struct { V3 gunPoint, gunPoint2; } AIMuzzleOffsets;
static const AIMuzzleOffsets aiMuzzleOffsets[NUM_AI_TYPES] = { [1]={{0.2034f,1.5728f,1.4950f},{0.0967f,0.9037f,0.2397f}}, [3]={{0.0000f,1.3350f,0.6800f},{0}}, [4]={{0.0640f,0.4411f,1.2100f},{0}}, [5]={{0.0000f,2.3170f,0.2050f},{0}}, [6]={{0.2450f,1.6190f,0.9770f},{-0.6700f,1.9500f,0.0000f}}, [7]={{0.1221f,1.6599f,1.2048f},{-0.1770f,1.6013f,0.6103f}}, [8]={{0.2969f,1.4550f,0.8212f},{0.0015f,2.0694f,0.3210f}}, [9]={{0.0000f,1.5048f,0.7103f},{0}},
                                                              [10]={{0.0000f,0.5860f,0.2980f},{0}}, [11]={{0.0000f,2.0250f,1.3230f},{0.0000f,2.2490f,0.6870f}}, [12]={{-0.0017f,0.3427f,3.3266f},{0}}, [13]={{0.0000f,2.2630f,0.4200f},{0}}, [14]={{0.0000f,1.7590f,0.2150f},{0}}, [16]={{0.0000f,0.7160f,0.2560f},{0}}, [17]={{0.0896f,1.4884f,0.7545f},{0}}, [18]={{-1.0198f,0.1295f,1.1798f},{0}}, [19]={{0.0000f,-0.4604f,0.0803f},{0}},
                                                              [20]={{0.0000f,0.0000f,0.4700f},{0}}, [21]={{0.0000f,1.4500f,1.2220f},{0}}, [22]={{0.0000f,0.8700f,0.8460f},{0}}, [23]={{0.0000f,1.0000f,0.3950f},{0}}, [24]={{0.0000f,-0.4380f,-0.6690f},{0}}, [25]={{-0.4650f,0.0000f,-0.3930f},{0}}, [26]={{0.0000f,-0.5590f,-0.3840f},{0}}, [27]={{0.0000f,0.0000f,-0.2980f},{0}}, [28]={{0.0000f,0.0000f,0.5170f},{0}}};
typedef struct { u16 lights[24],count; float expires[24]; } AIEfLightPool; static AIEfLightPool aiEffectPools[MAX_LEVELS];
static void ai_ensure_effect_pool() {
    AIEfLightPool* p = &aiEffectPools[World.curLev]; if (p->count) { for (u16 i=0;i<p->count;i++) if (p->lights[i] >= World.loadedLights || World.lights[p->lights[i]].spotAng != -100.0f - (float)i) { p->count = 0; break; } } if (p->count) { return; }
    while (p->count < 24u && World.loadedLights< LIGHT_CNT-1) { u16 i=p->count; u16 li=AddLightSimple((V3){0},(Color3){1,1,1},1.0f,0.0f,0); p->lights[i]=li; p->expires[i]=0.0; World.lights[li].spotAng = -100.0f - (float)i; p->count++; }
}
static void ai_update_effect_lights() {
    static float aiEffectLightsUpdatedAt = -1.0f; if (aiEffectLightsUpdatedAt == World.pauseRelativeTime) return; aiEffectLightsUpdatedAt = World.pauseRelativeTime; u16 lev = World.curLev; if (lev >= MAX_LEVELS) return; AIEfLightPool* p = &aiEffectPools[lev]; if (!p->count) return;
    for (u16 i=0;i<p->count;i++) if (p->lights[i] >= World.loadedLights || World.lights[p->lights[i]].spotAng != -100.0f - (float)i) { p->count = 0; return; }
    for (u16 i=0;i<p->count;i++) if (p->expires[i] > 0.0f && p->expires[i] <= World.pauseRelativeTime) { u16 li=p->lights[i]; UpdateLight(li,World.lights[li].pos,World.lights[li].col,World.lights[li].range,0.0f,0.0f,0.0f,-100.0f - (float)i,QUAT_IDENTITY,false,false); p->expires[i] = 0.0f; }
}
void ai_effect_flash(V3 pos, Color3 col, float range, float intensity, float duration) {
    if (intensity <= 0.0f || range <= 0.0f || duration <= 0.0f) { return; } ai_ensure_effect_pool(); AIEfLightPool* p = &aiEffectPools[World.curLev]; if (!p->count) { return; } u16 chosen = 0; float oldest = 100000000.0f; for (u16 i=0;i<p->count;i++) { if (p->expires[i] <= World.pauseRelativeTime) { chosen = i; oldest = -1.0f; break; } if (p->expires[i]<oldest) { oldest = p->expires[i]; chosen = i; } }
    u16 idx = p->lights[chosen]; float scaledIntensity = intensity * 0.35f; UpdateLight(idx,pos,col,vclamp(range,0.32f,15.36f),scaledIntensity,scaledIntensity,0.0f,-100.0f - (float)chosen,QUAT_IDENTITY,true,false); p->expires[chosen] = World.pauseRelativeTime + duration;
}
static void ai_update_const_light(u16 idx) {
    Entity* self = &World.instances[idx]; if (self->constLight == U16_MAX) return; u16 npc = self->index - 419;
    if (npc == 10) { V3 p = V3Add(World.position[idx],quat_rot_v3(World.rotation[idx],(V3){0.0f,0.572f,0.356f})); UpdateLight(self->constLight,p,(Color3){0.8018868f,0.0f,0.0f},2.0f,0.64f,0.64f,0.0f,0.0f,QUAT_IDENTITY,true,false); }
    else if (npc == 0) { u32 ph = (u32)(World.pauseRelativeTime * 10.0f) % 16u; float inten = ph < 8u ? 3.5f : 0.0f; V3 p0 = V3Add(World.position[idx],quat_rot_v3(World.rotation[idx],(V3){-0.138f,0.748f,0.696f})); V3 p1 = V3Add(World.position[idx],quat_rot_v3(World.rotation[idx],(V3){0.139f,0.748f,0.696f})); UpdateLight(self->constLight,p0,(Color3){0.9450981f,0.18823531f,0.22352943f},1.5f,inten,inten,0.0f,0.0f,QUAT_IDENTITY,inten > 0.0f,false); UpdateLight((u16)(self->constLight + 1u),p1,(Color3){0.9450981f,0.18823531f,0.22352943f},1.5f,inten,inten,0.0f,0.0f,QUAT_IDENTITY,inten > 0.0f,false); }
}
static void ai_muzzle_flash(Entity* self, i32 attackNum) {
    u16 npc=(u16)(self->index-419); if (npc==18) attackNum=1; else if (attackNum==1) return; else if (npc==1 && attackNum==3) return; typedef struct { Color3 color; float intensity, range; } AIMuzzleLightData;
    static const AIMuzzleLightData aiMuzzleLights[NUM_AI_TYPES] = { [1]={{0.9044f,0.8595f,0.6717f},10.09f,2.0f}, [3]={{0.6706f,0.8487f,0.9059f},3.46f,2.0f}, [4]={{0.9044f,0.8595f,0.6717f},10.09f,2.0f}, [5]={{0.0803f,0.0000f,1.0000f},4.21f,5.0f}, [6]={{0.8679f,0.1226f,0.0000f},10.09f,2.0f}, [7]={{0.9608f,0.9195f,0.8039f},10.09f,2.0f}, [8]={{0.8731f,1.0000f,0.6368f},7.0f,2.0f}, [9]={{0.8774f,0.0000f,0.0000f},2.56f,2.0f},
        [10]={{1.0f,0.904f,0.902f},5.0f,2.0f},         [11]={{1.0000f,0.9794f,0.7500f},1.0f,2.0f}, [12]={{0.8160f,0.8844f,1.0000f},8.69f,2.0f}, [13]={{0.8412f,1.0000f,0.3821f},3.0f,2.0f}, [14]={{1.0000f,0.5035f,0.2784f},2.0f,7.0f}, [16]={{0.9061f,0.5943f,1.0000f},2.5f,2.0f},   [18]={{0.9849f,0.5425f,1.0000f},2.0f,3.0f},
        [19]={{0.9245f,0.8921f,0.5190f},5.0f,2.0f},  [20]={{1.0000f,0.9807f,0.7358f},2.5f,2.0f}, [22]={{0.6706f,0.9059f,0.8552f},10.09f,2.0f}, [24]={{1.0000f,0.8500f,0.6500f},3.0f,2.0f}, [25]={{1.0000f,0.8500f,0.6500f},3.0f,2.0f},   [26]={{1.0000f,0.8500f,0.6500f},3.0f,2.0f}, [27]={{1.0000f,0.8500f,0.6500f},3.0f,2.0f}, [28]={{1.0000f,0.8500f,0.6500f},3.0f,2.0f}};
    static const AIMuzzleLightData aiMuzzleLight3[NUM_AI_TYPES] = { [8]={{0.8679f,0.1696f,0.1187f},10.0f,2.5f}, [11]={{1.0000f,0.9794f,0.7500f},2.5f,2.0f} }; AIMuzzleLightData d = attackNum==3 ? aiMuzzleLight3[npc] : aiMuzzleLights[npc]; if (attackNum==3 && !d.intensity) d = aiMuzzleLights[npc]; if (d.intensity<=0.0f || d.range<=0.0f) return;
    u16 selfIdx=(u16)(self-World.instances); V3 pos; if (attackNum==1) pos=ai_sight_pos(self); else { V3 off=aiMuzzleOffsets[npc].gunPoint; if (attackNum==3 && (aiMuzzleOffsets[npc].gunPoint2.x!=0.0f || aiMuzzleOffsets[npc].gunPoint2.y!=0.0f || aiMuzzleOffsets[npc].gunPoint2.z!=0.0f)) off=aiMuzzleOffsets[npc].gunPoint2;
    if (off.x==0.0f && off.y==0.0f && off.z==0.0f) pos=ai_sight_pos(self); else pos=V3Add(World.position[selfIdx],quat_rot_v3(World.rotation[selfIdx],off)); } ai_effect_flash(pos,d.color,d.range,d.intensity,0.085);
}
INLINE V3 ai_sight_pos(Entity* e) { u16 idx=(u16)(e - World.instances); return V3Add(World.position[idx],quat_rot_v3(World.rotation[idx],sightPointOffsets[World.instances[idx].index - 419])); }
INLINE V3 ai_gun_pos(Entity* e, i32 n) { u16 idx=(u16)(e - World.instances); u16 npc=World.instances[idx].index-419; V3 off=(n==3 && (aiMuzzleOffsets[npc].gunPoint2.x!=0.0f || aiMuzzleOffsets[npc].gunPoint2.y!=0.0f || aiMuzzleOffsets[npc].gunPoint2.z!=0.0f))?aiMuzzleOffsets[npc].gunPoint2:aiMuzzleOffsets[npc].gunPoint; if(off.x==0.0f && off.y==0.0f && off.z==0.0f) off=(V3){0.0f,sightPointOffsets[npc].y+0.3f,0.0f}; return V3Add(World.position[idx],quat_rot_v3(World.rotation[idx],off)); }
static void ai_spawn_presets(const AIPresetSet* set, V3 pos) { for (u8 i=0;i<set->n;i++){const PSysDef* preset=PSysTypeGet(set->p[i]); if(!preset)continue; PSysDef def=*preset; def.pos=pos; PSysAddInternal(&def,U16_MAX,U16_MAX);} }
static void ai_muzzle_particles(Entity* self, i32 attackNum) {
    u16 npc=(u16)(self->index-419); static const AIPresetSet aiMuzzleBursts[NUM_AI_TYPES][2] = {[1]={{{72},1}}, [3]={{{96,97,129},3}}, [4]={{{81},1}}, [5]={{{56,58},2}}, [8]={{{81,82},2},{{84,85},2}}, [9]={{{78},1}}, [10]={{{96,97,129},3}}, [11]={{{30,31,29,32},4},{{141,34},2}}, [12]={{{118,121,124},3}}, [13]={{{125},1},{{125},1}}, [14]={{{112,113,114},3}}, [19]={{{106,103,104,105},4}} };
    if (npc==18) { ai_spawn_presets(&aiMuzzleBursts[npc][1],ai_gun_pos(self,1)); ai_muzzle_flash(self,1); } if (attackNum == 1) return; ai_spawn_presets(&aiMuzzleBursts[npc][attackNum==3?1:0],ai_gun_pos(self,attackNum)); ai_muzzle_flash(self,attackNum);
}
Quaternion quat_look_rotation(V3 fwd, V3 up) {
    fwd=V3_Normalize(fwd); V3 r = V3_Normalize(V3_Cross(up,fwd)); up=V3_Cross(fwd,r); float m00=r.x, m01=r.y, m02=r.z, m10=up.x, m11=up.y, m12=up.z, m20=fwd.x, m21=fwd.y, m22=fwd.z; float tr = m00 + m11 + m22; Quaternion q;
    if (tr > 0.0f){float s=0.5f/vsqrtf(tr+1.0f); q.w=(0.25f/s); q.x=(m12-m21)*s; q.y=(m20-m02)*s; q.z=(m01-m10)*s;}else if(m00 > m11 && m00 > m22){float s=2.0f*vsqrtf(1.0f+m00-m11-m22); q.w=(m12-m21)/s; q.x=0.25f*s; q.y=(m01+m10)/s; q.z=(m20+m02)/s;}else if(m11 > m22){float s=2.0f*vsqrtf(1.0f+m11-m00-m22); q.w=(m20-m02)/s; q.x=(m01+m10)/s; q.y=0.25f*s; q.z=(m12+m21)/s; } else { float s = 2.0f * vsqrtf(1.0f + m22 - m00 - m11); q.w=(m01-m10)/s; q.x=(m20+m02)/s; q.y=(m12+m21)/s; q.z=0.25f*s;} return q;
}
void aiac_idle(Entity* self) { if ((self->entflags & EF_ASLEEP) || self->tranquilizeFinished >= World.pauseRelativeTime) {self->currentFrameFinished = -1000000000.0f; return;/*freeze*/} ChangeAnim(self,A_IDLE); }
void aiac_walk(Entity* self) { if (self->entflags & EF_ACT_AS_TURRET) { aiac_idle(self); return; } u16 idx = (u16)(self - World.instances); V3 v = World.velocity[idx]; if ((v.x*v.x + v.y*v.y + v.z*v.z) > (0.32f*0.32f)) { ChangeAnim(self,A_WALK); return; } if (self->animSwapFinished < World.pauseRelativeTime) { self->animSwapFinished = World.pauseRelativeTime + 0.5f; ChangeAnim(self,A_IDLE); } }
void AIAnimationControllerUpdate(u16 idx) {
    Entity* self = &World.instances[idx]; if ((!(self->entflags & EF_ACTIVE)) || (self->animationNum >= MAXANIM)) { return; } if (self->currentState == AIState_Dying){ flag_set(&self->entflags, EF_ASLEEP, false); if (self->entflags & EF_TELEPORT_ON_DEATH) { self->modelIndex = MAX_MDLS; return; } ChangeAnim(self, A_DYING); return; }
    if (self->currentState == AIState_Dead) { if (self->entflags & EF_TELEPORT_ON_DEATH) { self->modelIndex = MAX_MDLS; self->currentFrameFinished = -1000000000.0f; return; } AnimationClip cl=mdlAnimClips[self->animationNum][A_DYING]; self->clip=A_DYING; self->frame=cl.frameEnd; self->modelIndex=cl.frameStartModelIndex + (cl.frameEnd - cl.frameStart); self->currentFrameFinished = -1000000000.0f; return;/*freeze*/ }
    if (self->entflags & EF_ASLEEP || (self->currentState == AIState_Run && self->tranquilizeFinished >= World.pauseRelativeTime)) { aiac_idle(self); return; }
    switch (self->currentState) { case AIState_Walk: aiac_walk(self); break; case AIState_Run: if(self->entflags & EF_ACT_AS_TURRET){aiac_idle(self);}else{ChangeAnim(self,A_RUN);} break; case AIState_Attack1: ChangeAnim(self,A_ATTACK1); break; case AIState_Attack2: ChangeAnim(self,A_ATTACK2); break; case AIState_Attack3: ChangeAnim(self,A_ATTACK3); break; case AIState_Pain: ChangeAnim(self,A_PAIN); break; default: aiac_idle(self); break; }
}
INLINE bool NPCInPlayerPVS(u16 idx) { if (unlikely(World.curLev >= LEVEL_CYBERSPACE)) return true; return PositionVisibleFromPlayerCell(World.position[idx].x,World.position[idx].z); }
void DoorActuate(u16);
bool AICheckIfEnemyInSight(u16 idx) {
    u16 eidx=World.instances[idx].enemy; if (!eidx || !HasHealth(idx)) return false; u16 n = (u16)(World.instances[idx].index - 419); const NPCTable* npc=&npcTable[n]; bool cyber = npc->type == NPCType_Cyber; bool enIsNPC = (World.layer[eidx] & L_NPC) != 0; i32 diff = cyber ? World.diffCyb : World.diffCbt; if (!NPCInPlayerPVS(idx)) return false;/*Cell PVS gate, same as the player path below. Was skipped for NPC targets, so NPCs tracked enemies through the whole level.*/
    if (diff == 0 && n != 28) return false; if (Cheats.notarget && !enIsNPC) { World.instances[idx].enemy = 0; World.instances[idx].posCheckFinished = World.pauseRelativeTime + AI_POS_CHECK_DELAY; World.instances[idx].lastPosition = World.position[idx]; flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, false); return false; }
    if (cyber && World.decoyActive) { flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, false); return false; }
    V3 spos = ai_sight_pos(&World.instances[idx]); float dist = V3_Dist(World.position[eidx], spos); if (dist > npc->sightRange) return false;
    if (cyber) { return true;/*Cyborgs see through geometry by design; every other target, NPC included, falls through to the raycast.*/ }
    V3 lineN = V3_Normalize(V3_AsubB(World.position[eidx], spos)); RaycastHit hit=Raycast(spos, lineN, npc->sightRange, enIsNPC ? LMASK_NPC_SIGHT_NPC | LMASK_NPC_SIGHT : LMASK_NPC_SIGHT); /*L_NPC only when the target is an NPC: LMASK_NPC_SIGHT omits it, so the ray would otherwise pass straight through the target (on purpose though! player is important and this improves infighting chances).*/
    if (hit.hit) {
        if (hit.hitInstanceIndex == eidx) { flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, true); return true; }
        NPCType t = npc->type;
        if (t != NPCType_Mutant && t != NPCType_Supermutant && t != NPCType_Cyber) { /*Smart npcs open doors btw them and player.*/ 
            u16 hi = hit.hitInstanceIndex;
            if (hi && V3_SqDist(hit.point,spos) < 4.0f && IdxIsDoor(World.instances[hi].index)) { Entity* dr = &World.instances[hi]; if ((dr->doorOpen == DoorState_Closed || (dr->doorOpen == DoorState_Closing && World.diffCbt > 2)) && !(dr->entflags & EF_LOCKED) && GetCurrentLevelSecurity() <= UsableOrDef((float)dr->secThreshold,100.0f) && (dr->requiredAccessCard == ACC_None || (World.invP1.accessCardOwned & (1u << dr->requiredAccessCard)))) DoorActuate(hi); }
        }
    } flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, false); return false;
}
static void AISetEnemy(u16 idx, u16 eidx) {
    if (!eidx) {return;}
    World.instances[idx].enemy = eidx; World.instances[idx].posCheckFinished = World.pauseRelativeTime + AI_POS_CHECK_DELAY; flag_set(&World.instances[idx].entflags,EF_WANDERING,false); World.instances[idx].wanderFinished = World.pauseRelativeTime; 
    World.instances[idx].lastPosition = World.position[idx]; World.instances[idx].targettingPosition = V3Add(V3Add(World.position[eidx],World.colliderCenter[eidx]),(V3){0.0f,AI_TARGET_OFFSET_Y,0.0f}); AISetHuntFinished(idx);
}
static void AIPlaySightSound(u16 idx) { if ((!(World.instances[idx].entflags&EF_FIRST_SIGHTING)) || (!HasHealth(idx)) || (World.instances[idx].entflags&EF_ACT_AS_CORPSE_ONLY)){return;} flag_set(&World.instances[idx].entflags,EF_FIRST_SIGHTING,false); play_wav(aiSFX[1][World.instances[idx].index - 419],AppliedFXVol(1.0f),World.position[idx],true); }
bool AICheckIfPlayerInSight(u16 idx) {
    u16 n = (u16)(World.instances[idx].index - 419); const NPCTable* npc=&npcTable[n]; bool cyber = npc->type == NPCType_Cyber; i32 diff = cyber ? World.diffCyb : World.diffCbt; if (!NPCInPlayerPVS(idx) || (diff == 0 && n != 28)) return false; if (World.instances[idx].enemy) return AICheckIfEnemyInSight(idx); if (cyber && World.decoyActive) return false;
    flag_set(&World.instances[idx].entflags,EF_ENEM_IN_LOS,false); if (Cheats.notarget || World.invP1.ressurectingFinished > World.pauseRelativeTime) { return false; } V3 playerPos=World.position[PLAYER1], spos=ai_sight_pos(&World.instances[idx]); float dist=V3_Dist(playerPos,spos); if (dist > npc->sightRange) return false;
    if (cyber) { AISetEnemy(idx,PLAYER1); AIPlaySightSound(idx); return true; } V3 checkN = V3_Normalize(V3_AsubB(playerPos,spos)); float cosA = vclamp(V3_dot(checkN,World.instances[idx].forward), -1.0f, 1.0f); float angle = vacosf(cosA) * (180.0f / PI); bool makingNoise = World.invP1.makingNoise;
    if (angle < npc->fov * 0.5f) { RaycastHit hit = Raycast(spos, checkN, dist + 0.1f, LMASK_NPC_SIGHT); if (hit.hit && hit.hitInstanceIndex == PLAYER1) { flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, true); AISetEnemy(idx,PLAYER1); AIPlaySightSound(idx); return true; } if (!hit.hit && makingNoise && dist < npc->hearingRange) { AISetEnemy(idx,PLAYER1); AIPlaySightSound(idx); return true; } }
    else { if (dist < npc->distSeeBhnd) { RaycastHit hit = Raycast(spos,checkN,dist + 0.1f,LMASK_NPC_SIGHT); if (hit.hit && hit.hitInstanceIndex == PLAYER1) { flag_set(&World.instances[idx].entflags, EF_ENEM_IN_LOS, true); AISetEnemy(idx,PLAYER1); AIPlaySightSound(idx); return true; } } if (makingNoise && dist < npc->hearingRange) { AISetEnemy(idx,PLAYER1); AIPlaySightSound(idx); return true; } }   return false;
}
static void AIEnemyInFrontChecks(Entity* e, u16 i, bool cyber) { if(!i){flag_set(&e->entflags,EF_ENEM_IN_FOV,false); flag_set(&e->entflags,EF_ENEM_IN_FRONT,false); return;} if(cyber){flag_set(&e->entflags,EF_ENEM_IN_FOV,true); flag_set(&e->entflags,EF_ENEM_IN_FRONT,true); return;} V3 spos=ai_sight_pos(e),epos=World.position[i]; V3 iv=V3_Normalize((V3){epos.x-spos.x,0.0f,epos.z-spos.z}); float d=V3_dot(iv,e->forward); flag_set(&e->entflags,EF_ENEM_IN_FOV,d>0.800f); flag_set(&e->entflags,EF_ENEM_IN_FRONT,d>0.300f); }
static void AIFace(Entity* self, V3 goal) {
    u16 sidx=(u16)(self - World.instances); const NPCTable* npc = &npcTable[self->index - 419]; bool cyber = npc->type == NPCType_Cyber; if (self->entflags & EF_ASLEEP) return; V3 fv = V3_AsubB(goal,World.position[sidx]); if (!cyber) fv.y = 0.0f; if (fv.x == 0.0f && fv.y == 0.0f && fv.z == 0.0f) return;
    u16 eidx = self->enemy; if (cyber && eidx) { World.rotation[sidx] = World.rotation[eidx]; self->forward = V3_Normalize(quat_rot_v3(World.rotation[sidx],(V3){0.0f,0.0f,1.0f})); return; }
    if (fv.x == 0.0f && fv.z == 0.0f) { if (eidx){fv=V3_AsubB(World.position[eidx],World.position[sidx]);} else{fv.x += 0.001f;} }
    V3 currentForward = V3_Normalize(quat_rot_v3(World.rotation[sidx],(V3){0.0f,0.0f,1.0f}));
    float currentYaw = __builtin_atan2f(currentForward.x,currentForward.z), targetYaw = __builtin_atan2f(fv.x,fv.z), yaw = targetYaw - currentYaw;
    if (yaw>PI) yaw -= 2.0f*PI; else if (yaw<-PI) yaw += 2.0f*PI;
    yaw *= vmin((float)(0.2f * npc->yawSpeed * World.dt * (float)World.timeScale),1.0f);
    float half = yaw * 0.5f;
    Quaternion yawRotation={0.0f,vsinf(half),0.0f,vcosf(half)};
    World.rotation[sidx] = quat_normalize(quat_multiply(yawRotation,World.rotation[sidx]));
    self->forward = V3_Normalize(quat_rot_v3(World.rotation[sidx],(V3){0.0f,0.0f,1.0f}));
}
static bool AIWithinAngleToTarget(Entity* self) {
    const NPCTable* npc = &npcTable[self->index - 419]; if (npc->type == NPCType_Cyber) { return true; } if (V3_dot(self->idealTransformForward,self->idealTransformForward)<=0.000001f) return false; float currentYaw = __builtin_atan2f(self->forward.x,self->forward.z), targetYaw = __builtin_atan2f(self->idealTransformForward.x,self->idealTransformForward.z), yaw = targetYaw-currentYaw;
    if (yaw>PI) yaw -= 2.0f*PI; else if (yaw<-PI) yaw += 2.0f*PI;
    float ang = vabs(yaw) * (180.0f / PI), fovMov = npc->fovStartMovement; if (ang<fovMov) return true; if (ang < fovMov * 1.5f && random_range(0.0f,1.0f) < 0.5f) { return true; } return false;
}
bool AICheckPain(u16 self) {
    u16 ndx = World.instances[self].index - 419; if((World.instances[self].entflags & (EF_DYING|EF_DEAD)) || npcTable[ndx].type == NPCType_Cyber || (World.instances[self].entflags & EF_ASLEEP) || (npcTable[ndx].tBtwPain <= 0.0f) || (!(World.instances[self].entflags & EF_GO_INTO_PAIN) || World.instances[self].timeTillPainFinished >= World.pauseRelativeTime)) { return false; }
    World.instances[self].currentState = AIState_Pain; u16 atkIdx = World.instances[self].recentMostActivator;
    if (atkIdx && World.instances[self].timeTillEnemyChangeFinished < World.pauseRelativeTime) {
        World.instances[self].timeTillEnemyChangeFinished = World.pauseRelativeTime + npcTable[ndx].tToChangeEnemy; bool atkIsPlayer = (World.layer[atkIdx] & L_Player) != 0;
        if (!atkIsPlayer && IdxIsNPC(World.instances[atkIdx].index)) {
            NPCType mt = npcTable[ndx].type, at = npcTable[World.instances[atkIdx].index - 419].type;
            bool canFight = World.instances[atkIdx].index != World.instances[self].index;
            if ((mt == NPCType_Robot && World.instances[self].enemy) || ((mt == NPCType_Cyborg || mt == NPCType_Supercyborg || mt == NPCType_Robot) && (at == NPCType_Cyborg || at == NPCType_Supercyborg || at == NPCType_Robot))) canFight = false;
            if (canFight) World.instances[self].enemy=atkIdx;
        } else World.instances[self].enemy=atkIdx;
        World.instances[self].posCheckFinished = World.pauseRelativeTime + AI_POS_CHECK_DELAY; flag_set(&World.instances[self].entflags,EF_WANDERING,false); World.instances[self].wanderFinished = World.pauseRelativeTime; World.instances[self].lastPosition = World.position[self]; if (World.instances[self].enemy) { World.instances[self].currentDestination = World.position[World.instances[self].enemy]; }
    } flag_set(&World.instances[self].entflags, EF_GO_INTO_PAIN, false); World.instances[self].timeTillPainFinished = World.pauseRelativeTime + npcTable[ndx].tToPain; return true;
}

static void AIIdle(u16 sidx) {
    if (World.instances[sidx].enemy && HasHealth(sidx)) { World.instances[sidx].currentState = AIState_Run; return; } const NPCTable* npc = &npcTable[World.instances[sidx].index - 419];
    if (World.instances[sidx].idleTime < World.pauseRelativeTime) { if (random_range(0.0f, 1.0f) < 0.5f) { play_wav(aiSFX[0][World.instances[sidx].index - 419],AppliedFXVol(1.0f),World.position[sidx],true); } World.instances[sidx].idleTime = World.pauseRelativeTime + random_range(npc->tIdleSFXMin,npc->tIdleSFXMax); } AICheckPain(sidx);
}
static V3 AIGetWanderPoint(Entity* self) { u16 sidx = (u16)(self - World.instances); return (V3){World.position[sidx].x + random_range(-AI_WANDER_RANGE,AI_WANDER_RANGE),npcTable[World.instances[sidx].index - 419].type == NPCType_Cyber ? World.position[sidx].y + random_range(-AI_WANDER_RANGE,AI_WANDER_RANGE) : World.position[sidx].y,World.position[sidx].z + random_range(-AI_WANDER_RANGE,AI_WANDER_RANGE)}; }
static V3 AIGetAStarPoint(Entity* self) {
    u16 sidx = (u16)(self - World.instances); u16 cx = PosGetCellCoordX(World.position[sidx].x), cz = PosGetCellCoordZ(World.position[sidx].z); if (!XZPairInBounds(cx,cz)) return AIGetWanderPoint(self);
    u32 current = (u32)cz*WORLDX + (u32)cx; V3 ep=self->enemy ? World.position[self->enemy] : World.position[sidx]; V3 cands[4]; i32 dx[4]={0,0,1,-1}, dz[4]={1,-1,0,0}; u32 closed[4] = {CELL_CLOSEDNORTH,CELL_CLOSEDSOUTH,CELL_CLOSEDEAST,CELL_CLOSEDWEST}; i32 count = 0;
    for (i32 i=0;i<4;++i) { i32 nx = (i32)cx + dx[i], nz=cz+dz[i]; if (!XZPairInBounds(nx,nz) || (gridCellStates[current]&closed[i]) || !(gridCellStates[(u32)nz*WORLDX+(u32)nx]&CELL_OPEN)) continue; cands[count++]=World.position[sidx]; cands[count-1].x+=dx[i]*CELLSZ; cands[count-1].z+=dz[i]*CELLSZ; }
    i32 best=0; float bestD=count ? V3_SqDist(ep,cands[0]) : 1000000000.0f; for (i32 i=1;i<count;++i) { float d=V3_SqDist(ep,cands[i]); if (d<bestD) { bestD=d; best=i; } } return count ? cands[best] : AIGetWanderPoint(self);
}
static V3 AIGetSearchPoint(Entity* self) { NPCType t = npcTable[self->index - 419].type; if (t == NPCType_Mutant || t == NPCType_Supermutant) {return AIGetWanderPoint(self);} return AIGetAStarPoint(self); }
static void AIHopMove(u16 self, bool isRun) {
    if (World.instances[self].animationNum >= MAXANIM || World.instances[self].clip >= MAX_ANIMCLIPS) { flag_set(&World.instances[self].entflags,EF_HOP_DONE,false); return; }
    AnimationClip c = mdlAnimClips[World.instances[self].animationNum][World.instances[self].clip];
    float normTime = (c.frameEnd > c.frameStart) ? (float)(World.instances[self].frame - c.frameStart) / (float)(c.frameEnd - c.frameStart) : 0.0f;
    if (normTime > 0.1395f) {
        if (!(World.instances[self].entflags & EF_HOP_DONE)) {
            flag_set(&World.instances[self].entflags,EF_HOP_DONE,true);
            AddForce(self,V3_ScaleByF(World.instances[self].forward,500.0f),true);
            if (!isRun) { AddForce(self,(V3){0,5.0f,0},true); }
        }
    } else { flag_set(&World.instances[self].entflags,EF_HOP_DONE,false); }
}
static void AIWalk(u16 self) {
    const NPCTable* npc = &npcTable[World.instances[self].index - 419]; bool cyber = npc->type == NPCType_Cyber; if ((AICheckPain(self)) || (World.instances[self].entflags & EF_ASLEEP)){return;} if ((World.instances[self].entflags & EF_ENEM_IN_SIGHT) || World.instances[self].enemy) { World.instances[self].currentState = AIState_Run; return; }
    if (World.instances[self].entflags & EF_ACT_AS_TURRET) { World.instances[self].currentState = AIState_Idle; return; }
    if ((npc->moveType == AIMoveType_None) || (World.instances[self].tranquilizeFinished >= World.pauseRelativeTime)) { return; } if (!PositionVisibleFromPlayerCell(World.position[self].x,World.position[self].z)){return;}
    V3 sposw = ai_sight_pos(&World.instances[self]); float dist = cyber ? V3_Dist(sposw,World.instances[self].currentDestination) : __builtin_sqrtf((sposw.x-World.instances[self].currentDestination.x)*(sposw.x-World.instances[self].currentDestination.x) + (sposw.z-World.instances[self].currentDestination.z)*(sposw.z - World.instances[self].currentDestination.z)); /*XZ for ground NPCs: the sight pos floats at eye height while the destination sits on their floor plane, so the 3D measure could never fall below the arrival threshold*/
    if (World.instances[self].entflags & EF_WANDERING) { if (World.instances[self].wanderFinished < World.pauseRelativeTime || dist < AI_STOP_DIST * 0.5f) { World.instances[self].wanderFinished = World.pauseRelativeTime + random_range(3.0f, 8.0f); World.instances[self].currentDestination = AIGetWanderPoint(&World.instances[self]); } }
    if (dist > AI_STOP_DIST && AIWithinAngleToTarget(&World.instances[self])) {
        if (npc->hops) { AIHopMove(self,false); }
        else {
            float ws  = npc->walkSpeed; V3 mv = { World.instances[self].forward.x*ws,World.instances[self].forward.y*ws,World.instances[self].forward.z*ws };
            if (npc->moveType != AIMoveType_Fly) { V3 spos = ai_sight_pos(&World.instances[self]); V3 cp = { spos.x + World.instances[self].forward.x*0.48f, spos.y, spos.z + World.instances[self].forward.z*0.48f }; RaycastHit gh = Raycast(cp,(V3){0,-1,0},CELLSZ,LMASK_NPC_COLLISION); if (!gh.hit) { mv.x = 0.0f; mv.z = 0.0f; } }
            mv.y = World.velocity[self].y; World.velocity[self] = mv;
        }
        return;
    }
    if (!(World.instances[self].entflags & EF_WANDERING)) World.instances[self].currentState = AIState_Idle;
}
static void AIRunMove(u16 self) { if (World.instances[self].entflags & EF_ACT_AS_TURRET) return; float rs = npcTable[World.instances[self].index - 419].runSpeed; World.velocity[self] = (V3){World.instances[self].forward.x * rs,World.instances[self].hasGrav ? World.velocity[self].y : World.instances[self].forward.y * rs,World.instances[self].forward.z * rs}; }
static void AIHunt(Entity* self) {
    u16 sidx = (u16)(self - World.instances); u16 eidx = self->enemy; if (!eidx) return;
    const NPCTable* npc = &npcTable[self->index - 419]; bool cyber = npc->type == NPCType_Cyber;
    self->currentDestination = cyber ? World.position[eidx] : AIGetSearchPoint(self);
    if ((npc->moveType == AIMoveType_None) || (self->entflags & EF_ACT_AS_TURRET) || (npc->runSpeed <= 0.0f) || (V3_SqDist(ai_sight_pos(self), self->currentDestination) <= AI_STOP_DIST_SQ) || (!AIWithinAngleToTarget(self))){return;}
    float rs=npc->runSpeed;
    World.velocity[sidx]= self->hasGrav ? (V3){self->forward.x*rs,World.velocity[sidx].y,self->forward.z*rs} : (V3){self->forward.x*rs,self->forward.y*rs,self->forward.z*rs};
}
static float DistToEnemy(u16 self, u16 enem) { if(self >= World.instCount){return 100000.0f;} if(enem >= World.instCount){return 100000.0f;} V3 d = V3_AsubB(ai_sight_pos(&World.instances[self]),World.position[enem]); return V3_dot(d,d); }
static bool AICanAttack(u16 selfIdx, float dsq, u8 type, float dsqToEnemy) {
    Entity* self = &World.instances[selfIdx]; const NPCTable* npc = &npcTable[self->index - 419]; bool cyber = npc->type == NPCType_Cyber; if (dsqToEnemy >= dsq) return false; AttType att = type == 3 ? npc->attack[2].type : (type == 2 ? npc->attack[1].type : npc->attack[0].type); if (att == Att_None) return false;
    if (type == 3) { if (dsqToEnemy < 49.0f && att == Att_Ball) { i32 p = npc->attack[2].projectilePrefab; if(p == 370 || p == 372 || p == 387 || p == 404){return false;} } } if (cyber/*Cyber enemies are dumb but aggressive.*/) return true;
    if ((!(self->entflags & EF_ENEM_IN_FRONT)) || (type >= 2 && !(self->entflags & EF_ENEM_IN_FOV))){return false;} float wait = type == 3 ? self->randWaitAtt3Finished : (type == 2 ? self->randWaitAtt2Finished : self->randWaitAtt1Finished); return wait < World.pauseRelativeTime;
}
static void AIBrakingMovement(Entity* self) { u16 sidx=(u16)(self - World.instances); u8 ni=self->index-419; if (ni == 1 || (ni >= 3 && ni <= 9) || (ni >= 11 && ni <= 13) || ni == 17 || ni == 23) { World.velocity[sidx].x *= 0.15f; World.velocity[sidx].z *= 0.15f; } }
static void AIStartAttack(Entity* self, i32 n) {
    AIBrakingMovement(self); const NPCTable* npc = &npcTable[self->index - 419]; float between,toActual; switch (n) { case 1: between = npc->attack[0].timeBetween; toActual = npc->attack[0].timeToActual; break; case 2: between = npc->attack[1].timeBetween; toActual = npc->attack[1].timeToActual; break; default: between = npc->attack[2].timeBetween; toActual = npc->attack[2].timeToActual; break; }
    float dur = between + toActual;
    self->attackFinished = World.pauseRelativeTime + dur; self->gracePeriodFinished = World.pauseRelativeTime + toActual; self->currentState = (AIState)(AIState_Attack1 + (n - 1));
}
static void AIRun(u16 selfIdx) {
    Entity* self = &World.instances[selfIdx]; const NPCTable* npc = &npcTable[self->index - 419]; bool cyber = npc->type == NPCType_Cyber; if ((AICheckPain(selfIdx)) || (self->entflags & EF_ASLEEP)) { return; } if (!self->enemy) { self->currentState = AIState_Idle; return; } if (self->tranquilizeFinished >= World.pauseRelativeTime && !cyber ) { return; }
    if (self->posCheckFinished <= World.pauseRelativeTime && !cyber) {
        self->posCheckFinished = World.pauseRelativeTime + AI_POS_CHECK_DELAY; float dToEn=V3_Dist(ai_sight_pos(self),World.position[self->enemy]); float dToLast=V3_Dist(World.position[selfIdx],self->lastPosition); self->lastPosition=World.position[selfIdx];
        if(dToLast < 0.48f && dToEn > AI_STOP_DIST && !(self->entflags & EF_WANDERING)){self->wanderFinished = World.pauseRelativeTime + 5.0f;/*Same search time as Quake 1*/ flag_set(&self->entflags,EF_WANDERING,true); self->currentDestination=AIGetSearchPoint(self);} else {flag_set(&self->entflags,EF_WANDERING,false);}
    }
    if (!(self->entflags & EF_ENEM_IN_SIGHT)) { if (self->huntFinished > World.pauseRelativeTime) { AIHunt(self); } else { self->enemy = 0; flag_set(&self->entflags,EF_WANDERING,true); self->wanderFinished = World.pauseRelativeTime + 1.0f; self->currentState = AIState_Walk; } return; }
    if (self->enemy && !(self->entflags & EF_WANDERING)) { self->targettingPosition=V3Add(V3Add(World.position[self->enemy],World.colliderCenter[self->enemy]),(V3){0.0f,AI_TARGET_OFFSET_Y,0.0f}); self->currentDestination=self->targettingPosition; }
    flag_set(&self->entflags,EF_SHOT_FIRED,false); AISetHuntFinished(selfIdx); float nr = npc->attack[0].range, near = nr * nr, mr = npc->attack[1].range, mid  = mr * mr, fr = npc->attack[2].range, far  = fr * fr, rangeToEnemy = DistToEnemy(selfIdx,self->enemy);/*computed once for all three checks: the target can't move within the same think tick*/
    if (AICanAttack(selfIdx,near,1,rangeToEnemy)) { AIStartAttack(self,1); return; } if (AICanAttack(selfIdx, mid,2,rangeToEnemy)) { AIStartAttack(self,2); return; } if (AICanAttack(selfIdx, far,3,rangeToEnemy)) { AIStartAttack(self,3); return; }
    if (npc->moveType != AIMoveType_None && rangeToEnemy > AI_STOP_DIST_SQ) { if (AIWithinAngleToTarget(self)) { if (npc->hops && !(World.instances[selfIdx].entflags & EF_ACT_AS_TURRET)){ AIHopMove(selfIdx,true); } else { AIRunMove(selfIdx); } } else if (World.diffCbt >= 2 && random_range(0.0f,1.0f) < 0.5f) { AIFace(self,self->currentDestination); } }
}
static void AIPain(Entity* self) { if (self->timeTillPainFinished < World.pauseRelativeTime) { self->currentState = AIState_Run; flag_set(&self->entflags,EF_GO_INTO_PAIN,false); self->timeTillPainFinished = World.pauseRelativeTime + npcTable[self->index - 419].tBtwPain; } }
static float AIDeathAnimationDuration(const Entity* self) {
    if (!self || self->animationNum >= MAXANIM) return 0.0;
    AnimationClip clip = mdlAnimClips[self->animationNum][A_DYING];
    if (clip.framerate <= 0 || clip.speed <= 0 || clip.frameEnd <= clip.frameStart) return 0.0;
    return (float)(clip.frameEnd - clip.frameStart + 1) / ((float)clip.framerate * clip.speed);
}
static void SpawnNPCDeathBurst(Entity* self) {
    u16 npc=(u16)(self->index-419);
    u16 selfIdx=(u16)(self - World.instances);
    const V3 npcDeathBurstOffset[NUM_AI_TYPES] = {[ 3]={0.0f,0.28f,0.159f}/*EXEC-BOT particle_deathburst*/, [ 5]={-0.085f,1.28f,-1.72f}/*CORTEX REAVER deathBurst*/, [ 6]={0.0f,0.13f,0.421f}, [ 7]={0.0f,0.5f,0.081f}/*CYBORG ENFORCER  deathBurst*/, [ 9]={0.0f,1.674f,0.164f}/*CYBORG DIEGO deathBurst*/, [10]={-6.965f,-0.86f,-0.453f}/*SEC-1 BOT deathBurst*/, [11]={-0.085f,1.28f,-1.72f}/*SEC-2 BOT deathBurst*/, [12]={-0.078f,0.07f,0.196f}/*MAINT BOT deathBurst*/,
                                                  [15]={-0.001f,0.85f,0.108f}/*HUMANOID MUTANT  deathBurst*/, [17]={0.186f,0.692f,-0.207f}/*VIRUS MUTANT bloodspurtsmallyellow child*/, [18]={-0.005f,-0.032f,-0.078f}/*SERVBOT deathBurst*/, [22]={0.0f,-0.563f,-0.029f}/*REPAIRBOT particle_deathburst*/, [23]={0.0f,-0.356f,0.0f}/*PLANT MUTANT particle_deathburst*/};
    V3 origin=V3Add(World.position[selfIdx],quat_rot_v3(World.rotation[selfIdx],npcDeathBurstOffset[npc]));
    const PSysDef* primary=PSysTypeGet(self->deathBurst);
    if (primary) { PSysDef def=*primary; def.pos=origin; PSysAddInternal(&def,U16_MAX,U16_MAX); }
    const AIPresetSet aiDeathBursts[NUM_AI_TYPES] = { [0]={{6,50,51,49},4}, [3]={{129,102,126,101},4}, [5]={{53,55,135},3}, [10]={{53,55,135},3}, [11]={{53,55,135},3}, [12]={{117,116,119,120,122},5}, [17]={{17},1}, [19]={{109,107},2}, [22]={{129,102,126,133},4}, [23]={{102,126,128,130,131},5} };
    ai_spawn_presets(&aiDeathBursts[npc],origin);
    if (npc == 10) { const PSysDef* blue = PSysTypeGet(37); if (blue) { PSysDef def = *blue; def.pos = V3Add(World.position[selfIdx],World.colliderCenter[selfIdx]); PSysAddInternal(&def,U16_MAX,U16_MAX); } }
    if (npc == 6) { V3 b0=V3Add(origin,quat_rot_v3(World.rotation[selfIdx],(V3){0.389f,-0.842f,-0.274f})); V3 b1=V3Add(origin,quat_rot_v3(World.rotation[selfIdx],(V3){-0.3f,0.2f,-0.274f})); SpawnBeamTrail(167,b0,b1,(Color){0.8235294f,0.83748f,1.0f,1.0f}); }
    const u8 aiDeathBurstLightCount[NUM_AI_TYPES] = { [5]=5, [6]=1, [10]=2, [11]=3, [12]=6, [19]=1 };
    u8 lightCount=aiDeathBurstLightCount[npc];
    const AIDeathBurstLight aiDeathBurstLights[] = {/* 5 CORTEX REAVER 5x deathSubBurst, green*/ {{0.185f,0.907f,0.471f},{0.7348f,1.0f,0.3632f},2.5f,4.5f,0.4f}, {{-0.127f,0.481f,0.471f},{0.7348f,1.0f,0.3632f},2.5f,4.5f,0.4f}, {{0.219f,0.334f,0.036f},{0.7348f,1.0f,0.3632f},2.5f,4.5f,0.4f}, {{-0.557f,0.998f,-0.361f},{0.7348f,1.0f,0.3632f},2.5f,4.5f,0.4f}, {{0.429f,0.867f,-0.356f},{0.7348f,1.0f,0.3632f},2.5f,4.5f,0.4f},
                                                    /*10 SEC-1 BOT     2x lightPoint, green*/    {{0.133f,-0.265f,0.66f},{0.0387f,0.7453f,0.0387f},2.0f,5.0f,0.4f}, {{-0.562f,0.064f,0.66f},{0.0387f,0.7453f,0.0387f},2.0f,5.0f,0.4f},
                                                    /*11 SEC-2 BOT     3x deathSubBurst, warm*/  {{0.185f,0.907f,0.471f},{1.0f,0.8280f,0.6078f},2.0f,0.8f,0.4f}, {{-0.127f,0.481f,0.471f},{1.0f,0.8280f,0.6078f},2.0f,0.8f,0.4f}, {{0.219f,0.334f,0.036f},{1.0f,0.8280f,0.6078f},2.0f,0.8f,0.4f},
                                                    /*12 MAINT BOT     6x deathFlames*/          {{-0.078f,0.37f,0.196f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f}, {{-0.166f,0.183f,0.472f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f}, {{0.011f,-0.054f,0.4f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f}, {{-0.087f,0.185f,-0.396f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f}, {{-0.078f,-0.107f,-0.258f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f},
                                                                                                 {{0.091f,-0.107f,0.182f},{1.0f,0.9217f,0.7123f},2.0f,1.0f,1.0f}, {{0.0f,0.0f,0.0f},{0.9117f,0.9811f,0.9534f},2.5f,1.0f,0.8f}, {{0.0f,0.13f,0.421f},{0.8235294f,0.83748f,1.0f},2.0f,3.0f,0.42f} };
    const u8 aiDeathBurstLightStart[NUM_AI_TYPES] = { [6]=17, [10]=5, [11]=7, [12]=10, [19]=16 };
    for (u8 i=0;i<lightCount;i++) { const AIDeathBurstLight* dl=&aiDeathBurstLights[aiDeathBurstLightStart[npc]+i]; V3 lp=V3Add(World.position[selfIdx],quat_rot_v3(World.rotation[selfIdx],dl->offset)); ai_effect_flash(lp,dl->color,dl->range,dl->intensity,(double)dl->duration); }
}
static void AIDying(u16 i) {
    u16 npcID = World.instances[i].index - 419;
    if (!(World.instances[i].entflags & EF_DYING_SETUP)) {
        World.instances[i].enemy = 0;
        const NPCTable* npc = &npcTable[npcID];
        bool gibs = npcID < NUM_AI_TYPES && npcGibRanges[npcID].first != 0;
        const float deathBurstTimer[NUM_AI_TYPES] = {0.0f,0.0f, 0.1f,0.0f,0.1f,0.1f,0.2f,0.1f,0.1f,0.1f,0.0f,0.45f,0.75f,0.1f,0.0f,0.0f,0.1f,0.224f,1.05f,0.0f,0.1f,0.1f,0.1f,0.2f,0.1f,0.1f,0.1f,0.1f,0.1f};
        float dbt = deathBurstTimer[npcID];
        if (dbt > 0.0f) { World.instances[i].deathBurstFinished = World.pauseRelativeTime + dbt; }
        else if (!(World.instances[i].entflags & EF_DEATH_BURST_DONE)) { SpawnNPCDeathBurst(&World.instances[i]); flag_set(&World.instances[i].entflags, EF_DEATH_BURST_DONE, true); }
        if (!(World.instances[i].entflags & EF_ACT_AS_CORPSE_ONLY) && !(World.instances[i].entflags & EF_TELEPORT_ON_DEATH)) { play_wav(aiSFX[5][npcID],AppliedFXVol(1.0f),World.position[i],true); }
        if (World.instances[i].entflags & EF_TELEPORT_ON_DEATH) { World.instances[i].modelIndex = MAX_MDLS; } else { World.instances[i].hasGrav = !(npcTable[npcID].type == NPCType_Cyber || gibs || npcID == 9 || npcID == 16); }
        flag_set(&World.instances[i].entflags,EF_ASLEEP,false);
        if (!(World.instances[i].entflags & EF_TELEPORT_ON_DEATH)) { World.layer[i] = L_Corpse | L_CorpseSearchable; }
        flag_set(&World.instances[i].entflags,EF_FIRST_SIGHTING,true);
        float deathWait = npc->tTillDead;
        if (gibs && npcID != 18) { float animWait = AIDeathAnimationDuration(&World.instances[i]); if (animWait > deathWait) deathWait = animWait; }
        World.instances[i].tTillDeadFinished = World.pauseRelativeTime + deathWait;
        if (npcID == 16) { World.instances[i].texIndex = 564; World.instances[i].bloodType = BloodType_Mutation; /*npc_invisomut_dead.png*/}
        if (npcID == 23) { World.instances[i].bloodType = BloodType_Leaf; }
        if (World.instances[i].constLight != U16_MAX) { u16 li = World.instances[i].constLight; UpdateLight(li,World.lights[li].pos,World.lights[li].col,World.lights[li].range,0.0f,0.0f,0.0f,0.0f,QUAT_IDENTITY,false,false); if (npcID == 0) { u16 l2 = (u16)(li + 1u); UpdateLight(l2,World.lights[l2].pos,World.lights[l2].col,World.lights[l2].range,0.0f,0.0f,0.0f,0.0f,QUAT_IDENTITY,false,false); } World.instances[i].constLight = U16_MAX; }
        if (npcID == 20) { TextureSequenceStart(i, 48); }
        if (npcID == 14) { World.instances[i].deathAnimationActive = true; World.instances[i].deathAnimationStart = World.pauseRelativeTime; }
        if (World.instances[i].index == 428 || World.instances[i].index == 439) World.velocity[i] = (V3){0.0f,World.velocity[i].y,0.0f}; // Prevent gibs on Exec bot or fake melt on Zero-G mutant from having horizontal movement (looks nicer).
        flag_set(&World.instances[i].entflags, EF_DYING_SETUP, true);
    }
    if (World.instances[i].tTillDeadFinished <= World.pauseRelativeTime) { flag_set(&World.instances[i].entflags,EF_DEAD,true); flag_set(&World.instances[i].entflags,EF_DYING,false); World.instances[i].currentState = AIState_Dead; }
}
static void AIDead(u16 idx) {
    Entity* self = &World.instances[idx];
    flag_set(&World.instances[idx].entflags,EF_ASLEEP,false);    flag_set(&World.instances[idx].entflags,EF_DEAD,true);    flag_set(&World.instances[idx].entflags,EF_DYING,false);    flag_set(&World.instances[idx].entflags,EF_DYING_SETUP,false);    if (World.instances[idx].entflags & EF_DEAD_GIBS_DONE){return;}    flag_set(&World.instances[idx].entflags,EF_DEAD_GIBS_DONE,true);
    u16 npcID = World.instances[idx].index - 419; World.instances[idx].currentState = AIState_Dead; World.layer[idx] = L_Corpse | L_CorpseSearchable;
    if (World.instances[idx].entflags & EF_TELEPORT_ON_DEATH) { World.instances[idx].hasGrav = true; DeleteInstance(idx); /* TeleportAway not yet fully implemented; keep delete for now */ }
    else if (npcTable[npcID].type == NPCType_Cyber) { World.instances[idx].hasGrav = false; DeleteInstance(idx); /* Gib effect: spawn basic debris using deathBurst index if defined */ }
    else if (World.instances[idx].index == 419) { DeleteInstance(idx); } /*Autobomb removes self*/
    else if (npcID < NUM_AI_TYPES && npcGibRanges[npcID].first != 0) {
        NPCGibRange range = npcGibRanges[npcID]; V3 gibPos = World.position[idx]; Quaternion gibRot = World.rotation[idx];
        if (World.instances[idx].index == 437) { float servHalf = (200.0f + -99.0f/*gibs are oriented different from the parent*/) * (PI / 180.0f) * 0.5f; Quaternion servYaw = {0.0f,vsinf(servHalf),0.0f,vcosf(servHalf)}; gibRot = quat_multiply(servYaw,gibRot); V3 servGibMean = {0.0f,0.0f,0.0f}; for (u16 gc = range.first; gc <= range.last; ++gc) { u16 gm = EDefs[gc].modelIndex; servGibMean = V3Add(servGibMean, V3_ScaleByF(V3Add(modelMin[gm], modelMax[gm]), 0.5f)); } servGibMean = V3_ScaleByF(servGibMean, 1.0f / (float)(range.last - range.first + 1)); gibPos = V3_AsubB(gibPos, quat_rot_v3(gibRot, servGibMean)); }
        for (u16 gibConst=range.first;gibConst<=range.last;++gibConst) {
            u16 gib = SpawnDynamicObject(gibConst); if (!EntIdxIsValid(gib) || gib == idx) continue;
            World.position[gib] = gibPos; World.rotation[gib] = gibRot; World.velocity[gib] = (V3){0.0f, World.velocity[idx].y, 0.0f}; World.instances[gib].hasGrav = true; World.instances[gib].cellX = World.instances[idx].cellX; World.instances[gib].cellZ = World.instances[idx].cellZ; World.instances[gib].cellIndex = World.instances[idx].cellIndex; World.layer[gib] = L_Corpse;
            Entity* g = &World.instances[gib];
            if (gibConst == range.primary) { for (i32 s = 0; s < 4; ++s) { g->contents[s] = self->contents[s]; g->custIdx[s] = self->custIdx[s]; self->contents[s] = self->custIdx[s] = -1; } g->lookUpIndex = self->lookUpIndex; g->maxRandomItems = self->maxRandomItems; g->generateContents = false; World.layer[gib] = L_Corpse | L_CorpseSearchable; }
        } DeleteInstance(idx);
    } else { World.layer[idx] = L_Corpse | L_CorpseSearchable; if (ai_has_search_collider(npcID)) { World.instances[idx].health = 50.0f; } World.velocity[idx].x = World.velocity[idx].z = 0.0f; if (World.instances[idx].index != 433) World.instances[idx].hasGrav = true; }
    flag_set(&World.instances[idx].entflags, EF_DEAD_CHECKS_DONE, true);
}
static DamageData SetNPCData(Entity* self, i32 n) { const NPCAttack* a=&npcTable[self->index-419].attack[n==1 ? 0 : n==2 ? 1 : 2]; return (DamageData){.owner=(u16)(self-World.instances),.damage=a->damage,.attackType=a->type}; }
static void ai_apply_damage(DamageData dd, u16 hitIdx) {
    if(!hitIdx || hitIdx >= INSTANCE_CNT || hitIdx >= World.instCount){return;} if(hitIdx == dd.owner){return;} if(!(World.instances[hitIdx].entflags & EF_ACTIVE)){return;} bool hitPlayer = (hitIdx == PLAYER1); dd.isOtherNPC=!hitPlayer && IdxIsNPC(World.instances[hitIdx].index); if (dd.isOtherNPC) { const NPCTable* nt = &npcTable[World.instances[hitIdx].index - 419]; dd.defense = nt->def; } dd.damage = GetDamageTakeAmount(&dd); TakeDamage(hitIdx, dd);
}
static void AIApplyAttackMovement(Entity* self, float speed) {
    u16 eidx = self->enemy; if (!eidx) return; if (self->entflags & EF_ACT_AS_TURRET) { self->currentDestination = ai_sight_pos(self); return; } if (speed <= 0 || self->tranquilizeFinished >= World.pauseRelativeTime) return; self->currentDestination=World.position[eidx]; if(V3_SqDist(ai_sight_pos(self),self->currentDestination)<=AI_STOP_DIST_SQ)return; if(!AIWithinAngleToTarget(self))return;
    AddForce((u16)(self-World.instances),V3_ScaleByF(self->forward,speed),false);
}
static void AITransitionAttackToRun(Entity* self, i32 n) {
    flag_set(&self->entflags,EF_GO_INTO_PAIN,false); self->currentState = AIState_Run; const NPCTable* npc = &npcTable[self->index - 419]; const NPCAttack* a = &npc->attack[n == 1 ? 0 : n == 2 ? 1 : 2]; float* w = n == 1 ? &self->randWaitAtt1Finished : n == 2 ? &self->randWaitAtt2Finished : &self->randWaitAtt3Finished;
    *w = random_range(0.0f,1.0f) < a->waitChance ? World.pauseRelativeTime + random_range(a->waitMin,a->waitMax) : World.pauseRelativeTime;
}
void SpawnTargetingLaser(V3 from, V3 to) { SpawnBeamTrail(167,from,to,(Color){1.0f,0.15f,0.18f,1.0f}); }
void SpawnImpactEffectParticle(u16 prefab, V3 pos, V3 normal) { if (!SpawnImpPart(prefab,pos,normal)) { u16 fx=SpawnDynamicObject(prefab); if(EntIdxIsValid(fx)){World.position[fx]=V3Add(pos,V3_ScaleByF(normal,wfx.hitOffset)); World.rotation[fx]=QuatFromToRotation((V3){0,1,0},normal);} } }
static void ProjectileRaycast(Entity* self, i32 n) {
    if (n < 1 || n > 3){n = 1;} V3 spos = (n == 1) ? ai_sight_pos(self) : ai_gun_pos(self, n); u16 selfIdx=(u16)(self - World.instances); u16 eidx = self->enemy; V3 targ = eidx ? self->targettingPosition : (V3){spos.x + self->forward.x*10.0f,spos.y,spos.z + self->forward.z*10.0f}; V3 dir=(n == 1) ? self->forward : V3_Normalize(V3_AsubB(targ,spos)); float range=npcTable[self->index-419].attack[n-1].range;
    V3 opos = {spos.x + dir.x*0.55f, spos.y + dir.y*0.55f, spos.z + dir.z*0.55f};
    ai_muzzle_particles(self,n);
    RaycastHit hit = Raycast(opos, dir, range, LMASK_NPC_ATTACK); if(!hit.hit){return;} u16 hi = hit.hitInstanceIndex;
    if (hi == selfIdx){return;}
    const NPCTable* npc=&npcTable[self->index-419]; if(npc->attack[n-1].hasLaser)SpawnBeamTrail(166,ai_sight_pos(self),hit.point,(Color){1,1,1,1});
    if (n == 3 && self->index == 427 && eidx) { if (Cheats.showNPC) { DrawLine(ai_sight_pos(self), V3Add(World.position[eidx],World.colliderCenter[eidx]),(Color){1.0f,0.15f,0.18f,0.85f}); } SpawnTargetingLaser(ai_sight_pos(self),V3Add(World.position[eidx],World.colliderCenter[eidx])); } // Targeting laser (Cyborg Elite, attack3)
    DamageData dd = SetNPCData(self,n); dd.attackType=Att_HitS;
    dd.hitpoint=hit.point; dd.attacknormal=dir; dd.impactVelocity=dd.damage; bool hitPlayer=(hi == PLAYER1); if(hitPlayer){dd.impactVelocity *= 0.5f;} dd.isOtherNPC=!hitPlayer && IdxIsNPC(World.instances[hi].index);
    if (hi){ai_apply_damage(dd,hi);} u16 impactCI = GetImpactType(hi); if(impactCI){SpawnImpactEffectParticle(impactCI,hit.point,hit.normal);}
    if (n == 1 && self->index == 428 && hi) { DamageData md = SetNPCData(self,1); md.damage = 11.0f; md.hitpoint = hit.point; md.attacknormal = dir; md.impactVelocity = 11.0f; ai_apply_damage(md,hi); }
}
static void ProjectileLaunched(Entity* self, i32 n) {
    if (n < 1 || n > 3){n = 3;} ai_muzzle_particles(self,n);
    u16 sidx=(u16)(self - World.instances); const NPCTable* npc = &npcTable[self->index - 419]; i32 masterIdx = npc->attack[n-1].projectilePrefab; float launchSpd=npc->attack[n-1].projectileSpeed;
    DamageData dd = SetNPCData(self,n); dd.attackType=Att_Ball;
    V3 spos=n==1?ai_sight_pos(self):ai_gun_pos(self,n); u16 eidx=self->enemy; V3 targ=eidx ? self->targettingPosition : (V3){spos.x + self->forward.x*20.0f,spos.y,spos.z + self->forward.z*20.0f}; V3 dir=V3_Normalize(V3_AsubB(targ,spos)); u16 bb = SpawnDynamicObject(masterIdx>0?masterIdx:370);
    if (!EntIdxIsValid(bb)) bb=SpawnDynamicObject(370); if (!EntIdxIsValid(bb)) return; Entity* proj=&World.instances[bb]; World.layer[bb]=L_NPCBullet; World.position[bb]=spos; proj->forward=dir; World.rotation[bb]=(masterIdx==489 && vabs(dir.y)<0.999f)?quat_look_rotation(dir,(V3){0.0f,1.0f,0.0f}):QuatFromToRotation((V3){0.0f,0.0f,1.0f},dir);
    if (IsLiveGrenade(proj->index)) GrenadeInit(bb); else { proj->damage=dd.damage; proj->strength=dd.penetration; proj->speed=dd.offense; } proj->attackType=dd.attackType; proj->recentMostActivator=sidx; ProjectileEffectImpactInitAfterLoad(bb);
    if (masterIdx == 490) { const PSysDef* r0=PSysTypeGet(154); if (r0) { PSysDef d=*r0; d.pos=World.position[bb]; PSysAddInternal(&d,U16_MAX,bb); } const PSysDef* r1=PSysTypeGet(155); if (r1) { PSysDef d=*r1; d.pos=World.position[bb]; PSysAddInternal(&d,U16_MAX,bb); } }
    V3 shove = V3_ScaleByF(dir, launchSpd); if (World.instances[sidx].hasGrav) { shove.x += World.velocity[sidx].x; shove.z += World.velocity[sidx].z; } World.velocity[bb] = (V3){0}; AddForce(bb,shove,true); flag_set(&proj->entflags,EF_ACTIVE | EF_RIGIDBODY,true);
    if (proj->index == 491) { const PSysDef* root = &particleTypeDefs[158]; PSysDef d = *root; d.pos = World.position[bb]; PSysAddInternal(&d,U16_MAX,bb); const PSysDef* ch = &particleTypeDefs[157]; PSysDef dc = *ch; dc.pos = World.position[bb]; PSysAddInternal(&dc,U16_MAX,bb); }
}
static void AIExplodeAttack(Entity* self) { u16 selfIdx=(u16)(self - World.instances); float radius = npcTable[self->index - 419].attack3Radius; V3 epos = ai_sight_pos(self); DamageData dd = SetNPCData(self, 3); dd.damage = GetDamageTakeAmount(&dd); ApplyImpactForceSphere(&dd, epos, radius, dd.damage * 0.15f); DamageData selfdd = SetNPCData(self, 3); TakeDamage(selfIdx, selfdd); }
static void AIMakeAttack(Entity* self, AttType att, i32 ind) { if (ind < 1 || ind > 3){ind=1;/*Melee hitscan by default.*/} switch (att) { case Att_Melee:ProjectileRaycast(self,ind); break; case Att_HitS: case Att_PjBm:ProjectileRaycast(self,ind); World.fogFac += 1; break; case Att_Ball:ProjectileLaunched(self,ind); World.fogFac += 1; break; default: break; } }
static void AIAttack(Entity* self, i32 slot) {
    if (self->entflags & EF_ASLEEP) { return; }
    u16 sidx = (u16)(self - World.instances); const NPCTable* npc = &npcTable[self->index - 419]; if (slot == 3 && self->index == 427 && self->enemy) { SpawnTargetingLaser(ai_sight_pos(self),V3Add(World.position[self->enemy],World.colliderCenter[self->enemy])); } if (slot == 3 && npc->explodeOnAttack3) { World.fogFac += 5; AIExplodeAttack(self); return; } AIApplyAttackMovement(self, npc->attack[slot-1].speed);
    if (self->gracePeriodFinished < World.pauseRelativeTime && !(self->entflags & EF_SHOT_FIRED)) { flag_set(&self->entflags,EF_SHOT_FIRED,true); float* s_time = slot == 1 ? &self->attack1SoundTime : (slot == 2 ? &self->attack2SoundTime : &self->attack3SoundTime); float tb = npc->attack[slot-1].timeBetween; AttType attack = npc->attack[slot-1].type; if (*s_time < World.pauseRelativeTime) { play_wav(aiSFX[slot + 1][self->index - 419],AppliedFXVol(1.0f),World.position[sidx],true); *s_time=World.pauseRelativeTime + tb; } AIMakeAttack(self,attack,slot); }
    if (Cheats.showNPC) { (slot == 3 && self->enemy) ? (self->index == 427 ? DrawLine(ai_sight_pos(self),World.position[self->enemy],(Color){1.0f, 0.15f, 0.18f, 0.85f}) : self->index == 433 ? DrawLine(ai_sight_pos(self),World.position[self->enemy],(Color){0.96f,1.0f,0.0f,0.88f}) : (void)0) : (void)0; } if (self->attackFinished < World.pauseRelativeTime) AITransitionAttackToRun(self,slot);
}
static void AIFlierMoveToHoverHeight(Entity* self) {
    u16 sidx = (u16)(self - World.instances); const NPCTable* npc = &npcTable[self->index - 419]; if (npc->runSpeed <= 0.0f) return; u16 eidx = self->enemy;
    if (eidx) { self->idealPos = World.position[sidx]; self->idealPos.y = World.position[eidx].y + AI_TARGET_OFFSET_Y; }
    else { V3 sp = ai_sight_pos(self); RaycastHit dn=Raycast(sp,(V3){0,-1,0},npc->sightRange,LMASK_NPC_SIGHT); if (dn.hit) { float dUp=0.0f; if (npc->flightHtIsPerc) { RaycastHit up=Raycast(sp,(V3){0,1,0},npc->sightRange,LMASK_NPC_SIGHT); if (up.hit) dUp=up.distance; } float yH=npc->flightHt * (npc->flightHtIsPerc ? dn.distance + dUp : 1.0f); self->idealPos = dn.point; self->idealPos.y += yH; } else self->idealPos=World.position[sidx]; }
    float dy = self->idealPos.y - World.position[sidx].y, maxV = npc->runSpeed * World.timeScale, vDesired = vclamp(dy * 8.0f, -maxV, maxV);
    AddForce(sidx, (V3){0.0f, (vDesired - World.velocity[sidx].y) * EntMass(sidx), 0.0f}, true);
}
void AIAlert(u16 idx) { if (!World.diffCbt){return;} Entity* self = &World.instances[idx]; AISetEnemy(idx,PLAYER1); self->currentDestination = World.position[PLAYER1]; flag_set(&self->entflags, EF_ENEM_IN_SIGHT, false); }
void AIControllerUpdate(u16 idx) {
    ai_update_effect_lights(); Entity* self=&World.instances[idx]; if(!(self->entflags & EF_ACTIVE)){return;}
    u16 edx=self->index; if(!IdxIsNPC(edx)){return;}
    u16 ndx = edx - 419, eidx = self->enemy;
    const NPCTable* npc = &npcTable[ndx]; bool cyber = npc->type == NPCType_Cyber;
    if (self->currentState != AIState_Dead && self->currentState != AIState_Dying) { World.instances[idx].hasGrav = !(cyber || npc->moveType == AIMoveType_Fly); }
    ai_update_const_light(idx);
    if (self->aiThinkFinished < World.pauseRelativeTime) {
        self->aiThinkFinished = World.pauseRelativeTime + 0.1f;
        if (cyber && HasHealth(idx) && !PSysHasParentEmitter(idx)) AICyberBodyFxSpawn(idx);
        flag_set(&self->entflags,EF_ENEM_IN_SIGHT,AICheckIfPlayerInSight(idx));
        if (eidx && HasHealth(idx)) {
            bool enAlive = cyber ? World.instances[eidx].cyberHealth > 0.0f : World.instances[eidx].health > 0.0f;
            if (!enAlive || (eidx == PLAYER1 && World.invP1.ressurectingFinished > World.pauseRelativeTime)) { if (cyber) self->currentState = AIState_Idle; else { flag_set(&self->entflags, EF_WANDERING, true); self->wanderFinished = World.pauseRelativeTime + random_range(3.0f, 8.0f); self->currentState = AIState_Walk; } self->enemy = 0; self->posCheckFinished = World.pauseRelativeTime; self->lastPosition = World.position[idx]; }
            else AIEnemyInFrontChecks(self,eidx,cyber);
        }
        if ((self->entflags & EF_DYING_SETUP) && self->deathBurstFinished < World.pauseRelativeTime && !(self->entflags & EF_DEATH_BURST_DONE)) { SpawnNPCDeathBurst(self); flag_set(&self->entflags,EF_DEATH_BURST_DONE,true); }
        if (!HasHealth(idx)) { if (!(self->entflags & EF_DYING) && !(self->entflags & EF_DEAD)){flag_set(&self->entflags,EF_DYING,true); self->currentState=AIState_Dying;}else if((self->entflags & EF_DEAD) && self->currentState != AIState_Dead){self->currentState=AIState_Dead;}else if((self->entflags & EF_DYING) && self->currentState != AIState_Dying){self->currentState=AIState_Dying;} }
        switch (self->currentState) { case AIState_Idle:AIIdle(idx); break; case AIState_Walk:AIWalk(idx); break; case AIState_Run:AIRun(idx); break; case AIState_Attack1:AIAttack(self,1); break; case AIState_Attack2:AIAttack(self,2); break; case AIState_Attack3:AIAttack(self,3); break; case AIState_Pain:AIPain(self); break; case AIState_Dying:AIDying(idx); break; case AIState_Dead:AIDead(idx); break; default:AIIdle(idx); break; }
    }
    if (self->currentState == AIState_Dead || self->currentState == AIState_Idle) return;
    if ((self->entflags & EF_ACT_AS_TURRET) && eidx) self->currentDestination = (V3){World.position[eidx].x,World.position[eidx].y + AI_TARGET_OFFSET_Y,World.position[eidx].z}; if (cyber && eidx) self->currentDestination = World.position[eidx];
    V3 toTarget = V3_AsubB(self->currentDestination,ai_sight_pos(self)); if (!cyber) toTarget.y = 0.0f; self->idealTransformForward = V3_Normalize(toTarget); float sqmag = V3_dot(toTarget, toTarget); if (sqmag > 0.000001f || cyber) AIFace(self,self->currentDestination);    if (npc->moveType == AIMoveType_Fly && self->tranquilizeFinished < World.pauseRelativeTime) AIFlierMoveToHoverHeight(self);
}

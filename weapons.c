// weapons.c - Weapon System
#include "common.h"
void ApplyImpactForce(u16,float,V3,V3),ApplyImpactForceWithSound(u16,float,V3,V3),BiomonitorEnergyPulse(float),WeaponFireStartWeaponDip(float); float TakeDamage(u16,DamageData),GetDamageTakeAmount(DamageData*); void KillModeKill(u16); FootStepType GetFootstepTypeForPrefab(int pid);
extern V3 vWepOfs[16]; extern bool editFieldEditing,EditPanelPointerHover();
float delayBetweenShotsForWeapon[16]={1.0f,0.6f,0.5f,0.1f,0.8f,1.6f,0.65f,0.8f,0.6f,0.5f,1.2f,0.9f,0.5f,0.08f,1.1f,0.75f},delayBetweenShotsForWeapon2[16]={1.0f,4.5f,0.5f,0.15f,4.0f,1.6f,0.75f,0.8f,0.6f,0.5f,1.2f,0.9f,0.5f,0.08f,5.0f,0.75f};
float dmgForWep2[16]={160.0f,70.0f,5.0f,22.0f,108.0f,0.0f,0.0f,85.0f,80.0f,33.0f,350.0f,0.0f,0.0f,35.0f,36.0f,15.0f},damageOverloadForWeapon[16]={0.0f,115.0f,0.0f,0.0f,180.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,60.0f,0.0f},energyDrainLowForWeapon[16]={0.0f,3.0f,0.0f,0.0f,5.0f,0.0f,0.0f,0.0f,0.0f,0.0f,13.0f,0.0f,0.0f,0.0f,2.0f,3.0f},energyDrainHiForWeapon[16]={0.0f,15.0f,0.0f,0.0f,30.0f,0.0f,0.0f,0.0f,0.0f,0.0f,130.0f,0.0f,0.0f,0.0f,8.0f,30.0f};
float energyDrainOverloadForWeapon[16]={0.0f,50.0f,0.0f,0.0f,100.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,24.0f,0.0f},penetrationWep[16]={50.0f,25.0f,6.0f,35.0f,35.0f,80.0f,40.0f,30.0f,100.0f,20.0f,0.0f,35.0f,0.0f,40.0f,25.0f,0.0f}, penetrationWep2[16]={70.0f,0.0f,0.0f,32.0f,0.0f,0.0f,0.0f,25.0f,120.0f,30.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f};
static float offenseWep[16]={4.0f,4.0f,2.0f,2.0f,6.0f,5.0f,3.0f,4.0f,4.0f,2.0f,3.0f,6.0f,2.0f,2.0f,3.0f,3.0f},offenseWep2[16]={5.0f,0.0f,3.0f,3.0f,0.0f,0.0f,0.0f,5.0f,5.0f,3.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f},dmgForWep[16]={75.0f,12.0f,15.0f,10.0f,18.0f,150.0f,15.0f,60.0f,45.0f,22.0f,50.0f,185.0f,6.0f,35.0f,6.0f,2.0f};
u8 magazinePitchCountForWeapon[16]={10,0,15,60,0,0,0,12,25,20,0,12,20,50,0,0},magazinePitchCountForWeapon2[16]={8,0,15,60,0,0,0,12,10,20,0,0,0,100,0,0}; i8  wepFogInc[16]={2,0,0,1,0,0,0,3,0,1,0,2,4,2,0,0};
float reloadTime[16]={1.0f,0.8f,1.0f,1.2f,0.8f,0.8f,0.8f,1.3f,1.5f,0.8f,0.8f,1.0f,1.5f,2.0f,0.8f,0.8f},recoilForWeapon[16]={1.3f,0.0f,0.1f,0.2f,0.0f,0.0f,0.0f,1.2f,0.8f,0.5f,1.5f,1.0f,0.9f,0.7f,0.0f,0.1f},driftForWeapon[16]={5.0f,0.0f,15.0f,50.0f,0.0f,0.0f,0.0f,8.0f,3.0f,3.0f,3.0f,12.0f,10.0f,30.0f,0.0f,3.0f};
AttType attTypeWep[16]={Att_HitS,Att_Beam,Att_PjNd,Att_HitS,Att_Beam,Att_MlEg,Att_HitS,Att_HitS,Att_Magn,Att_HitS,Att_PjBm,Att_Ball,Att_HitS,Att_HitS,Att_Beam,Att_Trnq};
// mk3,blaster,dart,flechette,ion,rapier,pipe,magnum,magpulse,pistol,plasma,rail,riot,skorp,sparq,stun
const char* const wepFireSound[16]={"weapons/wmarksman","weapons/wblaster","weapons/wdartgun","weapons/wflechette","weapons/wion","weapons/wlaserrapier_hit","weapons/wpipe_swing","weapons/wmagnum","weapons/wmagpulse","weapons/wpistol","weapons/wplasma","weapons/wrailgun","weapons/wriotgun","weapons/wskorpion","weapons/wsparq","weapons/wstungun"};
u16 wepBHole[16]={518,520,522,521,519,520,522,518,519,521,519,519,523,518,520,520},wepSmoke[16]={506,0,0,509,0,0,0,507,0,510,0,511,512,513,0,0},wepModelIndices[16]={646,638,640,642,643,5748,5728,644,645,650,651,652,654,655,656,657},wepAnimNums[16]={MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM,50,49,MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM,MAXANIM};
static u8 wepClass[16] = {WC_STD,WC_ENERGY,WC_STD,WC_STD,WC_ENERGY,WC_MELEE,WC_MELEE,WC_STD,WC_STD,WC_STD,WC_ENERGY,WC_STD,WC_STD,WC_STD,WC_ENERGY,WC_ENERGY};
float magpulseShotForce = 2.2f, stungunShotForce = 2.2f, railgunShotForce = 5.0f, plasmaShotForce = 1.5f;
WeaponFireCtx wfx = { .hitOffset = 0.16f, .fireDistance = 200.0f, .overheatedPercent = 80.0f, .reloadContainerHome = {0}, .pendingMeleeFinished = 0.0f };
INLINE Quaternion QuatEulerZ(float degZ) { float r = deg2rad(degZ) * 0.5f; return (Quaternion){0.0f,0.0f,vsinf(r),vcosf(r)}; }
INLINE bool WeaponsHaveAnyHeat() { if (Cheats.redbull) {return false;} for (int i=0;i<7;i++) {if (World.invP1.curWepHeat[i] > 0.0f) {return true;}} return false; }
static bool hudHeatTickOn[9];
bool HudHeatTickOn(int i) { return (i >= 0 && i < 9) ? hudHeatTickOn[i] : false; }
void HeatBleedOff() {
    static float heatTickFinished = 0.0f; static const float heatTickTime = 0.50f; if (heatTickFinished >= World.pauseRelativeTime) { return; } World.fogFac--; if (World.fogFac < 0) { World.fogFac = 0; }
    bool usesEnergy = CurrentWeaponUsesEnergy(); if (WeaponsHaveAnyHeat() || usesEnergy) { for (int i=0;i<7;i++) { World.invP1.curWepHeat[i] -= 10.0f; if (World.invP1.curWepHeat[i] <= 0.0f) { World.invP1.curWepHeat[i] = 0.0f; } } if (usesEnergy) { float tempFloat = 10.0f; for (int i=0;i<9;i++) { hudHeatTickOn[i] = World.invP1.curWepHeat[World.invP1.wepCur] >= tempFloat; tempFloat += 10.0f; } } }
    heatTickFinished = World.pauseRelativeTime + heatTickTime;
}
static void Recoil(int wep16) { float s=recoilForWeapon[wep16]; if(s<=0.0f){return;} if(World.instances[PLAYER1].health>0.0f && World.invP1.fatigue>80.0f){s*=2.0f;} s*=0.25f; V3 j={wfx.reloadContainerPos.x - s*0.5f*random_range(-1.0f,1.0f),wfx.reloadContainerPos.y,wfx.reloadContainerHome.z - s}; wfx.reloadContainerPos=(V3){j.x > 999.0f ? 0.0f : j.x, j.y > 999.0f ? 0.0f : j.y, j.z > 999.0f ? 0.0f : j.z }; wfx.recoiling=true; }
static void Recoiling() { if(!wfx.recoiling){return;} float dt = World.dt * World.timeScale; wfx.reloadContainerPos.x+=(wfx.reloadContainerHome.x - wfx.reloadContainerPos.x)*dt; wfx.reloadContainerPos.z+=(wfx.reloadContainerHome.z - wfx.reloadContainerPos.z)*dt; }
void CompleteWeaponChange() {
    if (World.invP1.wepIdxPending == -1) return;
    World.invP1.wepCur = (u8)World.invP1.wepCurPending; World.invP1.weaponIndex = (u16)World.invP1.wepIdxPending; u16 wepIdx = World.invP1.weaponIndex;
    Entity* vwe = &World.instances[World.weaponVModelIndex]; int wep16 = Get16WeaponIndexFromConstIndex((int)wepIdx);
    if (wep16 >= 0) {
        vwe->modelIndex = wepModelIndices[wep16]; if (vwe->modelIndex >= MAX_MDLS) vwe->modelIndex = MAX_MDLS - 1u; vwe->animationNum = wepAnimNums[wep16]; if (vwe->animationNum < MAXANIM) { AnimationClip* idle = &mdlAnimClips[vwe->animationNum][A_IDLE]; vwe->clip = A_IDLE; vwe->frame = idle->frameStart; vwe->modelIndex = idle->frameStartModelIndex; vwe->currentFrameFinished = 0.0; }
        vwe->texIndex = EDefs[wepIdx].texIndex >= MAXTEX ? 0u : EDefs[wepIdx].texIndex; vwe->normIndex = EDefs[wepIdx].normIndex >= MAXTEX ? 0u : EDefs[wepIdx].normIndex; vwe->glowIndex = EDefs[wepIdx].glowIndex >= MAXTEX ? 0u : EDefs[wepIdx].glowIndex; vwe->specIndex = EDefs[wepIdx].specIndex >= MAXTEX ? 0u : EDefs[wepIdx].specIndex; vwe->index = wepIdx;
    } else { vwe->modelIndex = MAX_MDLS; /*hidden; no weapon equipped*/ }
    World.invP1.wepCurPending = World.invP1.wepIdxPending = -1;
}
void CycleWeaponSlot(int dir) { // dir: +1 = next, -1 = prev; dead in cyberspace, only 2 weapons so up is down
    if (World.curLev == LEVEL_CYBERSPACE) { World.invP1.isPulserNotDrill = !World.invP1.isPulserNotDrill; play_wav("hud/changeweapon",AppliedFXVol(1.0f),(V3){0},false);/*changeweapon*/ return; } if (World.invP1.reloadFinished > World.pauseRelativeTime) return; // Dip in progress
    int curSlot = (int)World.invP1.wepCur; int nextSlot = curSlot;
    for (int attempt = 0; attempt < 7; ++attempt) { nextSlot += dir; if (nextSlot < 0) { nextSlot = 6; } if (nextSlot > 6) { nextSlot = 0; } if (nextSlot == curSlot) { break; } int wi = (int)World.invP1.wepInvIndices[nextSlot]; if (wi >= 0 && wi < MAX_ENTS && Get16WeaponIndexFromConstIndex(wi) >= 0) { break; /*Valid weapon*/} } if (nextSlot == curSlot) return;
    int wi = (int)World.invP1.wepInvIndices[nextSlot]; play_wav("hud/changeweapon",AppliedFXVol(1.0f),(V3){0},false);/*changeweapon*/ World.invP1.wepCurPending = (i16)nextSlot; World.invP1.wepIdxPending = (i16)wi; int w16=Get16WeaponIndexFromConstIndex(wi); WeaponFireStartWeaponDip(w16>=0?reloadTime[w16]:0.5f);
}
void UpdateWeaponReloadDip() {
    if (World.invP1.reloadFinished > World.pauseRelativeTime) {
        float elapsed = World.pauseRelativeTime - World.lerpStartTime; World.invP1.reloadLerpValue = (float)(elapsed / (World.invP1.reloadFinished - World.lerpStartTime));
        if (World.invP1.reloadLerpValue >= 0.5f) { /*Reload dip: up*/ World.invP1.reloadLerpValue = (0.5f - (1.0f - World.invP1.reloadLerpValue)) / 0.5f; wfx.targetY = -1.0f * 0.66f * (1.0f - World.invP1.reloadLerpValue); if (wfx.targetY > wfx.reloadContainerHome.y){wfx.targetY = wfx.reloadContainerHome.y;} CompleteWeaponChange(); }
        else { /*Reload dip: down*/ World.invP1.reloadLerpValue = World.invP1.reloadLerpValue / 0.5f; wfx.targetY = wfx.reloadContainerHome.y - 0.66f; wfx.targetY *= World.invP1.reloadLerpValue; }
        wfx.targetY = vclamp(wfx.targetY, -100.0f, 100.0f); wfx.reloadContainerPos = (V3){wfx.reloadContainerPos.x, wfx.targetY, wfx.reloadContainerPos.z};
    } else { wfx.reloadContainerPos = (V3){wfx.reloadContainerPos.x, wfx.reloadContainerHome.y + 0.20f, wfx.reloadContainerPos.z}; }
}
static u16 ImpactParticleType(u16 prefab) {
    static const u16 kTable[] = {13/*bloodsmall*/,15/*bloodsmallgreen*/,16/*bloodsmallyellow*/,14/*bloodtiny*/,21/*camhit*/,23/*drthit*/,U16_MAX,U16_MAX,35/*sparks*/,37/*sparksblue*/,39/*sprqhit*/,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,12/*blstrhit*/,26/*ionhit*/,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,U16_MAX,184/*leafburst*/,185/*mutburst*/,186/*graytationburst*/};
    return (prefab - 721 >= 38) ? U16_MAX : kTable[prefab - 721];
}
static const struct { u16 prefab; u8 type; } impactEffectTypes[] = { { 721, 13 },/*ef_particle_bloodspurtsmall*/ { 722, 14 }, { 722, 15 },/*bloodspurtsmallgreen:tiny,green*/ { 723, 16 },/*bloodspurtsmallyellow*/ { 724, 17 },/*bloodspurttiny*/ { 725, 18 }, { 725, 19 }, { 725, 20 }, { 725, 21 }, { 725, 22 },/*camerahit: Bits,CenterSpatter,DarkBurst,root,CenterSpatter2 */ { 726, 23 },/*darthit*/ { 729, 35 }, { 729, 36 },/*sparkssmall: root,centerburst*/
                                                                     { 730, 37 },/*sparkssmallblue*/ { 731, 39 }, { 731, 40 }, { 731, 41 }, { 731, 42 }, { 731, 43 },/*sparqhit: root,CenterSpatter2,BlueSparksSmall,CenterSpatter,Shockwave*/ { 739, 8 }, { 739, 9 }, { 739, 10 }, { 739, 11 }, { 739, 12 },  /*blasterhit: Shockwave,CenterSpatter,CenterSpatter2,BlueSparksSmall,root*/
                                                                     { 740, 24 }, { 740, 25 }, { 740, 26 }, { 740, 27 }, { 740, 28 },/*ionhit: Shockwave,CenterSpatter,root,BlueSparksSmall,CenterSpatter2*/ };
static const float impactParticleOffset = 0.5f;
bool SpawnImpPart(u16 prefab, V3 pos, V3 normal) {
    u16 type = ImpactParticleType(prefab); const PSysDef* preset = PSysTypeGet(type); if (!preset) { return false; }
    if (V3_dot(normal,V3_AsubB(pos,World.position[PLAYER1])) > 0.0f) { normal = V3_ScaleByF(normal,-1.0f); }
    PSysDef def = *preset; def.pos = V3Add(pos,V3_ScaleByF(normal,impactParticleOffset)); def.rotation = QuatFromToRotation((V3){0,1,0},normal); PSysAddInternal(&def,U16_MAX,U16_MAX);
    for (u32 i=0;i<sizeof(impactEffectTypes)/sizeof(*impactEffectTypes);++i) { if (impactEffectTypes[i].prefab != prefab || impactEffectTypes[i].type == type) { continue; } const PSysDef* cd = PSysTypeGet(impactEffectTypes[i].type); if (!cd) { continue; } PSysDef cdef = *cd; cdef.pos = def.pos; cdef.rotation = def.rotation; PSysAddInternal(&cdef,U16_MAX,U16_MAX); }
    return true;
}
void SpawnBeamTrail(u16 presetType, V3 from, V3 to, Color c) {
    const PSysDef* preset=PSysTypeGet(presetType); if(!preset)return; V3 delta=V3_AsubB(to,from); float dist=V3_Mag(delta); if(dist<0.01f)return; const i32 BEAM_SEGS=8; const float life=0.04f, trailLife=0.40f;
    for (i32 seg=0; seg<BEAM_SEGS; ++seg) {
        PSysDef def=*preset; float f0=(float)seg/(float)BEAM_SEGS; V3 segFrom=V3Add(from,V3_ScaleByF(delta,f0));
        def.pos=segFrom; def.rotation=QuatFromToRotation((V3){0,1,0},V3_Normalize(delta)); def.textures=NULL; def.textureCount=0; def.sizeMin=def.sizeMax=0.0f; def.shapeType=3; def.lifetimeMin=def.lifetimeMax=life; def.trailLifetime=trailLife; def.trailWidthStart=def.trailWidthEnd=0.05f; float segDist=dist/(float)BEAM_SEGS; def.speedMin=def.speedMax=segDist*(2.0f/life); def.velKeys=(const float[]){1,0}; def.velTimes=(const float[]){0,1}; def.velCount=2;
        def.trailColorStart=c; def.trailColorEnd=c; Color colors[16]; for (i32 i=0;i<16;++i) colors[i]=c; def.rampColors=colors; def.emitRate=0.0f; def.burstCount=1; def.duration=life+0.05f; PSysAddInternal(&def,U16_MAX,U16_MAX);
    }
}
static const struct { u16 proj; u8 type; } projectileImpactTypes[] = { { 481, 177 }/* proj_enemshot2: impact_enemshot2 */, { 482, 169 }, { 482, 170 }/* magpulse: magpulse_center, sparks_spits */, { 483, 171 }, { 483, 182 }/* stungun: stungun_impacts, sparkssmall */, { 484, 172 }, { 484, 173 }, { 484, 174 }, { 484, 175 }/* railgun: root, centerumbra, shockwave, smoke */, { 485, 176 }, { 485, 183 }/* plasma: plasmarifle_hit, sparkssmall */,
                                                                       { 486, 181 }, { 486, 173 }, { 486, 182 }, { 486, 174 }/* enemshot6: root, centerumbra, sparkssmall, shockwave */, { 487, 180 }/* enemshot5: the one AlphaBlend emitter in the game */, { 488, 178 }, { 488, 179 }/* enemshot4: root, particle_spits */, { 489, 182 }/* proj_throwingstar: PoolType.SparksSmall */, { 490, 169 }, { 490, 170 }/* magpulsenpc: same pool as 482 */,
                                                                       { 491, 172 }, { 491, 173 }, { 491, 174 }, { 491, 175 }/* railnpc: same pool as 484 */, { 492, 190 }, { 492, 191 }, { 493, 190 }, { 493, 191 }, { 494, 190 }, { 494, 191 }, { 495, 190 }, { 495, 191 }};
static u16 ProjectileImpactParticleType(u16 projectile) { for (u32 i = 0; i < sizeof(projectileImpactTypes)/sizeof(*projectileImpactTypes); ++i) { if (projectileImpactTypes[i].proj == projectile) return projectileImpactTypes[i].type; } return U16_MAX; }
void SpawnProjectileImpactParticles(u16 projectile,V3 pos,V3 normal) {
    u16 type = ProjectileImpactParticleType(projectile); const PSysDef* preset = PSysTypeGet(type); if(!preset)return;
    if (V3_dot(normal,V3_AsubB(pos,World.position[PLAYER1])) > 0.0f) { normal = V3_ScaleByF(normal,-1.0f); }
    PSysDef def = *preset; def.pos = V3Add(pos,V3_ScaleByF(normal,impactParticleOffset)); def.rotation = QuatFromToRotation((V3){0,1,0},normal); PSysAddInternal(&def,U16_MAX,U16_MAX);
    for (u32 i=0;i<sizeof(projectileImpactTypes)/sizeof(*projectileImpactTypes);++i) { if (projectileImpactTypes[i].proj == projectile && projectileImpactTypes[i].type != type) { const PSysDef* cd=PSysTypeGet(projectileImpactTypes[i].type); if (cd) { PSysDef cdef = *cd; cdef.pos = def.pos; cdef.rotation = def.rotation; PSysAddInternal(&cdef,U16_MAX,U16_MAX); } } }
}
static bool DidRayHit(i32 wep16){wfx.tempHitEnt=0xFFFF;float d=driftForWeapon[wep16];V3 dir=ScreenPointToRayPixels(World.instances[PLAYER1].forward,World.instances[PLAYER1].right,random_range(-d,d),random_range(-d,d));RaycastHit h=Raycast(World.position[PLAYER1],dir,wfx.fireDistance,LMASK_PLAYER_ATTACK);wfx.tempHit=h;if(h.hit){wfx.tempHitEnt=h.hitInstanceIndex;return true;}return false;}
static const float bulletHoleSize[6] = {0.06f,0.2f,0.1f,0.04f,0.15f,0.3f};
void CreateStandardImpactMarks(i32 wep16) {
    if (!wfx.tempHit.hit) { return; }
    Entity* e = &World.instances[wfx.tempHit.hitInstanceIndex];
    if ((e->entflags & EF_RIGIDBODY) || IdxIsDoor(e->index) || IdxIsNPC(e->index) || e->index==279/*chunk_screen*/ || e->index==477/*sec_camera*/) { return; }
    V3 pos = V3Add(wfx.tempHit.point, V3_ScaleByF(wfx.tempHit.normal, 0.16f));
    u16 hole = wepBHole[wep16]; u16 markInst = SpawnDynamicObject(hole); if (!EntIdxIsValid(markInst)) { return; }
    World.position[markInst] = pos;
    World.rotation[markInst] = quat_multiply(QuatFromToRotation((V3){0.0f,1.0f,0.0f},V3_ScaleByF(wfx.tempHit.normal,-1.0f)),QuatEulerZ((float)random_range_u32(0u,3u) * 90.0f));
    World.scale[markInst] = V3_ScaleByF((V3){1.0f,1.0f,1.0f}, bulletHoleSize[hole - 518] / 1.28f);
}
void CreateStandardImpactEffects(){if(wfx.tempHitEnt==0xFFFF)return;u16 ent=wfx.tempHitEnt;if(ent>=World.instCount)return;u16 prefab=GetImpactType(ent);if(prefab==0||prefab>=MAX_ENTS)prefab=731;V3 n=wfx.tempHit.hit?wfx.tempHit.normal:(V3){0,1,0};V3 hp=wfx.tempHit.hit?wfx.tempHit.point:World.position[ent];if(V3_dot(n,V3_AsubB(hp,World.position[PLAYER1]))>0.0f){n=V3_ScaleByF(n,-1.0f);}if(SpawnImpPart(prefab,hp,n))return;V3 pos=V3Add(hp,V3_ScaleByF(n,wfx.hitOffset));u16 fx=SpawnDynamicObject(prefab);if(EntIdxIsValid(fx)){World.position[fx]=pos;World.rotation[fx]=QuatFromToRotation((V3){0,1,0},n);}}
static void CreateBeamImpactEffects(i32 wep16) { u16 imp = 731u;/*Cyan sparq*/ if (wep16 == 1) { imp = 739u;/*Red laser (blaster)*/ } else if (wep16 == 4) { imp = 740u;/*Yellow laser (ion)*/ } V3 n = wfx.tempHit.normal; if (V3_dot(n,V3_AsubB(wfx.tempHit.point,World.position[PLAYER1])) > 0.0f) { n = V3_ScaleByF(n,-1.0f); } SpawnImpPart(imp,wfx.tempHit.point,n); u16 fx = SpawnDynamicObject(imp); if (EntIdxIsValid(fx)) { World.position[fx] = wfx.tempHit.point; World.rotation[fx] = QuatFromToRotation((V3){0,1,0},n); } }
static void CreateBeamEffects(i32 wep16) { Color c = (wep16 == 1) ? (Color){1.f,0.18f,0.12f,1.f} : (wep16 == 4) ? (Color){1.f,0.9f,0.15f,1.f} : (Color){0.3f,1.f,1.f,1.f}; V3 p = World.position[PLAYER1]; p.y -= 0.2f; SpawnBeamTrail(166,p,wfx.tempHit.point,c); }
static float DamageForPower(i32 w) { if (World.invP1.overloadEnabled) { return damageOverloadForWeapon[w]; } float d = dmgForWep[w],D = dmgForWep2[w],e = energyDrainLowForWeapon[w],E = energyDrainHiForWeapon[w]; float pct = World.invP1.weaponEnergySetting[w]*0.01f; return (pct*(D/E - d/e) + 3.0f)*(pct*(E - e) + e); } // Slope-of-slopes curve: interpolates damage/energy ratio across energy setting, then scales by interpolated energy drain itself.
void HitScanFire(i32 wep16) {
    u16 ent = wfx.tempHitEnt; bool b = ent != 0xFFFF,isBeam=(wep16 == 1 || wep16 == 4 || wep16 == 14),npc = b && IdxIsNPC(World.instances[ent].index),alt = World.invP1.wepLoadedWithAlternate[World.invP1.wepCur];
    DamageData dd = {.isOtherNPC = npc, .hitpoint = wfx.tempHit.point, .attacknormal = ScreenPointToRay(World.instances[PLAYER1].forward,World.instances[PLAYER1].right), .owner = PLAYER1,.impactVelocity = wep16 == 12 ? 120.0f/*riotgun kicks harder*/ : 80.0f,.attackType=(wep16 == 2 && alt) ? Att_Trnq/*dartgun tranqs*/ : attTypeWep[wep16], .berserkActive = (World.invP1.patchActive & PATCH_BERSERK) != 0 };
    if (isBeam) CreateBeamImpactEffects(wep16); else { CreateStandardImpactEffects(); if (!npc && b && IdxIsGeometry(World.instances[ent].index)) CreateStandardImpactMarks(wep16); }
    float tranq = -1.0f; if (npc && dd.attackType == Att_Trnq){tranq=Tranquilize(ent,3.0f + random_range(0.0f,4.0f),false);} dd.damage=alt ? dmgForWep2[wep16] : (CurrentWeaponUsesEnergy() ? DamageForPower(wep16) : dmgForWep[wep16]); dd.offense=alt ? offenseWep2[wep16] : offenseWep[wep16]; dd.penetration=alt ? penetrationWep2[wep16] : penetrationWep[wep16]; dd.damage = GetDamageTakeAmount(&dd); float dmgFinal = 0.0f;
    if (b && World.instances[ent].health > 0.0f) { dd.damage*=0.8f;/*rebalancing factor*/ dmgFinal=TakeDamage(ent,dd); dd.impactVelocity+=dd.damage; if (npc && !(World.instances[wfx.tempHitEnt].entflags & EF_ASLEEP)) { World.invP1.justFired = World.pauseRelativeTime; } } CreateTargetIDInstance(dmgFinal,ent,tranq);
    if (b && (!dd.isOtherNPC || wep16==12)) { float force=(wep16==12 ? 10.0f : 1.0f)*dd.impactVelocity; if (isBeam) ApplyImpactForce(ent,force,dd.attacknormal,dd.hitpoint); else ApplyImpactForceWithSound(ent,force,dd.attacknormal,dd.hitpoint); } if (isBeam){CreateBeamEffects(wep16);}
}
void MeleeHitUpdate() {
    if (wfx.pendingMeleeFinished <= 0.0f || World.pauseRelativeTime < wfx.pendingMeleeFinished) return;
    wfx.pendingMeleeFinished = 0.0f; i32 wep16 = wfx.pendingMeleeWep16; u16 targ = wfx.pendingMeleeTarget; if (targ == PLAYER1) return; // can't hit self
    DamageData dd = {.isOtherNPC = IdxIsNPC(World.instances[targ].index),.attacknormal = ScreenPointToRay(World.instances[PLAYER1].forward,World.instances[PLAYER1].right),.damage = dmgForWep[wep16],.offense = offenseWep[wep16],.penetration = penetrationWep[wep16],.owner = PLAYER1,.attackType = Att_Melee,.berserkActive = (World.invP1.patchActive & PATCH_BERSERK) != 0};
    if (wfx.pendingMeleeIsRapier) { dd.attackType = Att_MlEg; if (World.invP1.energy < 4.0f) dd.damage = dmgForWep[6]; /*low-energy rapier same dmg as a lead pipe*/}
    dd.damage = GetDamageTakeAmount(&dd); wfx.tempHitEnt = targ;
    CreateStandardImpactEffects(); if (IdxIsGeometry(World.instances[targ].index)) CreateStandardImpactMarks(wep16);
    dd.impactVelocity = 80.0f + dd.damage;
    if (!dd.isOtherNPC && (!wfx.pendingMeleeIsRapier || World.invP1.energy >= 4.0f)) { ApplyImpactForceWithSound(targ,dd.impactVelocity,dd.attacknormal,wfx.tempHit.hit ? wfx.tempHit.point : World.position[targ]); }
    if(!IsDamageable(&World.instances[targ])){
        if (!wfx.pendingMeleeSilent) { if (!wfx.pendingMeleeIsRapier) { FootStepType fstp = GetFootstepTypeForPrefab(World.instances[targ].index); play_wav(FsSound(fstp,FSK_LAND),AppliedFXVol(1.0f),World.position[PLAYER1],false); play_wav(wfx.pendingMeleeHitSnd,AppliedFXVol(0.65f),World.position[PLAYER1],false); }
        else { play_wav(wfx.pendingMeleeHitSnd,AppliedFXVol(1.0f),World.position[PLAYER1],false); } World.invP1.makingNoise = true; World.invP1.noiseFinished = World.pauseRelativeTime + 0.5f; } return;
    }
    float dmgFinal = TakeDamage(targ,dd); CreateTargetIDInstance(dmgFinal,targ,-1.0f);
    if (!wfx.pendingMeleeSilent) {
        World.invP1.makingNoise = true; World.invP1.noiseFinished=World.pauseRelativeTime + 0.5f; BloodType bt = World.instances[targ].bloodType;
        if(bt==BloodType_Red||bt==BloodType_Yellow||bt==BloodType_Green)play_wav(wfx.pendingMeleeFleshSnd, AppliedFXVol(1.0f), (V3){0}, false);else if(wfx.pendingMeleeIsRapier && World.invP1.energy<4.0f)play_wav("destroy/hit2", AppliedFXVol(1.0f), (V3){0}, false);else play_wav(wfx.pendingMeleeHitSnd,AppliedFXVol(1.0f),(V3){0},false);
    }
    if (wfx.pendingMeleeIsRapier) { TakeEnergy(3.666f); BiomonitorEnergyPulse(3.666f); } // 3 hits per energy tick
}
static void SetViewModelMeleeClip(bool isRapier, u8 clip) { u16 wvi = World.weaponVModelIndex; if (wvi == 0 || wvi >= INSTANCE_CNT) return; Entity* vwe = &World.instances[wvi]; vwe->animationNum = isRapier ? 50 : 49; if (clip >= MAX_ANIMCLIPS) return; AnimationClip* c = &mdlAnimClips[vwe->animationNum][clip]; if (c->framerate <= 0 || c->speed <= 0) return; vwe->clip = clip; vwe->frame = c->frameStart; vwe->modelIndex = c->frameStartModelIndex; vwe->currentFrameFinished = 0.0; }
void FireMelee(i32 wep16, bool isRapier, bool silent, const char* hitSnd, const char* missSnd, const char* fleshSnd) {
    wfx.fireDistance = 3.2f; bool hit = DidRayHit(wep16); wfx.fireDistance = 200.0f; u16 t = wfx.tempHitEnt; float dt = World.pauseRelativeTime + (isRapier ? 0.28f : 0.15f);
    if (!hit) {
        V3 p = World.position[PLAYER1], look = V3_Normalize(ScreenPointToRay(World.instances[PLAYER1].forward, World.instances[PLAYER1].right)); bool found = false;
        for (u16 i = INSTS_1ST_IDX; i < World.instCount; i++) {
            Entity *in = &World.instances[i]; if(!(in->entflags & EF_ACTIVE) || in->health <= 0.0f || V3_Dist(World.position[i],p) >= 3.2f || V3_dot(look,V3_Normalize(V3_AsubB(World.position[i],p))) <= 0.666f){continue;}/*outside ~+-48deg cone*/
            t = i; found = true; break;
        }
        if (!found) { if(!silent)play_wav(missSnd,AppliedFXVol(1.0f),World.position[PLAYER1],false); SetViewModelMeleeClip(isRapier, A_ATTACK_MISS); return; }
    }
    SetViewModelMeleeClip(isRapier, A_ATTACK_HIT); wfx.pendingMeleeWep16 = wep16; wfx.pendingMeleeTarget = t; wfx.pendingMeleeIsRapier = isRapier; wfx.pendingMeleeSilent = silent; wfx.pendingMeleeHitSnd = hitSnd; wfx.pendingMeleeFleshSnd = fleshSnd; wfx.pendingMeleeFinished = dt;
}
void FireRapier(i32 wep16) { FireMelee(wep16,true, false,"weapons/wlaserrapier_hit","weapons/wlaserrapier_swing","weapons/wlaserrapier_hit"); }
void FirePipe(i32 wep16)   { FireMelee(wep16,false,false,"weapons/wpipe_hit",       "weapons/wpipe_swing",       "weapons/wpipe_dmg"); }
void FireBeachball(i32 wep16, float shoveForce, u16 prefabID) { // Acts like a beachball for NPC collisions, but a baseball for walls/floor (prevents corner-catching); handled by the projectile's own collider setup.
    u16 ball = SpawnDynamicObject(prefabID); if (!EntIdxIsValid(ball)) return;
    Entity* proj = &World.instances[ball]; u16 wc = World.invP1.wepCur; bool alt = World.invP1.wepLoadedWithAlternate[wc];
    World.layer[ball] = L_PlayerBullets; proj->forward = V3_Normalize(ScreenPointToRay(World.instances[PLAYER1].forward,World.instances[PLAYER1].right));
    proj->damage = alt ? dmgForWep2[wep16] : (CurrentWeaponUsesEnergy() ? DamageForPower(wep16) : dmgForWep[wep16]); proj->strength = alt ? penetrationWep2[wep16] : penetrationWep[wep16]; proj->speed = alt ? offenseWep2[wep16] : offenseWep[wep16]; proj->attackType = attTypeWep[wep16]; proj->recentMostActivator = PLAYER1; ProjectileEffectImpactInitAfterLoad(ball);
    V3 spawn = World.position[PLAYER1];
    World.position[ball] = spawn; World.velocity[ball] = (V3){0}; // clear any stale velocity before the impulse
    AddForce(ball, V3_ScaleByF(proj->forward, shoveForce), true); flag_set(&proj->entflags,EF_ACTIVE | EF_RIGIDBODY,true);
    static const struct {u16 prefab,root,child;} ribbons[] = { {482,154,155}/*proj_magpulse_shot*/, {490,154,155}/*proj_magpulsenpc_shot*/, {485,156,U16_MAX}/*proj_plasmarifle_shot*/, {483,159,U16_MAX}/*proj_stungun_shot*/, {484,158,157}/*proj_rail_shot*/, {491,158,157}/*proj_railnpc_shot*/ };
    for (u32 i=0;i<sizeof(ribbons)/sizeof(*ribbons);++i) { if (ribbons[i].prefab == prefabID) { const PSysDef* root = &particleTypeDefs[ribbons[i].root]; PSysDef d = *root; d.pos = World.position[ball]; PSysAddInternal(&d,U16_MAX,ball); if (ribbons[i].child != U16_MAX) { const PSysDef* ch = &particleTypeDefs[ribbons[i].child]; PSysDef dc = *ch; dc.pos = World.position[ball]; PSysAddInternal(&dc,U16_MAX,ball); } } }
}
void FireCyberBeachball(bool isPulser, float shoveForce, u16 prefabID) { // Same beachball/baseball split, but damage and attack type come from the held cyber software version
    u16 ball = SpawnDynamicObject(prefabID); if (!EntIdxIsValid(ball)) return; Entity* proj = &World.instances[ball]; World.layer[ball] = L_PlayerBullets; proj->forward = V3_Normalize(ScreenPointToRay(World.instances[PLAYER1].forward,World.instances[PLAYER1].right));
    proj->damage = isPulser ? (1.0f + 0.25f * (float)World.invP1.softVersions[SW_PULSER]) : 10.0f * (float)World.invP1.softVersions[SW_DRILL]; proj->strength = proj->speed = 0.0f; proj->attackType = isPulser ? Att_Ball/*ProjectileLaunched*/ : Att_Drill; proj->recentMostActivator = PLAYER1; ProjectileEffectImpactInitAfterLoad(ball);
    World.position[ball] = World.position[PLAYER1]; World.velocity[ball] = (V3){0}; World.rotation[ball] = QuatFromToRotation((V3){0.0f,0.0f,1.0f},proj->forward);
    AddForce(ball, V3_ScaleByF(proj->forward, shoveForce), true); flag_set(&proj->entflags,EF_ACTIVE | EF_RIGIDBODY,true);
}
void FireCyberWeapon() {
    if (World.invP1.waitTilNextFire >= World.pauseRelativeTime) return;
    bool pulser = World.invP1.isPulserNotDrill; if (!(World.invP1.hasSoft & (1u << (pulser ? SW_PULSER : SW_DRILL)))) return; World.shotsFired++; FireCyberBeachball(pulser,pulser ? railgunShotForce : plasmaShotForce,pulser ? 492 : 495); play_wav(pulser ? "weapons/wpulser"/*wpulser*/ : "weapons/wdrill"/*wdrill*/,AppliedFXVol(1.0f),World.position[PLAYER1],false); World.invP1.waitTilNextFire = World.pauseRelativeTime + (pulser ? 0.08f : 0.5f);
    World.invP1.justFired = World.pauseRelativeTime;
}
void FirePlasma(i32 w) { FireBeachball(w,plasmaShotForce,485); }
void FireRailgun(i32 w) { FireBeachball(w,railgunShotForce,484); }
void FireMagpulse(i32 w) { FireBeachball(w,magpulseShotForce,482); }
void FireStungun(i32 w) { FireBeachball(w,stungunShotForce,483); }
typedef void (*FireFn)(i32); FireFn wepSpecialFire[16]={0,0,0,0,0,FireRapier,FirePipe,0,FireMagpulse,0,FirePlasma,FireRailgun,0,0,0,FireStungun};
void FireWeapon(i32 wep16, bool isSilent) {
    if(wep16<0||wep16>15)return;
    if (wep16 != 5 && wep16 != 6){World.invP1.makingNoise=true; World.invP1.noiseFinished = World.pauseRelativeTime + 0.5f;} if (!isSilent&&wepClass[wep16] != WC_MELEE) play_wav(wepFireSound[wep16],AppliedFXVol(1.0f),World.position[PLAYER1],false);
    if (wepClass[wep16]!=WC_MELEE) { const PSysDef* mfp = PSysTypeGet(53/*centerFlash*/); if (mfp) { PSysDef mfd=*mfp;mfd.pos=V3Add(wfx.reloadContainerPos,V3_ScaleByF(World.instances[PLAYER1].forward,0.5f));mfd.lifetimeMin=mfd.lifetimeMax=0.05f; PSysAddInternal(&mfd,U16_MAX,U16_MAX); } }
    bool didHit=false;if(wepSpecialFire[wep16])wepSpecialFire[wep16](wep16);else{didHit=DidRayHit(wep16);if(didHit)HitScanFire(wep16);}if(wepSmoke[wep16]){u16 smk=SpawnDynamicObject(wepSmoke[wep16]);if(EntIdxIsValid(smk)){World.position[smk]=wfx.reloadContainerPos;World.rotation[smk]=World.rotation[PLAYER1];flag_set(&World.instances[smk].entflags,EF_ACTIVE,true);World.instances[smk].tickFinished = World.pauseRelativeTime + 1.0f; } }
    World.fogFac += wepFogInc[wep16]; u16 wc = World.invP1.wepCur;
    if (wepClass[wep16] == WC_ENERGY) { World.invP1.curWepHeat[wc] = World.invP1.overloadEnabled ? 100.0f : vmin(World.invP1.curWepHeat[wc] + World.invP1.weaponEnergySetting[wep16],100.0f); }
    bool wasOverload = World.invP1.overloadEnabled;
    if (wepClass[wep16] != WC_MELEE) {
        if (wepClass[wep16] == WC_ENERGY) {
            if (wasOverload) { World.invP1.overloadEnabled = false; if (!Cheats.bottomless && !Cheats.redbull) { TakeEnergy(energyDrainOverloadForWeapon[wep16]); BiomonitorEnergyPulse(energyDrainOverloadForWeapon[wep16]); } }
            else { float takeEnerg = energyDrainLowForWeapon[wep16] + (World.invP1.weaponEnergySetting[wep16]/100.0f) * (energyDrainHiForWeapon[wep16]-energyDrainLowForWeapon[wep16]); if (!Cheats.bottomless && !Cheats.redbull) { TakeEnergy(takeEnerg); BiomonitorEnergyPulse(takeEnerg); } }
        } else { if (World.invP1.wepLoadedWithAlternate[wc]) { if (!Cheats.bottomless) World.invP1.curMagAmt2[wc]--; } else { if (!Cheats.bottomless) World.invP1.curMagAmt[wc]--; } }
        World.shotsFired++;
    }
    Recoil(wep16);
    if (World.invP1.wepLoadedWithAlternate[wc] || wasOverload) { World.invP1.overloadEnabled = false; World.invP1.waitTilNextFire = World.pauseRelativeTime + delayBetweenShotsForWeapon2[wep16]; } else { World.invP1.waitTilNextFire = World.pauseRelativeTime + delayBetweenShotsForWeapon[wep16]; }
}
static bool pendingAttackWep16Valid = false; static i32  pendingAttackWep16 = -1; void DropHeldItem(); void ResetHeldItem(); void AddItemToInventory(i32 index, i32 custIdx);
extern u16 editModeTestEntityDefinition;
static void KillModeFire(void) {
    RaycastHit hit = Raycast(World.position[PLAYER1], ScreenPointToRay(World.instances[PLAYER1].forward, World.instances[PLAYER1].right), wfx.fireDistance, LMASK_PLAYER_ATTACK);
    if (hit.hit && hit.hitInstanceIndex < World.instCount) { KillModeKill(hit.hitInstanceIndex); }
    play_wav("destroy/explode_minor", AppliedFXVol(1.0f), World.position[PLAYER1], false);
}
void CheckAttackInput() {
    if (!GetKey(23)/*Attack*/) { return; } if (World.Sys_UI.vmailActive) { World.Sys_UI.vmailActive = 0; World.invP1.waitTilNextFire = World.pauseRelativeTime + 0.8f; return;} if (editFieldEditing || EditPanelPointerHover()) { return; }
    if (Cheats.killmode) {
        if (World.Sys_UI.mouseClickHeldOverGUI || World.uiIsBlocking || World.Sys_UI.fullMapOpen[0] || World.Sys_UI.fullMapOpen[1]) { return; }
        if (World.invP1.waitTilNextFire < World.pauseRelativeTime) { World.invP1.waitTilNextFire = World.pauseRelativeTime + 1.0f; KillModeFire(); }
        return;
    }
    if (World.curLev == LEVEL_CYBERSPACE) { FireCyberWeapon(); return; }
    if (Cheats.editMode && Cheats.editSubMode==1){World.invP1.holdingObject = true; World.invP1.heldObjIdx = editModeTestEntityDefinition;}
    if (World.invP1.holdingObject && !World.Sys_UI.mouseClickHeldOverGUI) { if (!World.uiIsBlocking) { if (FrobHeldItemIntoPanel(World.position[PLAYER1],World.instances[PLAYER1].forward,World.instances[PLAYER1].right)) { return; } DropHeldItem(); return; } AddItemToInventory(World.invP1.heldObjIdx,World.invP1.heldObjCustIdx); ResetHeldItem(); return; }
    i32 w = Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex);
    if (w == -1 || World.Sys_UI.mouseClickHeldOverGUI){return; /*No weapon*/}
    if (World.invP1.waitTilNextFire < World.pauseRelativeTime && World.invP1.reloadFinished < World.pauseRelativeTime) { pendingAttackWep16 = w; pendingAttackWep16Valid = true; }
}
void CheckUIStateAndAttack() {
    if (!pendingAttackWep16Valid) return;
    int wepdex = pendingAttackWep16; pendingAttackWep16Valid = false; if (World.uiIsBlocking || World.invP1.holdingObject || World.Sys_UI.mouseClickHeldOverGUI || World.invP1.reloadFinished >= World.pauseRelativeTime || World.invP1.waitTilNextFire >= World.pauseRelativeTime || World.Sys_UI.fullMapOpen[0] || World.Sys_UI.fullMapOpen[1]) return;
    World.invP1.justFired = World.pauseRelativeTime; if (wepClass[wepdex] == WC_MELEE) { FireWeapon(wepdex,false); return; } u16 wc = World.invP1.wepCur;
    if (wepClass[wepdex] == WC_ENERGY) {
        if (World.invP1.energy > 0.0f || Cheats.bottomless || Cheats.redbull) { if(World.invP1.curWepHeat[wc]>wfx.overheatedPercent && !Cheats.bottomless && !Cheats.redbull){play_wav("weapons/noammo",AppliedFXVol(1.0f),(V3){0},false);/*noammo*/ World.invP1.waitTilNextFire=World.pauseRelativeTime + 0.8f; CenterStatusPrint("%s",Sys_Text.stringTable[11]);} else { FireWeapon(wepdex,false); } } else { CenterStatusPrint("%s", Sys_Text.stringTable[207]); } return;
    }
    u16 amount = World.invP1.wepLoadedWithAlternate[wc] ? World.invP1.curMagAmt2[wc] : World.invP1.curMagAmt[wc];
    if (amount > 0 || Cheats.bottomless) { FireWeapon(wepdex,false); } else {play_wav("weapons/noammo",AppliedFXVol(1.0f),(V3){0},false);/*noammo*/ World.invP1.waitTilNextFire = World.pauseRelativeTime + 0.8f; }
}
void Unload(bool isSilent) {
    if (World.invP1.weaponIndex >= 0x8000) return; int wep16 = Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex); if (wep16 < 0 || wepClass[wep16] == WC_MELEE) return;
    u16 wc = World.invP1.wepCur; if (World.invP1.wepLoadedWithAlternate[wc]) { World.invP1.wepAmmoSecondary[wep16] += World.invP1.curMagAmt2[wc]; World.invP1.curMagAmt2[wc] = 0; } else { World.invP1.wepAmmo[wep16] += World.invP1.curMagAmt[wc]; World.invP1.curMagAmt[wc] = 0; } if (!isSilent) play_wav("weapons/wreload",AppliedFXVol(1.0f), (V3){0}, false); // wreload
}
static void LoadAmmoType(bool alt,bool isSilent) {
    int wep16 = Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex); u16 wc = World.invP1.wepCur; u8* mag = alt ? &World.invP1.curMagAmt2[wc] : &World.invP1.curMagAmt[wc]; u32* ammo = alt ? &World.invP1.wepAmmoSecondary[wep16] : &World.invP1.wepAmmo[wep16]; u8 cap = alt ? magazinePitchCountForWeapon2[wep16] : magazinePitchCountForWeapon[wep16];
    if (World.invP1.wepLoadedWithAlternate[wc]==alt) { if (*mag == cap) { CenterStatusPrint("%s",Sys_Text.stringTable[191]); return; } if (*mag == *ammo) { CenterStatusPrint("%s",Sys_Text.stringTable[535]); return; } }
    Unload(true); World.invP1.wepLoadedWithAlternate[wc] = alt; *mag = *ammo >= cap ? cap : (u8)*ammo; *ammo -= *mag; if (!isSilent) { play_wav(wep16 == 0 || wep16 == 3 ? "weapons/wlocknload" : "weapons/wreload",AppliedFXVol(1.0f),(V3){0},false); }
    World.invP1.reloadFinished = World.pauseRelativeTime + reloadTime[wep16]; World.lerpStartTime = World.pauseRelativeTime; wfx.reloadContainerPos = wfx.reloadContainerHome;
}
void ReloadSecret(bool isSilent) {
    int w=Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex); if (w<0) return; if (wepClass[w]==WC_MELEE || wepClass[w]==WC_ENERGY) { CenterStatusPrint("%s",Sys_Text.stringTable[wepClass[w]==WC_MELEE ? 315 : 538]); return; }
    u16 wc=World.invP1.wepCur; bool alt=World.invP1.wepLoadedWithAlternate[wc];
    if ((alt ? World.invP1.curMagAmt2[wc] : World.invP1.curMagAmt[wc])==(alt ? magazinePitchCountForWeapon2[w] : magazinePitchCountForWeapon[w])) { CenterStatusPrint("%s",Sys_Text.stringTable[191]); return; }
    if (!(alt ? World.invP1.wepAmmoSecondary[w] : World.invP1.wepAmmo[w])) { if (!(alt ? World.invP1.wepAmmo[w] : World.invP1.wepAmmoSecondary[w])) { CenterStatusPrint("%s",Sys_Text.stringTable[305]); return; } CenterStatusPrint("%s",Sys_Text.stringTable[192]); alt=!alt; }
    LoadAmmoType(alt,isSilent);
}
void CheckReloadInput() {
    if (World.invP1.reloadFinished >= World.pauseRelativeTime || !GetKeyPressed(27)/*Reload*/ || (int)World.invP1.wepCur < 0) return; if (Sys_Settings.QuickReloadWeapons) { ReloadSecret(false); return; } int wep16 = Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex); if (wep16 < 0) return;
    u16 wc = World.invP1.wepCur; bool alt = World.invP1.wepLoadedWithAlternate[wc]; if (alt ? (World.invP1.curMagAmt2[wc] <= 0 || World.invP1.wepAmmoSecondary[wep16] <= 0) : (World.invP1.curMagAmt[wc] <= 0 || World.invP1.wepAmmo[wep16] <= 0)) ReloadSecret(false); else Unload(false);
}
void ActualChangeAmmoType() {
    int wep16 = Get16WeaponIndexFromConstIndex(World.invP1.weaponIndex); if (wep16 < 0) {return;}  if (wepClass[wep16] == WC_MELEE) { CenterStatusPrint("%s", Sys_Text.stringTable[315]); return; }
    if (wepClass[wep16] == WC_ENERGY) { u16 wc = World.invP1.wepCur; if (World.invP1.curWepHeat[wc] > 25.0f) { CenterStatusPrint("%s", Sys_Text.stringTable[12]); return; } if (World.invP1.overloadEnabled) { CenterStatusPrint("%s", Sys_Text.stringTable[13]); World.invP1.overloadEnabled = false; } else { CenterStatusPrint("%s", Sys_Text.stringTable[17]); World.invP1.overloadEnabled = true; } return; }
    u16 wc = World.invP1.wepCur;
    if (World.invP1.wepLoadedWithAlternate[wc]) { if (World.invP1.wepAmmo[wep16] > 0         ) { World.invP1.wepLoadedWithAlternate[wc] = false; World.invP1.wepAmmoSecondary[wep16] += World.invP1.curMagAmt2[wc]; World.invP1.curMagAmt2[wc] = 0; LoadAmmoType(false,false); } else { CenterStatusPrint("%s", Sys_Text.stringTable[535]); } }
    else                                        { if (World.invP1.wepAmmoSecondary[wep16] > 0) { World.invP1.wepLoadedWithAlternate[wc] =  true; World.invP1.wepAmmo[wep16]          += World.invP1.curMagAmt[wc];  World.invP1.curMagAmt[wc]  = 0; LoadAmmoType( true,false); } else { CenterStatusPrint("%s", Sys_Text.stringTable[535]); } }
}
void WeaponsUpdate() { HeatBleedOff(); if (World.fogFac > 255) {World.fogFac = 255;} UpdateWeaponReloadDip(); Recoiling(); CheckAttackInput(); CheckUIStateAndAttack(); CheckReloadInput(); if (GetKeyPressed(33)/*Change ammot type*/){ActualChangeAmmoType();} MeleeHitUpdate(); }

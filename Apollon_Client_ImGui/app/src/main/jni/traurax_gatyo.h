#pragma once
#include "ModuleBase/Module.h"
#include "Vec2.h"
#include <vector>
#include <random>
#include <map>
#include <deque>
#include <cstdint>
#include <cstdlib>
#include <mutex>

// Helpers del port: en este cliente el Actor no expone stateVector/aabbShape/
// rotation como miembros; GatoAuraX (gatoaurax_gatyo.h, incluido antes en
// main.cpp) ya traduce esos componentes con GaxPos/GaxVel/GaxAABB/GaxYaw.
static Vec3<float> trV3(const GaxV3& v) { return Vec3<float>(v.x, v.y, v.z); }

// TR Aura X — puerto de Gatyo
// Preserva modos: 0 None, 1 Instant, 2 Linear, 3 Smooth, 4 Sigmoid, 5 Bezier, 6 Humanized, 7 Alpha, 8 Cubic, 9 Sine, 10 Spring, 11 Adaptive, 12 FrontSmooth, 13 Aegis, 14 Ragnarok, 15 Fenrir, 16 Eclipse

// Globals para settings y estado
static int trTargetMode = 0;
static float trAuraRange = 20.f;
static float trWallRange = 3.f;
static bool trIncludeMobs = false;
static bool trHurtTimeCheck = false;
static bool trEatStop = true;
static int trInterval = 0;
static int trHitType = 0;
static int trHitChance = 100;
static int trHitAttempts = 1;
static int trMaxMultiTargets = 4;
static bool trPacketAttack = true;
static bool trSwingAfterAttack = true;
static int trAutoWeaponMode = 0;
static bool trCaCompatibility = true;
static int trRotMode = 3;
static int trRotTarget = 2;
static float trRotSpeed = 360.f;
static float trSmoothness = 0.55f;
static float trBezierBend = 0.35f;
static float trNoiseAmount = 1.2f;
static float trNoiseFrequency = 1.7f;
static float trSpringDamp = 0.55f;
static bool trGcdLock = true;
static float trGcdStep = 0.15f;
static float trAlphaBoxX = 0.15f;
static float trAlphaBoxY = 0.05f;
static int trAlphaCornerTicks = 2;
static float trFsReach = 3.f;
static float trFsOrbitRadius = 0.9f;
static float trFsOrbitSpeed = 3.f;
static float trFsPhaseMul = 1.f;
static float trFsSwayRadius = 1.f;
static float trFsPredictK = 0.125f;
static float trFsLeadX = 2.5f;
static float trFsSmoothness = 0.55f;
static float trAgSmooth = 0.1f;
static float trAgMaxStep = 15.f;
static float trAgMinStep = 1.f;
static float trAgAmpCap = 0.35f;
static float trAgGravity = 0.08f;
static float trAgDrag = 0.91f;
static float trAgOscCap = 0.7f;
static bool trAgNoVertical = false;
static float trAnubisAimHeight = 0.80f;
static int trAimPoint = 0;
static float trAimHeightOffset = 0.f;
static bool trPrediction = true;
static int trPredictionTicks = 2;
static bool trRandomize = false;
static float trRandomAmount = 3.f;
static bool trPacketCrit = false;
static float trCritVelocity = 0.11f;
static bool trRender = true;
static float trRingRadius = 0.62f;
static bool trRingFade = true;
static float trRingFadeOpacity = 55.f;
static float trAnimSpeed = 45.f;
static float trRenderColor[4] = { 200/255.f, 162/255.f, 255/255.f, 1.f };

// Variables de estado
static bool trShouldRot = false;
static bool trPerFrameAim = true;
static Actor* trLastTarget = nullptr;
static std::mutex trMutex;
static std::string trStatusTarget = "";
static std::string trStatusMode = "";

// Trackers para modos Ragnarok, Fenrir, Eclipse (modos 14-16)
// Basado en AnubisAuraXRots.cpp CounterTracker
struct TrCounterTracker {
    Actor* lastActor = nullptr;
    int tick = 0;
    float prevFeetX = 0.f, prevFeetY = 0.f, prevFeetZ = 0.f;
    float prevStepX = 0.f, prevStepY = 0.f, prevStepZ = 0.f;
    float velEmaX = 0.f, velEmaY = 0.f, velEmaZ = 0.f;
    float accEmaX = 0.f, accEmaY = 0.f, accEmaZ = 0.f;
    float prevBearing = 0.f;
    bool hasPrev = false;
    
    float oscAxisX = 1.f, oscAxisZ = 0.f;
    float flipPeriod = 0.f;
    int lastFlipTick = -100;
    int flipTicks[8] = { -100, -100, -100, -100, -100, -100, -100, -100 };
    int flipHead = 0;
    
    float lastHeading = 0.f;
    float turnRate = 0.f;
    bool headingValid = false;
    
    void reset() {
        lastActor = nullptr;
        tick = 0;
        prevFeetX = prevFeetY = prevFeetZ = 0.f;
        prevStepX = prevStepY = prevStepZ = 0.f;
        velEmaX = velEmaY = velEmaZ = 0.f;
        accEmaX = accEmaY = accEmaZ = 0.f;
        prevBearing = 0.f;
        hasPrev = false;
        oscAxisX = 1.f; oscAxisZ = 0.f;
        flipPeriod = 0.f; lastFlipTick = -100;
        flipHead = 0;
        for (int i = 0; i < 8; i++) flipTicks[i] = -100;
        lastHeading = 0.f; turnRate = 0.f; headingValid = false;
    }
};
static TrCounterTracker g_trRagnarok;
static TrCounterTracker g_trFenrir;
static TrCounterTracker g_trEclipse;


static float trNoisePhase = 0.f;
static float trNoisePhase2 = 0.f;
static Vec2<float> trRotVel = {0, 0};
static Vec2<float> trRandomOffset = {0, 0};
static std::map<Actor*, float> trFsYawMap;
static int trAlphaTick = 0;
static Vec2<float> trCurRot = {0, 0};
static Vec2<float> trDestRot = {0, 0};
static Vec2<float> trAppliedRot = {0, 0};
static float trHeadYaw = 0.f;

// Items para MS_REGISTER
static const MsItem kTrAuraXItems[] = {
    MsLabel("General|General"),
    MsEnum("trTargetMode", &trTargetMode, "Closest;Health;FOV", "Target|Target", "Como se elige el objetivo.|How to pick the target."),
    MsFloat("trRange", &trAuraRange, 3.f, 150.f, "Range|Range", "Alcance de ataque.|Attack range."),
    MsFloat("trWallRange", &trWallRange, 0.f, 150.f, "WallRange|WallRange", "Alcance a traves de paredes.|Attack range through walls."),
    MsBool("trIncludeMobs", &trIncludeMobs, "Mobs|Mobs", "Atacar mobs.|Attack mobs."),
    MsBool("trHurtTimeCheck", &trHurtTimeCheck, "HurtTime Check|HurtTime Check", "No atacar en hurt time.|Don't attack if in hurt time."),
    MsBool("trEatStop", &trEatStop, "EatStop|EatStop", "Pausa al comer.|Pause while eating."),
    
    MsLabel("Attack|Attack"),
    MsInt("trInterval", &trInterval, 0, 20, "Delay|Delay", "Delay entre ataques.|Attack delay."),
    MsEnum("trHitType", &trHitType, "Single;Multi", "HitType|HitType", "Tipo de ataque.|Attack type."),
    MsInt("trHitChance", &trHitChance, 0, 100, "HitChance|HitChance", "Probabilidad de acertar.|Hit chance."),
    MsInt("trHitAttempts", &trHitAttempts, 1, 20, "Hit Attempts|Hit Attempts", "Intentos por tick.|Attempts per tick."),
    MsBool("trPacketAttack", &trPacketAttack, "Packet|Packet", "Atacar con paquetes.|Attack with packets."),
    MsBool("trSwingAfterAttack", &trSwingAfterAttack, "Swing|Swing", "Animar brazo.|Swing arm."),
    MsEnum("trAutoWeapon", &trAutoWeaponMode, "None;Switch;Spoof;Full", "AutoWeapon|AutoWeapon", "Cambio de arma.|Weapon switch."),
    MsBool("trCaCompatibility", &trCaCompatibility, "CrystalSync|CrystalSync", "Esperar AutoCrystal.|Wait for AC."),
    
    MsLabel("Rotation Engine|Rotation Engine"),
    MsEnum("trRotMode", &trRotMode, "None;Instant;Linear;Smooth;Sigmoid;Bezier;Humanized;Alpha;Cubic;Sine;Spring;Adaptive;FrontSmooth;Aegis;Ragnarok;Fenrir;Eclipse", "Rotations|Rotations", "Motor de rotacion.|Rotation engine."),
    MsEnum("trRotTarget", &trRotTarget, "Head;Body;Both;Silent", "Rot Target|Rot Target", "Que rotar.|What to rotate."),
    MsFloat("trRotSpeed", &trRotSpeed, 30.f, 1440.f, "Rot Speed|Rot Speed", "Velocidad de giro.|Rotation speed."),
    MsFloat("trSmoothness", &trSmoothness, 0.05f, 1.f, "Smoothness|Smoothness", "Suavizado.|Smoothing."),
    MsFloat("trBezierBend", &trBezierBend, 0.f, 1.5f, "Bezier Bend|Bezier Bend", "Curvatura Bezier.|Bezier bend."),
    MsFloat("trNoiseAmount", &trNoiseAmount, 0.f, 8.f, "Noise|Noise", "Wobble.|Wobble."),
    MsFloat("trNoiseFrequency", &trNoiseFrequency, 0.2f, 8.f, "Noise Freq|Noise Freq", "Freq wobble.|Wobble freq."),
    MsFloat("trSpringDamp", &trSpringDamp, 0.f, 1.f, "Spring Damp|Spring Damp", "Rigidez muelle.|Spring stiffness."),
    MsBool("trGcdLock", &trGcdLock, "GCD Lock|GCD Lock", "Cuantizar.|Quantize."),
    MsFloat("trGcdStep", &trGcdStep, 0.01f, 1.f, "GCD Step|GCD Step", "Pasos raton.|Mouse steps."),
    
    MsLabel("Aim|Aim"),
    MsEnum("trAimPoint", &trAimPoint, "Center;Eyes;Upper Body;Nearest", "Aim Point|Aim Point", "Punto de mira.|Aim point."),
    MsFloat("trAimHeightOffset", &trAimHeightOffset, -0.5f, 1.f, "Aim Height|Aim Height", "Offset vertical.|Vertical offset."),
    MsBool("trPrediction", &trPrediction, "Prediction|Prediction", "Predecir.|Predict."),
    MsInt("trPredictionTicks", &trPredictionTicks, 0, 10, "Prediction Ticks|Prediction Ticks", "Ticks prediccion.|Prediction ticks."),
    MsBool("trRandomize", &trRandomize, "Randomize|Randomize", "Aleatorio.|Randomize."),
    MsFloat("trRandomAmount", &trRandomAmount, 0.f, 15.f, "Random Amount|Random Amount", "Grados aleatorios.|Random degrees."),
    
    MsLabel("Crits|Crits"),
    MsBool("trPacketCrit", &trPacketCrit, "Packet Crit|Packet Crit", "Critico paquetes.|Packet crit."),
    MsFloat("trCritVelocity", &trCritVelocity, -1.f, 1.f, "Crit Velocity|Crit Velocity", "Velocity crit.|Crit velocity."),
    
    MsLabel("Render|Render"),
    MsBool("trRender", &trRender, "Render|Render", "Dibujar cadenas.|Draw chains."),
    MsFloat("trRingRadius", &trRingRadius, 0.3f, 2.f, "Radius|Radius", "Radio anillo.|Ring radius."),
    MsBool("trRingFade", &trRingFade, "Fade|Fade", "Degradado.|Fade."),
    MsFloat("trRingFadeOpacity", &trRingFadeOpacity, 0.f, 100.f, "Fade Opacity|Fade Opacity", "Opacidad.|Opacity."),
    MsFloat("trAnimSpeed", &trAnimSpeed, 5.f, 200.f, "Anim Speed|Anim Speed", "Velocidad anim.|Anim speed."),
    MsColor("trRenderColor", trRenderColor, "Color|Color")
};

// Declaracion de status callback
static std::string TrAuraXStatusText() {
    std::lock_guard<std::mutex> lock(trMutex);
    if (!trShouldRot) return "";
    return trStatusMode + " [" + trStatusTarget + "]";
}

// Registro del modulo
MS_REGISTER(traurax, kTrAuraXItems, TrAuraXStatusText);

// Implementaciones del motor de rotación
#include <cmath>
#include <algorithm>

namespace TrAuraXRots {
    // Math helpers
    constexpr float kRadToDeg = 57.295776f;
    constexpr float kPi = 3.14159265f;

    inline float wrap180f(float a) {
        while (a > 180.0f) a -= 360.0f;
        while (a < -180.0f) a += 360.0f;
        return a;
    }
    
    inline float wrap90f(float p) {
        while (p > 90.0f) p -= 180.0f;
        while (p < -90.0f) p += 180.0f;
        return p;
    }

    inline float yawDelta(float from, float to) {
        float d = to - from;
        while (d > 180.0f) d -= 360.0f;
        while (d < -180.0f) d += 360.0f;
        return d;
    }

    // Estructura de contexto para las rotaciones
    struct TrRotCtx {
        Vec2<float>* rotOut = nullptr;
        float* headYaw = nullptr;
        float aimHeight = 0.80f;
    };

    struct AgOsc {
        float pos = 0, f1 = 0, f2 = 0;
        float w0 = 0, w1 = 0, w2 = 0;
    };

    struct AgState {
        Actor* lastTarget = nullptr;
        AgOsc rx, ry, rz;
        float latRing[32] = {0};
        int latHead = 0, latCount = 0;
        float lastTargetYaw = 0;
        int hurtCountA = 0, hurtCountB = 0;
        uint16_t prevHurtT = 0, prevHurtLp = 0;
        float mult = 1.0f, hitFactor = 1.0f;
        std::deque<uint8_t> hitRing;
        Vec2<float> agRot;
        bool agHasRot = false;
        void reset() {
            lastTarget = nullptr;
            rx = ry = rz = {0};
            for(int i=0; i<32; i++) latRing[i] = 0;
            latHead = latCount = 0;
            lastTargetYaw = 0;
            hurtCountA = hurtCountB = 0;
            prevHurtT = prevHurtLp = 0;
            mult = 1.0f; hitFactor = 1.0f;
            hitRing.clear();
            agRot = Vec2<float>(0.f, 0.f);
            agHasRot = false;
        }
    };
    static AgState g_trAg;
    
    inline void writeRot(TrRotCtx& c, float dx, float dy, float dz) {
        double d2 = (double)dx * (double)dx + (double)dy * (double)dy + (double)dz * (double)dz;
        float dist = (float)std::sqrt(d2);
        if (dist <= 0.001f) return;
        float ratio = std::clamp(dy / dist, -1.0f, 1.0f);
        float pitch = wrap90f(std::asin(ratio) * -kRadToDeg);
        float yaw = wrap180f(-std::atan2(dx, dz) * kRadToDeg);
        if (!std::isfinite(pitch) || !std::isfinite(yaw)) return;
        *c.rotOut = Vec2<float>(pitch, yaw);
        if (c.headYaw) *c.headYaw = yaw;
    }

    // --- Anubis (Ragnarok, Fenrir, Eclipse) Logic ---
    // Basado en AnubisAuraXRots.cpp (Vec3 tracker, Eigen-Axis zigzag, CTRV turnRate, BypassFly detector)
    struct AnubisTracker {
        Actor* lastActor = nullptr;
        int tick = 0;
        Vec3<float> prevFeet{ 0.f, 0.f, 0.f };
        Vec3<float> prevStep{ 0.f, 0.f, 0.f };
        Vec3<float> velEma{ 0.f, 0.f, 0.f };
        Vec3<float> accEma{ 0.f, 0.f, 0.f };
        float prevBearing = 0.f;
        bool hasPrev = false;
        float oscAxisX = 1.f, oscAxisZ = 0.f;
        float flipPeriod = 0.f;
        int lastFlipTick = -100;
        int flipTicks[8] = { -100, -100, -100, -100, -100, -100, -100, -100 };
        int flipHead = 0;
        float lastHeading = 0.f;
        float turnRate = 0.f;
        bool headingValid = false;
        void reset(Actor* a) {
            lastActor = a;
            tick = 0;
            prevFeet = Vec3<float>(0.f, 0.f, 0.f);
            prevStep = Vec3<float>(0.f, 0.f, 0.f);
            velEma = Vec3<float>(0.f, 0.f, 0.f);
            accEma = Vec3<float>(0.f, 0.f, 0.f);
            prevBearing = 0.f;
            hasPrev = false;
            oscAxisX = 1.f; oscAxisZ = 0.f;
            flipPeriod = 0.f; lastFlipTick = -100;
            for (int i = 0; i < 8; i++) flipTicks[i] = -100;
            flipHead = 0;
            lastHeading = 0.f; turnRate = 0.f; headingValid = false;
        }
    };
    static AnubisTracker g_trRagnarok, g_trFenrir, g_trEclipse;

    static bool updateAndPredict(AnubisTracker& tr, Actor* target, LocalPlayer* lp, Vec3<float>& outPredFeet, float& outW, float& outH, Vec3<float>& outEye) {
        if (!target || !lp) return false;
        if (tr.lastActor != target) tr.reset(target);
        tr.tick++;

        outEye = trV3(GaxPos(lp));
        const GaxBox& bb = GaxAABB(target);
        outW = std::max(0.2f, bb.upper.x - bb.lower.x);
        outH = std::max(0.5f, bb.upper.y - bb.lower.y);

        Vec3<float> feetNow((bb.lower.x + bb.upper.x) * 0.5f, bb.lower.y, (bb.lower.z + bb.upper.z) * 0.5f);
        Vec3<float> svVel = trV3(GaxVel(target));

        // Paso limpio (si stateVector->velocity viene en cero en jugadores remotos, usamos delta de AABB)
        Vec3<float> step = svVel;
        if (tr.hasPrev) {
            Vec3<float> dPos(feetNow.x - tr.prevFeet.x, feetNow.y - tr.prevFeet.y, feetNow.z - tr.prevFeet.z);
            float svMag2 = svVel.x * svVel.x + svVel.y * svVel.y + svVel.z * svVel.z;
            float dpMag2 = dPos.x * dPos.x + dPos.y * dPos.y + dPos.z * dPos.z;
            if (svMag2 < 0.0001f && dpMag2 < 25.0f) {
                step = dPos;
            }
            if (dpMag2 > 36.0f) {
                tr.reset(target);
                tr.hasPrev = true;
                tr.prevFeet = feetNow;
                outPredFeet = feetNow;
                return true;
            }
        }

        float spH = std::sqrt(step.x * step.x + step.z * step.z);
        float prevSpH = std::sqrt(tr.prevStep.x * tr.prevStep.x + tr.prevStep.z * tr.prevStep.z);

        // 1) Detector Eigen-Axis 2D de Zigzag (cualquier angulo, incluido diagonal dx = -dz)
        if (tr.hasPrev && spH > 0.03f && prevSpH > 0.03f) {
            float dot2D = step.x * tr.prevStep.x + step.z * tr.prevStep.z;
            if (dot2D < -0.25f * spH * prevSpH) {
                int iv = tr.tick - tr.lastFlipTick;
                if (iv >= 2 && iv <= 20) {
                    tr.flipPeriod = (tr.flipPeriod <= 0.f) ? (float)iv : (0.4f * tr.flipPeriod + 0.6f * (float)iv);
                }
                tr.lastFlipTick = tr.tick;
                tr.flipTicks[tr.flipHead & 7] = tr.tick;
                tr.flipHead++;
                float dvx = step.x - tr.prevStep.x;
                float dvz = step.z - tr.prevStep.z;
                float dvm = std::sqrt(dvx * dvx + dvz * dvz);
                if (dvm > 0.01f) {
                    tr.oscAxisX = dvx / dvm;
                    tr.oscAxisZ = dvz / dvm;
                }
            }
        }

        // 2) EMA de velocidad/aceleracion y CTRV turnRate
        Vec3<float> oldVel = tr.velEma;
        tr.velEma.x = oldVel.x + 0.72f * (step.x - oldVel.x);
        tr.velEma.y = oldVel.y + 0.72f * (step.y - oldVel.y);
        tr.velEma.z = oldVel.z + 0.72f * (step.z - oldVel.z);
        tr.accEma.x = std::clamp(tr.accEma.x * 0.45f + 0.55f * (tr.velEma.x - oldVel.x), -0.25f, 0.25f);
        tr.accEma.y = std::clamp(tr.accEma.y * 0.45f + 0.55f * (tr.velEma.y - oldVel.y), -0.25f, 0.25f);
        tr.accEma.z = std::clamp(tr.accEma.z * 0.45f + 0.55f * (tr.velEma.z - oldVel.z), -0.25f, 0.25f);

        if (spH > 0.03f) {
            float h = atan2f(step.z, step.x);
            if (tr.headingValid) {
                float dh = h - tr.lastHeading;
                while (dh > kPi) dh -= 2.f * kPi;
                while (dh < -kPi) dh += 2.f * kPi;
                tr.turnRate = 0.45f * tr.turnRate + 0.55f * std::clamp(dh, -0.6f, 0.6f);
            }
            tr.lastHeading = h;
            tr.headingValid = true;
        } else {
            tr.turnRate *= 0.5f;
            tr.headingValid = false;
        }

        // 3) Prediccion adaptativa (Vly Pass-Through vs Eigen-Zigzag vs CTRV Orbit)
        float bearingNow = atan2f(outEye.z - feetNow.z, outEye.x - feetNow.x);
        float vxPred = step.x;
        float vyPred = step.y;
        float vzPred = step.z;

        int recentFlips = 0;
        for (int i = 0; i < 8; i++) {
            if (tr.tick - tr.flipTicks[i] <= 26) recentFlips++;
        }

        if (spH > 0.40f && tr.hasPrev) {
            float db = bearingNow - tr.prevBearing;
            float cb = cosf(db), sb = sinf(db);
            vxPred = step.x * cb - step.z * sb;
            vzPred = step.x * sb + step.z * cb;
        } else if (recentFlips >= 2 && tr.flipPeriod >= 2.f && tr.flipPeriod <= 16.f) {
            float ox = tr.oscAxisX, oz = tr.oscAxisZ;
            float tx = -oz, tz = ox;
            float vOsc = step.x * ox + step.z * oz;
            float vTan = tr.velEma.x * tx + tr.velEma.z * tz;
            float s = (vOsc >= 0.f) ? 1.f : -1.f;
            float spdOsc = fabsf(vOsc);
            float phase = (float)(tr.tick - tr.lastFlipTick) + 1.f;
            float lead = 1.5f;
            float rem = lead, disp = 0.f;
            while (rem > 1e-4f) {
                float dt = std::min(1.0f, rem);
                rem -= dt;
                if (phase + dt > tr.flipPeriod) {
                    float tBefore = std::max(0.f, tr.flipPeriod - phase);
                    float tAfter = dt - tBefore;
                    disp += s * spdOsc * tBefore - s * spdOsc * tAfter;
                    s = -s;
                    phase = tAfter;
                } else {
                    disp += s * spdOsc * dt;
                    phase += dt;
                }
            }
            vxPred = ox * disp + tx * vTan * lead;
            vzPred = oz * disp + tz * vTan * lead;
        } else if (spH > 0.03f && fabsf(tr.turnRate) > 0.02f) {
            float h = atan2f(tr.velEma.z, tr.velEma.x) + tr.turnRate;
            float sp = std::sqrt(tr.velEma.x * tr.velEma.x + tr.velEma.z * tr.velEma.z);
            vxPred = cosf(h) * sp;
            vzPred = sinf(h) * sp;
        } else {
            vxPred = tr.velEma.x + 0.35f * tr.accEma.x;
            vzPred = tr.velEma.z + 0.35f * tr.accEma.z;
        }

        // 4) Detector del Descenso Alternado de BypassFly (Shift: vy = -4.2997 con vx=vz=0)
        if (step.y < -2.2f && spH < 0.06f && tr.hasPrev) {
            vyPred = -0.1266f;
            vxPred = tr.prevStep.x;
            vzPred = tr.prevStep.z;
        } else {
            vyPred = step.y;
        }

        if (spH > 0.02f || fabsf(step.y) > 0.02f) {
            tr.prevStep = step;
        }
        tr.prevFeet = feetNow;
        tr.prevBearing = bearingNow;
        tr.hasPrev = true;

        outPredFeet = Vec3<float>(feetNow.x + vxPred, feetNow.y + vyPred, feetNow.z + vzPred);
        return true;
    }

    static void Ragnarok(TrRotCtx& c, Actor* target, LocalPlayer* lp) {
        Vec3<float> pred, eye; float w = 0.6f, h = 1.8f;
        if (!updateAndPredict(g_trRagnarok, target, lp, pred, w, h, eye)) return;

        float hw = std::max(0.05f, w * 0.5f - 0.07f);
        float cx = std::clamp(eye.x, pred.x - hw, pred.x + hw);
        float cz = std::clamp(eye.z, pred.z - hw, pred.z + hw);
        float cy = std::clamp(pred.y + h * c.aimHeight, pred.y + 0.25f, pred.y + h - 0.22f);

        float phi = std::fmod((float)g_trRagnarok.tick * 0.61803398875f, 1.0f) * 2.0f * kPi;
        float dx0 = pred.x - eye.x, dz0 = pred.z - eye.z;
        float d2 = std::sqrt(dx0 * dx0 + dz0 * dz0);
        float nx = (d2 > 0.05f) ? (-dz0 / d2) : 1.0f, nz = (d2 > 0.05f) ? (dx0 / d2) : 0.0f;

        float ax = std::clamp(cx + nx * sinf(phi) * 0.05f, pred.x - hw, pred.x + hw);
        float az = std::clamp(cz + nz * sinf(phi) * 0.05f, pred.z - hw, pred.z + hw);
        float ay = std::clamp(cy + cosf(phi) * 0.05f, pred.y + 0.20f, pred.y + h - 0.18f);

        writeRot(c, ax - eye.x, ay - eye.y, az - eye.z);
    }

    static void Fenrir(TrRotCtx& c, Actor* target, LocalPlayer* lp) {
        Vec3<float> pred, eye; float w = 0.6f, h = 1.8f;
        if (!updateAndPredict(g_trFenrir, target, lp, pred, w, h, eye)) return;

        float hw = std::max(0.05f, w * 0.5f - 0.05f);
        float vx = g_trFenrir.velEma.x, vz = g_trFenrir.velEma.z;
        float sp = std::sqrt(vx * vx + vz * vz);
        float leadEdgeX = (sp > 0.04f) ? (vx / sp) * 0.09f : 0.0f;
        float leadEdgeZ = (sp > 0.04f) ? (vz / sp) * 0.09f : 0.0f;

        float ax = std::clamp(std::clamp(eye.x, pred.x - hw, pred.x + hw) + leadEdgeX, pred.x - hw, pred.x + hw);
        float az = std::clamp(std::clamp(eye.z, pred.z - hw, pred.z + hw) + leadEdgeZ, pred.z - hw, pred.z + hw);
        float ay = std::clamp(pred.y + h * c.aimHeight, pred.y + 0.22f, pred.y + h - 0.20f);

        writeRot(c, ax - eye.x, ay - eye.y, az - eye.z);
    }

    static void Eclipse(TrRotCtx& c, Actor* target, LocalPlayer* lp) {
        Vec3<float> pred, eye; float w = 0.6f, h = 1.8f;
        if (!updateAndPredict(g_trEclipse, target, lp, pred, w, h, eye)) return;

        float hw = std::max(0.05f, w * 0.5f - 0.05f);
        float yLow = pred.y + h * 0.55f;
        float yMid = pred.y + h * c.aimHeight;
        float yHigh = pred.y + h - 0.12f;

        Vec3<float> cands[9] = {
            Vec3<float>(std::clamp(eye.x, pred.x - hw, pred.x + hw), std::clamp(pred.y + h * c.aimHeight, yLow, yHigh), std::clamp(eye.z, pred.z - hw, pred.z + hw)),
            Vec3<float>(pred.x - hw, yMid, pred.z - hw), Vec3<float>(pred.x + hw, yMid, pred.z - hw),
            Vec3<float>(pred.x - hw, yMid, pred.z + hw), Vec3<float>(pred.x + hw, yMid, pred.z + hw),
            Vec3<float>(pred.x, yLow, pred.z), Vec3<float>(pred.x, yMid, pred.z), Vec3<float>(pred.x, yHigh, pred.z),
            Vec3<float>(std::clamp(eye.x, pred.x - hw, pred.x + hw), yMid, std::clamp(eye.z, pred.z - hw, pred.z + hw))
        };

        Vec3<float> best = cands[0];
        float bestDistSq = 1e30f;
        for (int i = 0; i < 9; i++) {
            float dx = cands[i].x - eye.x, dy = cands[i].y - eye.y, dz = cands[i].z - eye.z;
            float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < bestDistSq) { bestDistSq = d2; best = cands[i]; }
        }

        writeRot(c, best.x - eye.x, best.y - eye.y, best.z - eye.z);
    }

    static void ResetTrackers() {
        g_trRagnarok.reset(nullptr);
        g_trFenrir.reset(nullptr);
        g_trEclipse.reset(nullptr);
    }

    // --- Aegis Logic ---
    // Port exacto de rotAegis de +999aura (Rooster 0x1800C8A60)
    static void agSmoothAxis(AgOsc& s, float target, float alpha) {
        const float delta = target - s.pos;
        const float k0 = s.w0 / (s.w0 + alpha);
        const float k1 = s.w1 / (s.w1 + alpha + alpha);
        const float k2 = s.w2 / (s.w2 + alpha * 4.0f);
        s.pos += k0 * delta; s.f1 += k1 * delta; s.f2 += k2 * delta;
        s.w0 = std::max(0.001f, s.w0 * (1.0f - k0));
        s.w1 = std::max(0.001f, s.w1 * (1.0f - k1));
        s.w2 = std::max(0.001f, s.w2 * (1.0f - k2));
    }

    static void agIntegratePath(Vec3<float>& out, Vec3<float> pos, Vec3<float> off, float step, bool noVertical) {
        float v = (trAgMinStep > step) ? trAgMinStep : step;
        if (trAgMaxStep < v) v = trAgMaxStep;
        const int n = (int)v;
        if (n <= 0) { out = pos; return; }
        if (!noVertical) {
            for (int i = 0; i < n; i++) {
                off.y = (off.y - trAgGravity) * 0.98f;
                off.x *= trAgDrag; off.z *= trAgDrag;
                pos.x += off.x; pos.y += off.y; pos.z += off.z;
            }
        } else {
            for (int i = 0; i < n; i++) {
                off.y = 0.0f;
                off.x *= trAgDrag; off.z *= trAgDrag;
                pos.x += off.x; pos.y += off.y; pos.z += off.z;
            }
        }
        out = pos;
    }

    static void agPickBestAimPoint(const Vec2<float>& curRot, Vec3<float>& out, const Vec3<float>& origin, const float* pts) {
        const float curPitch = curRot.x, curYaw = curRot.y;
        const float centerX = (pts[0] + pts[3]) * 0.5f;
        const float topY = pts[4];
        const float centerZ = (pts[2] + pts[5]) * 0.5f;
        const float midY = (topY + pts[1]) * 0.5f;

        Vec3<float> best(centerX, midY, centerZ);
        float bestErr = 999999.0f;

        const Vec3<float> cand[15] = {
            Vec3<float>(pts[0], pts[1], pts[2]), Vec3<float>(pts[3], pts[1], pts[2]),
            Vec3<float>(pts[0], topY, pts[2]), Vec3<float>(pts[3], topY, pts[2]),
            Vec3<float>(pts[0], pts[1], pts[5]), Vec3<float>(pts[3], pts[1], pts[5]),
            Vec3<float>(pts[0], topY, pts[5]), Vec3<float>(pts[3], topY, pts[5]),
            Vec3<float>(centerX, midY, pts[2]), Vec3<float>(centerX, midY, pts[5]),
            Vec3<float>(pts[0], midY, centerZ), Vec3<float>(pts[3], midY, centerZ),
            Vec3<float>(centerX, pts[1], centerZ), Vec3<float>(centerX, topY - 0.15f, centerZ), Vec3<float>(centerX, midY, centerZ)
        };

        for (int i = 0; i < 15; i++) {
            const float dx = cand[i].x - origin.x, dy = cand[i].y - origin.y, dz = cand[i].z - origin.z;
            const double sum = (double)dx * dx + (double)dy * dy + (double)dz * dz;
            const double dist = std::sqrt(sum);
            if (dist <= 0.0) continue;

            float pitch = std::asin((float)((double)dy / dist)) * -kRadToDeg;
            float yaw = -std::atan2(dx, dz) * kRadToDeg;

            while (pitch > 90.0f) pitch -= 180.0f;
            while (pitch < -90.0f) pitch += 180.0f;
            while (yaw > 180.0f) yaw -= 360.0f;
            while (yaw < -180.0f) yaw += 360.0f;

            if (std::isnan(pitch) || std::isnan(yaw)) continue;

            const float dPitch = pitch - curPitch;
            float dYaw = yaw - curYaw;
            while (dYaw > 180.0f) dYaw -= 360.0f;
            while (dYaw < -180.0f) dYaw += 360.0f;

            const float err = dYaw * dYaw + dPitch * dPitch;
            if (err < bestErr) { bestErr = err; best = cand[i]; }
        }

        out = best;
    }

    static void Aegis(TrRotCtx& c, Actor* target, LocalPlayer* lp, const Vec2<float>& curRot) {
        if (!target || !lp)
            return;

        const Vec3<float> Cpos = trV3(GaxPos(lp));
        const Vec3<float> Cvel = trV3(GaxVel(lp));
        const Vec3<float> Apos = trV3(GaxPos(target));
        const Vec3<float> Avel = trV3(GaxVel(target));

        const float Cx = Cpos.x, Cy = Cpos.y, Cz = Cpos.z;
        const float eyeY = Cy + 1.62f;
        const float Cf3 = Cvel.x, Cf4 = Cvel.y, Cf5 = Cvel.z;
        const float Af0 = Apos.x, Af1 = Apos.y, Af2 = Apos.z;
        const float Af3 = Avel.x, Af4 = Avel.y, Af5 = Avel.z;
        const float tYaw = GaxYaw(target);
        const uint16_t hurtT = (uint16_t)((Mob*)target)->getHurtTime();

        if (target != g_trAg.lastTarget) {
            g_trAg.rx.pos = Af0; g_trAg.rx.f1 = Af3; g_trAg.rx.f2 = 0.0f;
            g_trAg.rx.w0 = 100.0f; g_trAg.rx.w1 = 100.0f; g_trAg.rx.w2 = 100.0f;
            g_trAg.ry.pos = Af1; g_trAg.ry.f1 = Af4; g_trAg.ry.f2 = 0.0f;
            g_trAg.ry.w0 = 100.0f; g_trAg.ry.w1 = 100.0f; g_trAg.ry.w2 = 100.0f;
            g_trAg.rz.pos = Af2; g_trAg.rz.f1 = Af5; g_trAg.rz.f2 = 0.0f;
            g_trAg.rz.w0 = 100.0f; g_trAg.rz.w1 = 100.0f; g_trAg.rz.w2 = 100.0f;
            for (int i = 0; i < 32; i++) g_trAg.latRing[i] = 0.f;
            g_trAg.latHead = 0; g_trAg.latCount = 0;
            g_trAg.lastTargetYaw = tYaw;
            g_trAg.hurtCountA = 0; g_trAg.hurtCountB = 0;
            g_trAg.prevHurtT = 0; g_trAg.prevHurtLp = 0;
            g_trAg.mult = 1.0f; g_trAg.hitFactor = 1.0f;
            g_trAg.hitRing.clear();
            g_trAg.lastTarget = target;
        }

        const uint16_t lpHurtT = (uint16_t)((Mob*)lp)->getHurtTime();
        if (hurtT > 0 && g_trAg.prevHurtT == 0) { g_trAg.hurtCountA++; g_trAg.hurtCountB = 0; }
        if (lpHurtT > 0 && g_trAg.prevHurtLp == 0) { g_trAg.hurtCountB++; g_trAg.hurtCountA = 0; }
        g_trAg.prevHurtT = hurtT;
        g_trAg.prevHurtLp = lpHurtT;

        float mult;
        if (g_trAg.hurtCountA >= 2)
            mult = 1.0f + std::min(0.4f, (float)g_trAg.hurtCountA * 0.1f);
        else
            mult = (g_trAg.hurtCountB >= 2)
                ? 1.0f - std::min(0.4f, (float)g_trAg.hurtCountB * 0.12f)
                : 1.0f;
        g_trAg.mult = mult;

        const float delta = (hurtT > 0) ? 0.5f : 0.05f;
        AgOsc* axes[3] = { &g_trAg.rx, &g_trAg.ry, &g_trAg.rz };
        for (AgOsc* s : axes) {
            const float f1o = s->f1, f2o = s->f2;
            s->pos = s->pos + f2o * 0.5f + f1o;
            s->f1 = f2o + f1o; s->f2 = f2o * 0.9f;
            const float w0o = s->w0, w1o = s->w1, w2o = s->w2;
            s->w0 = w0o + w1o + delta;
            s->w1 = w2o + w1o + delta * 0.5f;
            s->w2 = w2o + delta * 0.25f;
        }
        agSmoothAxis(g_trAg.rx, Af0, trAgSmooth);
        agSmoothAxis(g_trAg.ry, Af1, trAgSmooth);
        agSmoothAxis(g_trAg.rz, Af2, trAgSmooth);

        const float yawRad = tYaw * 0.0174532924f;
        const float cosY = std::cos(yawRad), sinY = -std::sin(yawRad);
        const float dot = cosY * g_trAg.rx.f1 + sinY * g_trAg.rz.f1;
        g_trAg.latRing[g_trAg.latHead & 31] = dot;
        g_trAg.latHead = (g_trAg.latHead + 1) & 31;
        if (g_trAg.latCount < 32) g_trAg.latCount++;

        int period = 0;
        float bestCorr = 0.0f, phase = 0.0f;
        int n = g_trAg.latCount;
        if (n >= 8) {
            if (n > 32) n = 32;
            float mean = 0.0f;
            for (int i = 0; i < n; i++) mean += g_trAg.latRing[(g_trAg.latHead - n + i) & 31];
            mean /= (float)n;
            float var = 0.0f;
            for (int i = 0; i < n; i++) {
                const float d = g_trAg.latRing[(g_trAg.latHead - n + i) & 31] - mean;
                var += d * d;
            }
            if (var >= 0.001f) {
                for (int lag = 4; lag < n && lag <= 20; lag++) {
                    float acc = 0.0f;
                    for (int i = 0; i + lag < n; i++)
                        acc += (g_trAg.latRing[(g_trAg.latHead - n + i + lag) & 31] - mean)
                             * (g_trAg.latRing[(g_trAg.latHead - n + i) & 31] - mean);
                    const float corr = acc / var;
                    if (corr > bestCorr) { bestCorr = corr; period = lag; }
                }
                if (bestCorr > 0.5f && period > 0)
                    phase = std::fmod((float)g_trAg.latCount, (float)period) / (float)period;
                else period = 0;
            }
        }

        const float dx = g_trAg.rx.pos - Cx, dy = g_trAg.ry.pos - Cy, dz = g_trAg.rz.pos - Cz;
        const float dx2 = g_trAg.rx.f1 - Cf3, dy2 = g_trAg.ry.f1 - Cf4, dz2 = g_trAg.rz.f1 - Cf5;

        const double sumD = (double)dx * dx + (double)dy * dy + (double)dz * dz;
        const float dist = (float)std::sqrt(sumD);
        float base = 0.f;
        {
            bool haveBase = false;
            if (dist > 0.01f) {
                float cosdot = (dx / dist) * dx2;
                cosdot += (dy * 0.0f) * dy2;
                cosdot += (dz * 0.0f) * dz2;
                const float neg = -cosdot;
                if (neg > 0.5f) {
                    base = dist / neg;
                    haveBase = true;
                }
            }
            if (!haveBase) {
                const double sum2 = (double)dx2 * dx2 + (double)dy2 * dy2 + (double)dz2 * dz2;
                const float d2 = (float)std::sqrt(sum2);
                base = (d2 > 0.3f) ? dist / d2 : dist * 1.5f;
            }
        }
        base *= g_trAg.mult;
        base *= (0.7f + g_trAg.hitFactor * 0.3f);

        float step = base;
        if (step > trAgMaxStep) step = trAgMaxStep;
        else if (step < trAgMinStep) step = trAgMinStep;

        const bool flag = trAgNoVertical || std::fabs(GaxVel(target).y) < 0.01f;
        float offX = g_trAg.rx.f1, offY = g_trAg.ry.f1, offZ = g_trAg.rz.f1;
        if (bestCorr > 0.5f && period > 0) {
            float v = (bestCorr - 0.5f) * 2.0f;
            v = (v <= trAgOscCap) ? std::max(0.0f, v) : trAgOscCap;
            const float osc = std::sin(std::fmod(step / (float)period + phase, 1.0f) * 2.0f * PI);
            const float offset = osc * std::fabs(dot) * v + (1.0f - v) * dot;
            const float P = offZ * cosY + offX * sinY;
            offX = offset * cosY + P * sinY;
            offZ = P * cosY - offset * sinY;
        }

        Vec3<float> posI(g_trAg.rx.pos, g_trAg.ry.pos, g_trAg.rz.pos);
        Vec3<float> offI(offX, offY, offZ);
        Vec3<float> pred;
        agIntegratePath(pred, posI, offI, step, flag);

        const GaxBox& box = GaxAABB(target);
        const float halfWx = (box.upper.x - box.lower.x) * 0.5f;
        const float halfWz = (box.upper.z - box.lower.z) * 0.5f;

        float amp = std::sqrt(g_trAg.rz.w0 + g_trAg.rx.w0) * 0.15f;
        amp = (amp <= trAgAmpCap) ? std::max(0.0f, amp) : trAgAmpCap;

        const float pts[6] = {
            pred.x - halfWx - amp, pred.y, pred.z - halfWz - amp,
            halfWx + pred.x + amp, (box.upper.y - box.lower.y) + pred.y, halfWz + pred.z + amp
        };

        const float x0 = Cx + step * 0.25f * Cf3, y0 = eyeY, z0 = Cz;

        Vec3<float> aim;
        const Vec2<float> prevRot = g_trAg.agHasRot ? g_trAg.agRot : curRot;
        agPickBestAimPoint(prevRot, aim, Vec3<float>(x0, y0, z0), pts);

        const float adx = aim.x - x0, ady = aim.y - y0, adz = aim.z - z0;
        const double sumA = (double)adx * adx + (double)ady * ady + (double)adz * adz;
        const double dA = std::sqrt(sumA);

        float pitch = std::asin((float)((double)ady / dA)) * -kRadToDeg;
        float yaw = -std::atan2(adx, adz) * kRadToDeg;

        if (std::isnan(pitch) || std::isnan(yaw)) {
            const float fdx = Af0 - Cx, fdy = Af1 - eyeY, fdz = Af2 - Cz;
            const double sumF = (double)fdx * fdx + (double)fdy * fdy + (double)fdz * fdz;
            const double dF = std::sqrt(sumF);
            pitch = std::asin((float)((double)fdy / dF)) * -kRadToDeg;
            yaw = -std::atan2(fdx, fdz) * kRadToDeg;
            if (std::isnan(pitch) || std::isnan(yaw)) return;
        }

        while (pitch > 90.0f) pitch -= 180.0f;
        while (pitch < -90.0f) pitch += 180.0f;
        while (yaw > 180.0f) yaw -= 360.0f;
        while (yaw < -180.0f) yaw += 360.0f;

        g_trAg.agRot = Vec2<float>(pitch, yaw);
        g_trAg.agHasRot = true;

        if ((uint16_t)(hurtT - 1) <= 1) g_trAg.hitRing.push_back(1);
        while (g_trAg.hitRing.size() > 30) g_trAg.hitRing.pop_front();

        if (g_trAg.hitRing.size() >= 5u) {
            int hits = 0;
            for (uint8_t h : g_trAg.hitRing) if (h != 0) hits++;
            g_trAg.hitFactor = (float)hits / (float)g_trAg.hitRing.size() * 0.8f + 0.6f;
        }

        g_trAg.lastTargetYaw = tYaw;
        writeRot(c, pitch, yaw, 0.f);
    }

    // --- Otros modos ---
    // Alpha rot: apunta a las 4 esquinas de una caja imaginaria dentro de la hitbox
    // del target, cambiando de esquina cada alphaCornerTicks ticks. El resultado es
    // una rotacion que "dibuja" un rectangulo sobre el cuerpo del enemigo.
    static void Alpha(TrRotCtx& c, Actor* target, LocalPlayer* lp, int tick) {
        const Vec3<float> eyePos = trV3(GaxPos(lp));

        const GaxBox& box = GaxAABB(target);
        Vec3<float> targetPos((box.lower.x + box.upper.x) * 0.5f,
                              (box.lower.y + box.upper.y) * 0.5f,
                              (box.lower.z + box.upper.z) * 0.5f);
        float height = std::max(0.5f, box.upper.y - box.lower.y);
        float width = std::max(0.2f, box.upper.x - box.lower.x);

        if (trPrediction) {
            const Vec3<float> vel = trV3(GaxVel(target));
            targetPos = targetPos.add(Vec3<float>{
                vel.x * float(trPredictionTicks),
                0.f,
                vel.z * float(trPredictionTicks)
            });
        }

        const float boxSize = width * trAlphaBoxX;
        const float boxHeight = height * trAlphaBoxY;

        Vec3<float> forward = targetPos.sub(eyePos);
        if (forward.magnitude() < 0.001f)
            forward = Vec3<float>(0.f, 0.f, 1.f);
        forward = forward.normalize();

        Vec3<float> right = Vec3<float>(-forward.z, 0.f, forward.x);
        if (right.magnitude() > 0.001f)
            right = right.normalize();

        const float offsetX = right.x * boxSize;
        const float offsetZ = right.z * boxSize;

        Vec3<float> point = targetPos;
        switch ((tick / std::max(1, trAlphaCornerTicks)) % 4) {
            case 0:
                point.x -= offsetX;
                point.y += boxHeight;
                point.z -= offsetZ;
                break;
            case 1:
                point.x += offsetX;
                point.y += boxHeight;
                point.z += offsetZ;
                break;
            case 2:
                point.x += offsetX;
                point.y -= boxHeight;
                point.z += offsetZ;
                break;
            default:
                point.x -= offsetX;
                point.y -= boxHeight;
                point.z -= offsetZ;
                break;
        }

        Vec2<float> rot = eyePos.CalcAngle(point);
        while (rot.y > 180.f) rot.y -= 360.f;
        while (rot.y < -180.f) rot.y += 360.f;
        rot.x = std::clamp(rot.x, -90.f, 90.f);
        *c.rotOut = rot;
        if (c.headYaw) *c.headYaw = rot.y;
    }

    // FrontSmooth: port de rotFrontStrafe de +999aura. El destino es el mismo
    // (orbita si te mueves cerca, sway por target si estas quieto, prediccion con
    // lead si esta lejos) pero el recorrido hasta ese destino lo hace el motor
    // Smooth, asi que la orbita se ve como un giro continuo suave en vez de saltos.
    static void FrontSmooth(TrRotCtx& c, Actor* target, LocalPlayer* lp, const Vec2<float>& curRot, std::map<Actor*, float>& fsYaw) {
        if (!target || !lp)
            return;

        Vec3<float> myPos = trV3(GaxPos(lp));
        const Vec3<float> tPos = trV3(GaxPos(target));
        const Vec3<float> tVel = trV3(GaxVel(target));

        const Vec3<float> d = tPos.sub(myPos);
        const float dist = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        const float speed = std::sqrt(tVel.x * tVel.x + tVel.z * tVel.z);

        float pitch = curRot.x;
        float yaw = curRot.y;

        if (dist <= trFsReach) {
            const bool moving = GaxKey(kGaxKeyW) || GaxKey(kGaxKeyA) ||
                                GaxKey(kGaxKeyS) || GaxKey(kGaxKeyD);

            if (moving) {
                // orbitando alrededor del target mientras te mueves.
                // La fase sale del reloj absoluto (no se acumula), asi que da igual
                // si se recalcula por tick o por frame: nunca acelera ni se desfasa.
                const float t = (float)GaxClock() * trFsOrbitSpeed;
                const float ox = std::cos(t) * trFsOrbitRadius + d.x;
                const float oz = std::sin(t) * trFsOrbitRadius + d.z;
                const float dist2 = std::sqrt(ox * ox + d.y * d.y + oz * oz);
                if (dist2 > 0.001f) {
                    pitch = std::asin(d.y / dist2) * -57.295776f;
                    yaw = -std::atan2(ox, oz) * 57.295776f;
                }
            }
            else {
                // sway por target: la fase depende del yaw previo de ese target
                const float yawNow = curRot.y;
                auto it = fsYaw.find(target);
                const float yawPrev = (it != fsYaw.end()) ? it->second : yawNow;

                float phase = yawDelta(yawPrev, yawNow);
                phase = (phase * trFsPhaseMul + yawNow) * 0.0174533f;

                const float px = d.x - std::sin(phase) * trFsSwayRadius;
                const float pz = d.z + std::cos(phase) * trFsSwayRadius;
                const float dist2 = std::sqrt(px * px + d.y * d.y + pz * pz);
                if (dist2 > 0.001f) {
                    pitch = std::asin(d.y / dist2) * -57.295776f;
                    yaw = -std::atan2(px, pz) * 57.295776f;
                }
            }
        }
        else if (speed > 0.1f && dist > 0.001f) {
            // prediccion lineal: solo si se aleja/acerca hacia nosotros (dot > 0)
            const float dot = (d.x / dist) * tVel.x + (d.y / dist) * tVel.y + (d.z / dist) * tVel.z;
            if (dot > 0.f) {
                const float px = tPos.x + tVel.x * (dist * trFsPredictK) + tVel.x * trFsLeadX;
                const float pz = tPos.z + tVel.z * (dist * trFsPredictK);
                const Vec3<float> aim{ px, tPos.y, pz };
                const Vec3<float> diff = aim.sub(myPos);
                const float len = diff.magnitude();
                if (len > 0.001f) {
                    pitch = std::asin(diff.y / len) * -57.295776f;
                    yaw = -std::atan2(diff.x, diff.z) * 57.295776f;
                }
            }
            else {
                const Vec2<float> direct = myPos.CalcAngle(tPos);
                pitch = direct.x;
                yaw = direct.y;
            }
        }
        else {
            const Vec2<float> direct = myPos.CalcAngle(tPos);
            pitch = direct.x;
            yaw = direct.y;
        }

        while (pitch > 90.f) pitch -= 180.f;
        while (pitch < -90.f) pitch += 180.f;
        while (yaw > 180.f)   yaw -= 360.f;
        while (yaw < -180.f)  yaw += 360.f;

        fsYaw[target] = yaw;
        writeRot(c, pitch, yaw, 0.f);
    }

    // -----------------------------------------------------------------------
    // Motores de rotacion y API del modulo
    // -----------------------------------------------------------------------

    static Vec2<float> trComputeAim(LocalPlayer* lp, Actor* target) {
        const Vec3<float> eye = trV3(GaxPos(lp));
        const GaxBox& box = GaxAABB(target);
        Vec3<float> aim((box.lower.x + box.upper.x) * 0.5f,
                        box.upper.y - 0.22f,
                        (box.lower.z + box.upper.z) * 0.5f);
        if (trAimPoint == 2) aim.y = box.upper.y - 0.45f;        // torso alto
        else if (trAimPoint == 3) aim = trV3(GaxPos(target));     // centro del actor
        aim.y += trAimHeightOffset;
        if (trPrediction) {
            const Vec3<float> vel = trV3(GaxVel(target));
            const float t = (float)std::max(0, trPredictionTicks);
            aim.x += vel.x * t;
            aim.y += vel.y * t;
            aim.z += vel.z * t;
        }
        return eye.CalcAngle(aim);
    }

    static void trSmoothGeneric(int mode, Vec2<float>& cur, const Vec2<float>& dest) {
        const float dPitch = dest.x - cur.x;
        const float dYaw = wrap180f(dest.y - cur.y);
        if (mode == 1) {
            cur = dest;
            return;
        }
        if (mode == 10) {
            const float s = std::clamp(trSpringDamp, 0.f, 1.f);
            const float stiffness = 0.10f + 0.25f * (1.f - s);
            const float damping = 0.55f + 0.40f * s;
            trRotVel.x = (trRotVel.x + dPitch * stiffness) * damping;
            trRotVel.y = (trRotVel.y + dYaw * stiffness) * damping;
            cur.x += trRotVel.x;
            cur.y = wrap180f(cur.y + trRotVel.y);
            return;
        }
        if (mode == 2) {
            const float step = std::max(0.1f, trRotSpeed / 20.f);
            cur.x += std::clamp(dPitch, -step, step);
            cur.y = wrap180f(cur.y + std::clamp(dYaw, -step, step));
            return;
        }
        const float s = std::clamp(trSmoothness, 0.02f, 1.f);
        float a = s;
        switch (mode) {
            case 3: a = s; break;
            case 4: a = 1.f / (1.f + std::exp(-(10.f * s - 5.f))); break;
            case 5: a = 1.f - (1.f - s) * (1.f - s); break;
            case 6: a = s; break;
            case 8: a = 1.f - std::pow(1.f - s, 3.f); break;
            case 9: a = 0.5f - 0.5f * std::cos(kPi * s); break;
            case 11: {
                const float err = std::sqrt(dPitch * dPitch + dYaw * dYaw);
                a = s * (0.65f + 0.35f * (1.f - std::exp(-err / 20.f)));
                break;
            }
            default: a = s; break;
        }
        a = std::clamp(a, 0.02f, 1.f);
        cur.x += dPitch * a;
        cur.y = wrap180f(cur.y + dYaw * a);
        if (mode == 6) {
            trNoisePhase += std::max(0.1f, trNoiseFrequency) * 0.1f;
            trNoisePhase2 += std::max(0.1f, trNoiseFrequency) * 0.17f;
            cur.x += std::sin(trNoisePhase) * trNoiseAmount * 0.25f;
            cur.y = wrap180f(cur.y + std::cos(trNoisePhase2) * trNoiseAmount * 0.25f);
        }
    }

    // Desde normalTick, con el jugador y su mundo ya leidos.
    void TrAuraXOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm, BlockSource* region) {
        static bool wasEnabled = false;
        static int attackCooldown = 0;
        static const char* kTrModeNames[17] = {
            "None", "Instant", "Linear", "Smooth", "Sigmoid", "Bezier", "Humanized",
            "Alpha", "Cubic", "Sine", "Spring", "Adaptive", "FrontSmooth",
            "Aegis", "Ragnarok", "Fenrir", "Eclipse"
        };
        (void)region;

        if (!traurax || !lp || !level || !gm) {
            if (wasEnabled) {
                g_trAg.reset();
                ResetTrackers();
                trFsYawMap.clear();
                trLastTarget = nullptr;
            }
            wasEnabled = false;
            trShouldRot = false;
            trStatusTarget.clear();
            trStatusMode.clear();
            trLastTarget = nullptr;
            return;
        }
        wasEnabled = true;

        // 1) Objetivos: los mismos jugadores/mobs que GatoAuraX, con el alcance de TR Aura X.
        std::vector<Actor*> targets;
        GaxCollectTargets(lp, level, targets, trAuraRange, trIncludeMobs);
        if (trHurtTimeCheck) {
            targets.erase(std::remove_if(targets.begin(), targets.end(), [](Actor* a) {
                return a && ((Mob*)a)->getHurtTime() > 0;
            }), targets.end());
        }
        if (targets.empty()) {
            trLastTarget = nullptr;
            trShouldRot = false;
            trStatusTarget.clear();
            trStatusMode.clear();
            return;
        }

        const Vec3<float> eyePos = trV3(GaxPos(lp));
        Actor* best = nullptr;
        float bestMetric = 1e30f;
        for (Actor* a : targets) {
            if (!a || a == (Actor*)lp) continue;
            float metric = 0.f;
            if (trTargetMode == 1) {                          // menor vida
                metric = (float)((Mob*)a)->getHealth();
            } else if (trTargetMode == 2) {                   // menor FOV respecto a la mira actual
                const Vec3<float> p = trV3(GaxPos(a));
                const Vec2<float> ang = eyePos.CalcAngle(p);
                const float dp = ang.x - trCurRot.x;
                const float dy = wrap180f(ang.y - trCurRot.y);
                metric = dp * dp + dy * dy;
            } else {                                          // mas cercano
                const Vec3<float> p = trV3(GaxPos(a));
                const float dx = p.x - eyePos.x, dy = p.y - eyePos.y, dz = p.z - eyePos.z;
                metric = dx * dx + dy * dy + dz * dz;
            }
            if (metric < bestMetric) { bestMetric = metric; best = a; }
        }
        if (!best) {
            trLastTarget = nullptr;
            trShouldRot = false;
            trStatusTarget.clear();
            trStatusMode.clear();
            return;
        }

        trLastTarget = best;
        trShouldRot = true;
        trStatusTarget = best->getNameTag();
        const int mode = std::clamp(trRotMode, 0, 16);
        if (mode == 0) {
            trShouldRot = false;
            trAppliedRot = trCurRot;
            trHeadYaw = trCurRot.y;
            return;
        }

        TrRotCtx ctx;
        ctx.rotOut = &trDestRot;
        ctx.headYaw = &trHeadYaw;
        ctx.aimHeight = 0.80f;

        if (mode == 13) {
            Aegis(ctx, best, lp, trCurRot);
            trCurRot = trDestRot;
        } else if (mode == 14) {
            Ragnarok(ctx, best, lp);
            trCurRot = trDestRot;
        } else if (mode == 15) {
            Fenrir(ctx, best, lp);
            trCurRot = trDestRot;
        } else if (mode == 16) {
            Eclipse(ctx, best, lp);
            trCurRot = trDestRot;
        } else if (mode == 7) {
            Alpha(ctx, best, lp, trAlphaTick++);
            trCurRot = trDestRot;
        } else if (mode == 12) {
            FrontSmooth(ctx, best, lp, trCurRot, trFsYawMap);
            trCurRot = trDestRot;
        } else {
            trDestRot = trComputeAim(lp, best);
            trSmoothGeneric(mode, trCurRot, trDestRot);
        }

        if (trRandomize && trRandomAmount > 0.f) {
            const float t = (float)GaxClock();
            trRandomOffset.x = std::sin(t * 1.7f) * trRandomAmount * 0.5f;
            trRandomOffset.y = std::cos(t * 1.3f) * trRandomAmount * 0.5f;
            trCurRot.x += trRandomOffset.x;
            trCurRot.y = wrap180f(trCurRot.y + trRandomOffset.y);
        }
        trCurRot.x = std::clamp(trCurRot.x, -89.f, 89.f);
        trCurRot.y = wrap180f(trCurRot.y);
        if (trGcdLock && trGcdStep > 0.001f) {
            trCurRot.x = std::round(trCurRot.x / trGcdStep) * trGcdStep;
            trCurRot.y = wrap180f(std::round(trCurRot.y / trGcdStep) * trGcdStep);
        }
        trAppliedRot = trCurRot;
        trHeadYaw = trAppliedRot.y;

        {
            std::lock_guard<std::mutex> lock(trMutex);
            trStatusMode = kTrModeNames[mode];
        }

        // 2) Ataque con el intervalo, probabilidad e intentos configurados.
        if (attackCooldown > 0) attackCooldown--;
        if (attackCooldown == 0) {
            const int attempts = std::clamp(trHitAttempts, 1, 20);
            const int chance = std::clamp(trHitChance, 0, 100);
            bool hit = false;
            for (int i = 0; i < attempts; i++) {
                if (chance < 100 && (int)((unsigned)std::rand() % 100u) >= chance) continue;
                if (trSwingAfterAttack) lp->swing();
                gm->attack(best, true);
                hit = true;
            }
            if (hit) attackCooldown = std::max(0, trInterval);
        }
    }

}  // namespace TrAuraXRots

// API publica del modulo (main.cpp la llama sin namespace).
static void TrAuraXOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm, BlockSource* region) {
    TrAuraXRots::TrAuraXOnNormalTick(lp, level, gm, region);
}

static void TrAuraXApplyLocalRotation(LocalPlayer* lp) {
    if (!lp || !traurax || !trShouldRot || trRotMode == 0) return;
    if (trRotTarget == 3) return;  // Silent: la rotacion solo viaja en el paquete
    lp->setRotationX(trAppliedRot.x);
    lp->setRotationY(trAppliedRot.y);
    lp->setYHeadRot(trHeadYaw);
    lp->setYBodyRotation(trHeadYaw);
}

static void TrAuraXSpoofPacket(void* packet) {
    if (!packet || !traurax || !trShouldRot || trRotMode == 0) return;
    #if defined(__aarch64__)
    *(float*)((char*)packet + 0x2C) = trAppliedRot.x;
    *(float*)((char*)packet + 0x30) = trAppliedRot.y;
    *(float*)((char*)packet + 0x40) = trHeadYaw;
    #endif
}


// Bloom Chamber — plate (Dattorro-style tank) and hall (8-line FDN) reverb.
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.
//
// The plate path follows the well-known tank topology described by Jon
// Dattorro, JAES 1997 ("Effect Design, Part 1"), with delay lengths scaled
// to the current sample rate. The hall path is an original Householder /
// Hadamard FDN with early reflections. User-facing names are original.

#ifndef PUREZEN_FX_BLOOM_CHAMBER_H
#define PUREZEN_FX_BLOOM_CHAMBER_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct BloomChamber {
    static constexpr const char* kName = "Bloom Chamber";
    static constexpr int kNumParams = 10;
    enum Param {
        kType = 0,
        kTime,
        kPredelay,
        kDamp,
        kLowDamp,
        kSize,
        kDiffuse,
        kSpread,
        kTone,
        kMix
    };
    static constexpr const char* kTypeNames[] = {"Plate", "Hall"};

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Type",     0.00f, detail::ParamInfo::Scale::Discrete, 0.0f,  1.0f,  "",   kTypeNames, 2},
        {"Time",     0.59f, detail::ParamInfo::Scale::Log,      0.20f, 12.0f, "s",  nullptr, 0},
        {"Predelay", 0.10f, detail::ParamInfo::Scale::Lin,      0.0f,  200.0f,"ms", nullptr, 0},
        {"Damp",     0.40f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Low Damp", 0.20f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Size",     0.50f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Diffuse",  0.80f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Spread",   0.80f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
        {"Tone",     0.50f, detail::ParamInfo::Scale::Lin,      -100.0f,100.0f,"%",  nullptr, 0},
        {"Mix",      0.30f, detail::ParamInfo::Scale::Lin,      0.0f,  100.0f,"%",  nullptr, 0},
    };

    static const char* name() { return kName; }
    static int numParams() { return kNumParams; }
    static const detail::ParamInfo* paramTable() { return kTable; }
    static const char* paramName(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].name : "";
    }
    static float paramDefault(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].defaultNorm : 0.0f;
    }
    static int formatDisplay(int id, float norm, char* out, int maxLen) {
        if ((unsigned)id >= (unsigned)kNumParams)
            return std::snprintf(out ? out : (char*)"", maxLen > 0 ? (std::size_t)maxLen : 0, "?");
        if (id == kTone) {
            const float v = detail::physicalValue(kTable[id], detail::clampf(norm, 0.0f, 1.0f));
            return std::snprintf(out, (std::size_t)maxLen, "%+.0f", (double)v);
        }
        return detail::formatParam(kTable[id], norm, out, maxLen);
    }

    BloomChamber() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;

        // Size scales delays up to 2×. Design every buffer for 192 kHz × 2×.
        preL_.prepare(detail::designSamples(0.220f, 64));
        preR_.prepare(detail::designSamples(0.220f, 64));
        early_.prepare(detail::designSamples(0.160f, 64));

        for (int i = 0; i < 4; ++i) {
            inApL_[i].prepare(detail::designSamples(0.040f, 32));
            inApR_[i].prepare(detail::designSamples(0.040f, 32));
        }

        // Plate tank: longest original delay 4453 samples at 29761 Hz ≈ 150 ms,
        // times 2 (size) plus modulation excursion.
        for (int i = 0; i < 4; ++i) {
            tankAp_[i].prepare(detail::designSamples(0.120f, 64));
            tankDl_[i].prepare(detail::designSamples(0.350f, 64));
            tankDamp_[i].reset();
        }

        // Hall FDN: up to ~160 ms × 2 at 192 kHz.
        for (int i = 0; i < 8; ++i) {
            fdn_[i].prepare(detail::designSamples(0.360f, 64));
            fdnLp_[i].reset();
            fdnHp_[i].reset();
        }

        dcL_.prepare(sr_, 10.0f);
        dcR_.prepare(sr_, 10.0f);
        bwL_.reset();
        bwR_.reset();

        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(25.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        lfoPh_ = 0.0f;
        reset();
    }

    void reset() {
        preL_.reset();
        preR_.reset();
        early_.reset();
        for (int i = 0; i < 4; ++i) {
            inApL_[i].reset();
            inApR_[i].reset();
            tankAp_[i].reset();
            tankDl_[i].reset();
            tankDamp_[i].reset();
        }
        for (int i = 0; i < 8; ++i) {
            fdn_[i].reset();
            fdnLp_[i].reset();
            fdnHp_[i].reset();
        }
        dcL_.reset();
        dcR_.reset();
        bwL_.reset();
        bwR_.reset();
        tiltL_.reset();
        tiltR_.reset();
        tankFbL_ = tankFbR_ = 0.0f;
        lfoPh_ = 0.0f;
        lastBwHz_ = lastDampHz_ = lastHpHz_ = -1.0f;
        filtCounter_ = 0;
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
    }

    void setParam(int id, float value) {
        if ((unsigned)id >= (unsigned)kNumParams) return;
        target_[id] = detail::clampf(value, 0.0f, 1.0f);
        sm_[id].setTarget(target_[id]);
    }

    void process(float* L, float* R, int n) {
        if (!L || !R || n <= 0) return;
        detail::NoDenormalsScope ftz;
        (void)ftz;

        const int type = detail::mapDiscrete(target_[kType], 2);
        const float erAmt = (type == 0) ? 0.15f : 0.35f;

        float time = 0, preS = 1, damp = 0, loDamp = 0, size = 1, diff = 0, spread = 0;
        float t = 0, mixD = 1, mixW = 0, id1 = 0, id2 = 0, sideG = 0;
        int iDel[4] {};

        for (int i = 0; i < n; ++i) {
            const bool refresh = (i == 0) | detail::tickSmoothers(sm_, kNumParams);
            if (refresh) {
                time   = detail::physicalValue(kTable[kTime],     sm_[kTime].value());
                const float preMs  = detail::physicalValue(kTable[kPredelay], sm_[kPredelay].value());
                damp   = detail::physicalValue(kTable[kDamp],     sm_[kDamp].value()) * 0.01f;
                loDamp = detail::physicalValue(kTable[kLowDamp],  sm_[kLowDamp].value()) * 0.01f;
                const float sizeN  = detail::physicalValue(kTable[kSize],     sm_[kSize].value()) * 0.01f;
                diff   = detail::physicalValue(kTable[kDiffuse],  sm_[kDiffuse].value()) * 0.01f;
                spread = detail::physicalValue(kTable[kSpread],   sm_[kSpread].value()) * 0.01f;
                const float tone   = detail::physicalValue(kTable[kTone],     sm_[kTone].value()) * 0.01f; // -1..1
                const float mix    = detail::physicalValue(kTable[kMix],      sm_[kMix].value()) * 0.01f;
                size = 0.45f + sizeN * 1.55f; // 0.45 .. 2.0
                preS = detail::clampf(detail::msToSamples(preMs, sr_), 1.0f,
                                      (float)preL_.maxDelay() - 2.0f);
                id1 = 0.70f * diff + 0.05f;
                id2 = 0.58f * diff + 0.05f;
                iDel[0] = scaledDelay(142, size);
                iDel[1] = scaledDelay(107, size);
                iDel[2] = scaledDelay(379, size);
                iDel[3] = scaledDelay(277, size);
                sideG = spread * 1.4f;
                t = detail::clampf(tone, -1.0f, 1.0f);
                detail::equalPower(mix, mixD, mixW);
                refreshPlate_(time, size, diff);
                refreshHall_(size);
                refreshEarly_(size);
            }

            const float dryL = L[i];
            const float dryR = R[i];

            preL_.write(dryL);
            preR_.write(dryR);
            const float pL = preL_.readLinear(preS);
            const float pR = preR_.readLinear(preS);

            // Input bandwidth + tank damping: update cutoffs every 16 samples.
            if ((filtCounter_++ & 15) == 0) {
                const float bwHz = detail::mapLog(1.0f - 0.55f * damp, 4000.0f, 18000.0f);
                if (std::fabs(bwHz - lastBwHz_) > 1.0f) {
                    bwL_.setCutoff(bwHz, sr_);
                    bwR_.setCutoff(bwHz, sr_);
                    lastBwHz_ = bwHz;
                }
                const float dampHz = detail::mapLog(1.0f - damp, 1200.0f, 14000.0f);
                const float hpHz = 18.0f + loDamp * 320.0f;
                if (std::fabs(dampHz - lastDampHz_) > 1.0f || std::fabs(hpHz - lastHpHz_) > 0.5f) {
                    for (int t = 0; t < 4; ++t) tankDamp_[t].setCutoff(dampHz, sr_);
                    tankHpL_.setCutoff(hpHz, sr_);
                    tankHpR_.setCutoff(hpHz, sr_);
                    for (int k = 0; k < 8; ++k) {
                        fdnLp_[k].setCutoff(dampHz, sr_);
                        fdnHp_[k].setCutoff(hpHz, sr_);
                    }
                    lastDampHz_ = dampHz;
                    lastHpHz_ = hpHz;
                }
                tiltL_.setCutoff(1200.0f, sr_);
                tiltR_.setCutoff(1200.0f, sr_);
            }
            float sL = bwL_.process(pL);
            float sR = bwR_.process(pR);

            // Input diffusion (four series allpasses), same structure both types.
            // Original lengths at 29761 Hz: 142, 107, 379, 277.
            sL = inApL_[0].process(sL, iDel[0], id1);
            sL = inApL_[1].process(sL, iDel[1], id1);
            sL = inApL_[2].process(sL, iDel[2], id2);
            sL = inApL_[3].process(sL, iDel[3], id2);
            sR = inApR_[0].process(sR, iDel[0] + 2, id1);
            sR = inApR_[1].process(sR, iDel[1] + 3, id1);
            sR = inApR_[2].process(sR, iDel[2] + 1, id2);
            sR = inApR_[3].process(sR, iDel[3] + 4, id2);

            float wetL = 0.0f, wetR = 0.0f;
            if (type == 0) {
                processPlate(sL, sR, time, damp, loDamp, size, diff, wetL, wetR);
            } else {
                processHall(sL, sR, time, damp, loDamp, size, spread, wetL, wetR);
            }

            // Early reflections (short, useful mainly for Hall; quiet for Plate).
            early_.write(0.5f * (pL + pR));
            float erL = 0.0f, erR = 0.0f;
            earlyTaps(erL, erR);
            wetL += erAmt * erL;
            wetR += erAmt * erR;

            // Stereo spread: mid/side width.
            const float mid = 0.5f * (wetL + wetR);
            const float side = 0.5f * (wetL - wetR);
            wetL = mid + side * sideG;
            wetR = mid - side * sideG;

            // Tone tilt: a one-pole LP vs the dry wet, mixed. Positive = brighter.
            const float lpL = tiltL_.process(wetL);
            const float lpR = tiltR_.process(wetR);
            // tone ∈ [-1,1]: +1 emphasises the residual HF, -1 emphasises the LP.
            if (t >= 0.0f) {
                wetL = wetL + t * (wetL - lpL);
                wetR = wetR + t * (wetR - lpR);
            } else {
                wetL = wetL + t * (wetL - lpL); // t negative: subtract HF
                wetR = wetR + t * (wetR - lpR);
            }

            wetL = dcL_.process(wetL);
            wetR = dcR_.process(wetR);

            // True ceiling at -0.3 dBFS. The previous softClip(x*0.85)/0.85
            // makeup could still reach 1/0.85 ≈ 1.176.
            wetL = detail::safetyClip(wetL);
            wetR = detail::safetyClip(wetR);

            detail::mixEqualPowerGains(dryL, dryR, wetL, wetR, mixD, mixW, L[i], R[i]);
            L[i] = detail::safetyClip(L[i]);
            R[i] = detail::safetyClip(R[i]);
        }
    }

private:
    // Scale a delay given in samples at the original 29761 Hz design rate.
    int scaledDelay(int orig, float size) const {
        const float s = (float)(orig * sr_ / 29761.0) * size;
        const int d = (int)(s + 0.5f);
        return d < 2 ? 2 : d;
    }
    float scaledDelayF(int orig, float size) const {
        const float s = (float)(orig * sr_ / 29761.0) * size;
        return s < 2.0f ? 2.0f : s;
    }

    // Per-line decay gain for a delay of `sec` and RT60 `rt`.
    static float decayGain(float sec, float rt) {
        if (rt < 0.05f) rt = 0.05f;
        if (sec < 1.0e-4f) sec = 1.0e-4f;
        const float g = std::pow(10.0f, -3.0f * sec / rt);
        return detail::clampf(g, 0.0f, 0.98f);
    }

    void processPlate(float inL, float inR, float rt, float damp, float loDamp,
                      float size, float diff, float& outL, float& outR) {
        // Slow, shallow modulation on the two decay-diffusion-1 allpasses.
        lfoPh_ = detail::wrap01(lfoPh_ + 0.15f / (float)sr_);
        const float mod1 = std::sin(detail::kTwoPi * lfoPh_);
        const float mod2 = std::sin(detail::kTwoPi * detail::wrap01(lfoPh_ + 0.31f));
        (void)rt; (void)size; (void)diff;
        const float ap0 = plateAp0b_ + plateExc_ * mod1;
        const float ap1 = plateAp1b_ + plateExc_ * mod2;
        const int dl0 = plateDl0_;
        const int dl1 = plateDl1_;
        const int ap2 = plateAp2_;
        const int ap3 = plateAp3_;
        const int dl2 = plateDl2_;
        const int dl3 = plateDl3_;
        const float dd1 = plateDd1_;
        const float dd2 = plateDd2_;
        const float decaySafe = plateDecaySafe_;

        (void)damp;
        (void)loDamp;
        const float in = 0.5f * (inL + inR);

        // Left chain.
        float l = in + decaySafe * tankFbR_;
        l = tankAp_[0].processMod(l, ap0, dd1);
        tankDl_[0].write(l);
        l = tankDl_[0].readInt(dl0);
        l = tankDamp_[0].process(l);
        l = tankHpL_.process(l);
        l *= decaySafe;
        l = tankAp_[1].process(l, ap2, dd2);
        tankDl_[1].write(detail::flushDenorm(l));
        tankFbL_ = tankDl_[1].readInt(dl2);

        // Right chain.
        float r = in + decaySafe * tankFbL_;
        r = tankAp_[2].processMod(r, ap1, dd1);
        tankDl_[2].write(r);
        r = tankDl_[2].readInt(dl1);
        r = tankDamp_[1].process(r);
        r = tankHpR_.process(r);
        r *= decaySafe;
        r = tankAp_[3].process(r, ap3, dd2);
        tankDl_[3].write(detail::flushDenorm(r));
        tankFbR_ = tankDl_[3].readInt(dl3);

        // Output taps (indices cached in refreshPlate_).
        // Left:  0.6*( dl0[266] + dl0[2974] - apR[1913] + dl1[1996] - dl2[1996] - ap3[187] - dl3[1066] )
        // Mapping onto our storage: tankDl_[0]=dl 4453 (left1), tankDl_[1]=dl 3720 (left2),
        //                           tankDl_[2]=dl 4217 (right1), tankDl_[3]=dl 3163 (right2)
        //                           tankAp_[2] is right AP 908, tankAp_[3] is right AP 2656,
        //                           tankAp_[0] is left AP 672, tankAp_[1] is left AP 1800.
        outL = 0.6f * (
            tankDl_[0].readInt(plateTapD_[0]) + tankDl_[0].readInt(plateTapD_[1])
            - tankAp_[2].dl_.readInt(plateTapD_[2]) + tankDl_[2].readInt(plateTapD_[3])
            - tankDl_[1].readInt(plateTapD_[4]) - tankAp_[3].dl_.readInt(plateTapD_[5])
            - tankDl_[3].readInt(plateTapD_[6])
        );
        outR = 0.6f * (
            tankDl_[2].readInt(plateTapD_[7]) + tankDl_[2].readInt(plateTapD_[8])
            - tankAp_[1].dl_.readInt(plateTapD_[9]) + tankDl_[1].readInt(plateTapD_[10])
            - tankDl_[3].readInt(plateTapD_[11]) - tankAp_[0].dl_.readInt(plateTapD_[12])
            - tankDl_[0].readInt(plateTapD_[13])
        );
    }

    void processHall(float inL, float inR, float rt, float damp, float loDamp,
                     float size, float /*spread*/, float& outL, float& outR) {
        // Slow decorrelated modulation on four lines.
        lfoPh_ = detail::wrap01(lfoPh_ + 0.11f / (float)sr_);

        (void)damp;
        (void)loDamp;

        float x[8];
        const float inMixL = inL;
        const float inMixR = inR;
        // Distribute input across the lines with a fixed sign pattern.
        static constexpr float kInSign[8] = {1.f, -1.f, 1.f, 1.f, -1.f, 1.f, -1.f, 1.f};

        (void)size;
        for (int k = 0; k < 8; ++k) {
            const float mod = std::sin(detail::kTwoPi * detail::wrap01(lfoPh_ + 0.07f * (float)k));
            const float dS = hallBaseS_[k] + mod * hallModS_;
            const float d = detail::clampf(dS, 4.0f, hallMaxD_[k]);
            const float sec = d / (float)sr_;
            const float g = decayGain(sec, rt);

            float y = fdn_[k].readHermite(d);
            y = fdnLp_[k].process(y);
            y = fdnHp_[k].process(y);
            x[k] = detail::flushDenorm(y * g);
        }

        // Hadamard mixing (energy-preserving).
        detail::hadamard8(x);

        for (int k = 0; k < 8; ++k) {
            const float inj = 0.5f * ((k & 1) ? inMixR : inMixL) * kInSign[k];
            fdn_[k].write(detail::flushDenorm(x[k] + inj));
        }

        // Stereo pickup: two complementary weighted sums.
        outL = x[0] + x[1] - x[2] + x[3] - x[4] + x[5] - x[6] + x[7];
        outR = x[0] - x[1] + x[2] - x[3] + x[4] - x[5] + x[6] - x[7];
        // Scale: Hadamard already * 1/sqrt(8); the sums are ~sqrt(8) in RMS for
        // uncorrelated taps, so a 0.35-ish trim keeps impulse peaks reasonable.
        outL *= 0.40f;
        outR *= 0.40f;
    }

    int clampTap_(const detail::DelayLine& dl, int orig, float size) const {
        const int d = scaledDelay(orig, size);
        const int maxd = dl.maxDelay() - 1;
        return d < 1 ? 1 : (d > maxd ? maxd : d);
    }
    int clampTapAp_(const detail::AllpassDelay& ap, int orig, float size) const {
        const int d = scaledDelay(orig, size);
        const int maxd = ap.dl_.maxDelay() - 1;
        return d < 1 ? 1 : (d > maxd ? maxd : d);
    }

    void refreshPlate_(float rt, float size, float diff) {
        plateExc_ = (16.0f * (float)sr_ / 29761.0f) * (0.4f + 0.6f * size * 0.5f);
        plateAp0b_ = scaledDelayF(672, size);
        plateAp1b_ = scaledDelayF(908, size);
        plateDd1_ = 0.70f * (0.4f + 0.6f * diff);
        plateDd2_ = 0.50f * (0.4f + 0.6f * diff);
        plateDl0_ = scaledDelay(4453, size);
        plateDl1_ = scaledDelay(4217, size);
        plateAp2_ = scaledDelay(1800, size);
        plateAp3_ = scaledDelay(2656, size);
        plateDl2_ = scaledDelay(3720, size);
        plateDl3_ = scaledDelay(3163, size);
        const float d0 = decayGain((float)plateDl0_ / (float)sr_, rt);
        const float d1 = decayGain((float)plateDl1_ / (float)sr_, rt);
        const float d2 = decayGain((float)plateDl2_ / (float)sr_, rt);
        const float d3 = decayGain((float)plateDl3_ / (float)sr_, rt);
        plateDecaySafe_ = detail::clampf(0.25f * (d0 + d1 + d2 + d3), 0.0f, 0.96f);
        plateTapD_[0]  = clampTap_(tankDl_[0], 266, size);
        plateTapD_[1]  = clampTap_(tankDl_[0], 2974, size);
        plateTapD_[2]  = clampTapAp_(tankAp_[2], 1913, size);
        plateTapD_[3]  = clampTap_(tankDl_[2], 1996, size);
        plateTapD_[4]  = clampTap_(tankDl_[1], 1996, size);
        plateTapD_[5]  = clampTapAp_(tankAp_[3], 187, size);
        plateTapD_[6]  = clampTap_(tankDl_[3], 1066, size);
        plateTapD_[7]  = clampTap_(tankDl_[2], 353, size);
        plateTapD_[8]  = clampTap_(tankDl_[2], 3627, size);
        plateTapD_[9]  = clampTapAp_(tankAp_[1], 1228, size);
        plateTapD_[10] = clampTap_(tankDl_[1], 2673, size);
        plateTapD_[11] = clampTap_(tankDl_[3], 2111, size);
        plateTapD_[12] = clampTapAp_(tankAp_[0], 335, size);
        plateTapD_[13] = clampTap_(tankDl_[0], 121, size);
    }

    void refreshHall_(float size) {
        static constexpr float kMs[8] = {
            19.11f, 23.17f, 27.83f, 31.43f, 37.19f, 41.53f, 43.87f, 47.71f
        };
        hallModS_ = detail::msToSamples(0.35f, sr_);
        for (int k = 0; k < 8; ++k) {
            hallBaseS_[k] = detail::msToSamples(kMs[k] * size, sr_);
            hallMaxD_[k] = (float)fdn_[k].maxDelay() - 2.0f;
        }
    }

    void refreshEarly_(float size) {
        static constexpr float kErMs[8] = {7.1f, 11.3f, 13.7f, 17.9f, 19.4f, 23.1f, 29.6f, 37.2f};
        const float maxD = (float)early_.maxDelay() - 1.0f;
        const float scale = 0.6f + 0.6f * size * 0.5f;
        for (int t = 0; t < 8; ++t)
            earlyD_[t] = detail::clampf(detail::msToSamples(kErMs[t] * scale, sr_), 1.0f, maxD);
    }

    void earlyTaps(float& erL, float& erR) {
        static constexpr float kErG[8]   = {0.70f, 0.58f, 0.50f, 0.42f, 0.35f, 0.30f, 0.24f, 0.18f};
        static constexpr int   kErCh[8]  = {0, 1, 0, 1, 0, 1, 0, 1};
        erL = erR = 0.0f;
        for (int t = 0; t < 8; ++t) {
            const float s = early_.readLinear(earlyD_[t]) * kErG[t];
            if (kErCh[t] == 0) erL += s;
            else erR += s;
        }
    }

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];

    detail::DelayLine preL_, preR_, early_;
    detail::AllpassDelay inApL_[4], inApR_[4];

    detail::AllpassDelay tankAp_[4];
    detail::DelayLine tankDl_[4];
    detail::OnePoleLP tankDamp_[4];
    detail::OnePoleHP tankHpL_, tankHpR_;
    float tankFbL_ = 0.0f, tankFbR_ = 0.0f;

    detail::DelayLine fdn_[8];
    detail::OnePoleLP fdnLp_[8];
    detail::OnePoleHP fdnHp_[8];

    detail::OnePoleLP bwL_, bwR_, tiltL_, tiltR_;
    detail::DCBlocker dcL_, dcR_;
    float lfoPh_ = 0.0f;
    float lastBwHz_ = -1.0f, lastDampHz_ = -1.0f, lastHpHz_ = -1.0f;
    int filtCounter_ = 0;

    // Cached tank geometry (refreshed when Time/Size/Diffuse settle).
    float plateExc_ = 0, plateAp0b_ = 0, plateAp1b_ = 0;
    float plateDd1_ = 0, plateDd2_ = 0, plateDecaySafe_ = 0;
    int plateDl0_ = 2, plateDl1_ = 2, plateAp2_ = 2, plateAp3_ = 2;
    int plateDl2_ = 2, plateDl3_ = 2;
    int plateTapD_[14] {};
    float hallBaseS_[8] {}, hallMaxD_[8] {}, hallModS_ = 0;
    float earlyD_[8] {};
};

} // namespace fx
} // namespace purezen

#endif

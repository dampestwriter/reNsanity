#include "engine/sound/spu2_dsp.h"

#include <cmath>
#include <cstring>
#include <algorithm>

namespace ps2r::sound::spu2 {

namespace {

std::array<int16_t, 512> MakeGauss() {
    std::array<int16_t, 512> t{};
    for (int j = 0; j < 512; ++j) {
        const double x = (512 - j) / 256.0, x2 = x * x;
        t[size_t(j)] = int16_t(std::lround(23005.1 * std::exp(-1.42 * x2 - 0.13 * x2 * x2) - 37.9));
    }
    return t;
}

}

const std::array<int16_t, 512> kGauss = MakeGauss();

namespace {

uint16_t g_presets[kEffectModes][32] = {};
uint32_t g_area_halfwords[kEffectModes] = {};

constexpr size_t kLibsdSize = 28573;
constexpr uint64_t kLibsdFnv = 0x296A66B3DCAA5C81ull;
constexpr size_t kAreaAt = 0x4AF8, kPresetAt = 0x4B24, kPresetStride = 0x44;
constexpr uint32_t kFallbackArea = 8;

uint64_t Fnv1a(const uint8_t* p, size_t n) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

}

bool LoadEffectTables(const uint8_t* libsd, size_t size) {
    if (!libsd || size != kLibsdSize || Fnv1a(libsd, size) != kLibsdFnv) return false;
    for (int m = 0; m < kEffectModes; ++m) {
        const uint8_t* area = libsd + kAreaAt + size_t(m) * 4;
        g_area_halfwords[m] = (uint32_t(area[0]) | uint32_t(area[1]) << 8 | uint32_t(area[2]) << 16 | uint32_t(area[3]) << 24) * 4;
        for (int r = 0; r < 32; ++r) {
            const uint8_t* v = libsd + kPresetAt + size_t(m) * kPresetStride + size_t(r) * 2;
            g_presets[m][r] = uint16_t(v[0] | v[1] << 8);
        }
    }
    return true;
}

namespace {

constexpr int kTaps = 39;
double BesselI0(double x) {
    double sum = 1.0, term = 1.0;
    for (int k = 1; k < 40; ++k) {
        term *= (x / (2.0 * k)) * (x / (2.0 * k));
        sum += term;
    }
    return sum;
}

std::array<int16_t, kTaps> MakeHalfBand() {
    constexpr double kBeta = 14.0, kPi = 3.14159265358979323846;
    const int half = kTaps / 2;
    std::array<int16_t, kTaps> t{};
    for (int i = 0; i < kTaps; ++i) {
        const int n = i - half;
        const double sinc = n == 0 ? 1.0 : std::sin(kPi * n / 2.0) / (kPi * n / 2.0);
        const double r = double(n) / half;
        const double window = BesselI0(kBeta * std::sqrt(1.0 - r * r)) / BesselI0(kBeta);
        t[size_t(i)] = int16_t(std::lround(0.5 * sinc * window * 32768.0));
    }
    return t;
}

const std::array<int16_t, kTaps> kDownTaps = MakeHalfBand();
int32_t S16(uint16_t v) { return int16_t(v); }

}

bool RateCounter::Tick(const Rate& r, int32_t& level, int32_t lo, int32_t hi, bool negative) {

    if (r.shift == 0x1F && r.step == 3) return false;
    uint32_t inc = 0x8000u >> std::max(0, int(r.shift) - 11);
    if (r.exponential && !r.decrease && level > 0x6000) inc >>= 2;
    inc = std::max(1u, inc);
    int32_t step = (r.decrease ? -8 + int32_t(r.step) : 7 - int32_t(r.step)) * (1 << std::max(0, 11 - int(r.shift)));
    if (r.exponential && r.decrease) step = int16_t((step * level) >> 15);
    else if (negative) step = -step;
    ticks += inc;
    if (ticks < 0x8000) return false;
    ticks = 0;
    level = std::clamp(level + step, lo, hi);
    return true;
}

void Adsr::Tick() {

    if (phase_ == Sustain && (adsr2_ & 0x1FC0) == 0x1FC0) return;
    switch (phase_) {
    case Attack: {
        const Rate r{(adsr1_ & 0x8000) != 0, false, uint8_t((adsr1_ >> 10) & 0x1F), uint8_t((adsr1_ >> 8) & 3)};
        if (counter_.Tick(r, level_, 0, 0x7FFF) && level_ >= 0x7FFF) phase_ = Decay;
        break;
    }
    case Decay: {
        const Rate r{true, true, uint8_t((adsr1_ >> 4) & 0xF), 0};
        const int32_t sustain = ((adsr1_ & 0xF) + 1) << 11;
        if (counter_.Tick(r, level_, 0, 0x7FFF) && level_ <= sustain) phase_ = Sustain;
        break;
    }
    case Sustain: {
        const Rate r{(adsr2_ & 0x8000) != 0, (adsr2_ & 0x4000) != 0, uint8_t((adsr2_ >> 8) & 0x1F), uint8_t((adsr2_ >> 6) & 3)};
        counter_.Tick(r, level_, 0, 0x7FFF);
        break;
    }
    case Release: {
        const Rate r{(adsr2_ & 0x20) != 0, true, uint8_t(adsr2_ & 0x1F), 0};
        if (counter_.Tick(r, level_, 0, 0x7FFF) && level_ <= 0) phase_ = Off;
        break;
    }
    case Off: break;
    }
}

void Volume::Write(uint16_t reg) {
    reg_ = reg;
    counter_ = {};
    if (!(reg & 0x8000)) level_ = int16_t(uint16_t(reg << 1));
}

void Volume::Tick() {
    if (!(reg_ & 0x8000)) return;
    const bool exponential = reg_ & 0x4000, decrease = reg_ & 0x2000, negative = reg_ & 0x1000;
    const Rate r{exponential, decrease, uint8_t((reg_ >> 2) & 0x1F), uint8_t(reg_ & 3)};

    const int32_t lo = !decrease ? -32768 : (negative && !exponential) ? -32768 : 0;
    const int32_t hi = decrease && negative && !exponential ? 0 : 32767;
    counter_.Tick(r, level_, lo, hi, negative && !(exponential && decrease));
}

Reverb::Reverb() { SetMode(0, 0, 0, true); }

void Reverb::SetMode(int mode, uint16_t delay, uint16_t feedback, bool clear) {
    if (mode < 0 || mode >= kEffectModes) return;
    mode_ = mode;
    std::copy(std::begin(g_presets[mode]), std::end(g_presets[mode]), regs_.begin());
    if (mode == 7 || mode == 8) {
        const uint16_t d = uint16_t((delay + 1) << 5);
        regs_[7] = uint16_t(((feedback << 7) + feedback) << 1);
        regs_[10] = uint16_t((d << 1) - regs_[0]);
        regs_[11] = uint16_t(d - regs_[1]);
        regs_[16] = uint16_t(regs_[17] + d);
        regs_[12] = uint16_t(regs_[13] + d);
        regs_[27] = uint16_t(regs_[29] + d);
        regs_[26] = uint16_t(regs_[28] + d);
    }
    const uint32_t size = g_area_halfwords[mode] ? g_area_halfwords[mode] : kFallbackArea;
    if (clear || area_.size() != size) area_.assign(size, 0);
    PrepareAddresses();
}

void Reverb::PrepareAddresses() {
    const int32_t size = int32_t(area_.size());
    area_cursor_ = (cycle_ >> 1) % uint32_t(size);
    const auto& g = regs_;
    auto addr = [&](int i) { return int32_t(g[i]) * 4; };
    for (int r = 0; r < 2; ++r) {
        const int32_t raw[14] = {
            addr(r ? 17 : 16), addr(r ? 11 : 10) - 1,
            addr(r ? 24 : 25), addr(r ? 19 : 18) - 1,
            addr(r ? 13 : 12), addr(r ? 15 : 14), addr(r ? 21 : 20), addr(r ? 23 : 22),
            addr(r ? 27 : 26) - addr(0), addr(r ? 29 : 28) - addr(1),
            addr(r ? 11 : 10), addr(r ? 19 : 18), addr(r ? 27 : 26), addr(r ? 29 : 28)};
        for (int i = 0; i < 14; ++i) {
            const int32_t x = raw[i] % size;
            offsets_[r][i] = uint32_t(x < 0 ? x + size : x);
        }
    }
}

uint32_t Reverb::At(uint32_t offset) const {
    const uint32_t size = uint32_t(area_.size());
    const uint32_t x = area_cursor_ + offset;
    return x >= size ? x - size : x;
}

int32_t Reverb::Down(int channel) const {
    int64_t acc = 0;
    for (int i = 0; i < 19; i += 2) acc += int64_t(down_[channel][(pos_ - kTaps + i) & 63]) * kDownTaps[i];
    acc += int64_t(down_[channel][(pos_ - kTaps + 19) & 63]) * kDownTaps[19];
    for (int i = 20; i < kTaps; i += 2) acc += int64_t(down_[channel][(pos_ - kTaps + i) & 63]) * kDownTaps[i];
    return Limit(acc >> 15);
}

void Reverb::Up(int32_t& left, int32_t& right) const {
    int64_t l = 0, r = 0;
    auto tap = [&](int i, int32_t coeff) {
        const uint32_t k = (pos_ - kTaps + i) & 63;
        l += int64_t(up_[0][k]) * coeff;
        r += int64_t(up_[1][k]) * coeff;
    };
    for (int i = 0; i < 19; i += 2) tap(i, kDownTaps[i] * 2);
    tap(19, 32767);
    for (int i = 20; i < kTaps; i += 2) tap(i, kDownTaps[i] * 2);
    left = Limit(l >> 15);
    right = Limit(r >> 15);
}

void Reverb::Tick(int32_t in_left, int32_t in_right, int32_t& out_left, int32_t& out_right) {
    down_[0][pos_] = Limit(in_left);
    down_[1][pos_] = Limit(in_right);
    const int R = int(cycle_ & 1);
    const auto& g = regs_;
    const auto& off = offsets_[R];
    auto A = [&](int index) -> int32_t { return area_[At(off[index])]; };

    auto MUL = [](int32_t a, int32_t b) { return int32_t((int64_t(a) * b) >> 15); };
    const int32_t in = MUL(S16(R ? g[31] : g[30]), Down(R));
    const int32_t viir = S16(g[2]), vwall = S16(g[7]), vapf1 = S16(g[8]), vapf2 = S16(g[9]);
    const int32_t same = MUL(viir, in + MUL(vwall, A(0)) - A(1)) + A(1);
    const int32_t diff = MUL(viir, in + MUL(vwall, A(2)) - A(3)) + A(3);
    int32_t out = MUL(S16(g[3]), A(4)) + MUL(S16(g[4]), A(5)) + MUL(S16(g[5]), A(6)) + MUL(S16(g[6]), A(7));
    const int32_t apf1_src = A(8);

    const int32_t apf1 = Limit(out - MUL(vapf1, apf1_src));
    out = apf1_src + MUL(vapf1, apf1);
    const int32_t apf2_src = A(9);
    const int32_t apf2 = Limit(out - MUL(vapf2, apf2_src));
    out = apf2_src + MUL(vapf2, apf2);
    if (enabled_) {
        area_[At(off[10])] = Limit(same);
        area_[At(off[11])] = Limit(diff);
        area_[At(off[12])] = Limit(apf1);
        area_[At(off[13])] = Limit(apf2);
    }
    up_[R][pos_] = Limit(out);
    up_[R ^ 1][pos_] = 0;
    pos_ = (pos_ + 1) & 63;
    ++cycle_;
    if (cycle_ == 0) area_cursor_ = 0;
    else if (!(cycle_ & 1) && ++area_cursor_ == area_.size()) area_cursor_ = 0;
    Up(out_left, out_right);
}

}

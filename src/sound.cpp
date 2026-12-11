#include "sound.h"
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <spawn.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
using namespace std;

extern char** environ;

namespace {

const int RATE = 22050;
enum Wave { SQUARE, PULSE, TRIANGLE, NOISE };

string soundDir;
string player;
bool available = false;
bool muted = false;
bool musicWanted = false;
pid_t musicPid = -1;
long long lastPlayed[SFX_COUNT] = {};
const char* sfxNames[SFX_COUNT] = {"move", "rotate", "drop", "lock", "clear", "tetris", "hold", "over", "select", "level"};

long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

double midiFreq(int m) {
    return 440.0 * pow(2.0, (m - 69) / 12.0);
}

void addTone(vector<float>& buf, int start, double freq, double endFreq, int ms, Wave w, float vol, bool sustain) {
    int n = RATE * ms / 1000;
    if ((int)buf.size() < start + n) buf.resize(start + n, 0.0f);
    double phase = 0;
    unsigned noise = 22222;
    for (int i = 0; i < n; i++) {
        double t = (double)i / n;
        double f = freq + (endFreq - freq) * t;
        phase += f / RATE;
        double p = phase - floor(phase);
        double s;
        if (w == SQUARE) s = p < 0.5 ? 1.0 : -1.0;
        else if (w == PULSE) s = p < 0.25 ? 1.0 : -1.0;
        else if (w == TRIANGLE) s = 4.0 * fabs(p - 0.5) - 1.0;
        else {
            noise = noise * 1103515245u + 12345u;
            s = ((noise >> 16) & 0x7fff) / 16383.5 - 1.0;
        }
        double attack = fmin(1.0, i / (RATE * 0.004));
        double env = sustain ? (t < 0.85 ? 1.0 : (1.0 - t) / 0.15) : pow(1.0 - t, 1.6);
        buf[start + i] += (float)(s * vol * attack * env);
    }
}

void writeWav(const string& path, const vector<float>& buf) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return;
    uint32_t dataBytes = buf.size() * 2;
    uint32_t riffSize = 36 + dataBytes;
    uint32_t fmtSize = 16, rate = RATE, byteRate = RATE * 2;
    uint16_t pcm = 1, channels = 1, align = 2, bits = 16;
    fwrite("RIFF", 1, 4, f);
    fwrite(&riffSize, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);
    fwrite(&fmtSize, 4, 1, f);
    fwrite(&pcm, 2, 1, f);
    fwrite(&channels, 2, 1, f);
    fwrite(&rate, 4, 1, f);
    fwrite(&byteRate, 4, 1, f);
    fwrite(&align, 2, 1, f);
    fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f);
    fwrite(&dataBytes, 4, 1, f);
    for (float v : buf) {
        float c = v > 1.0f ? 1.0f : (v < -1.0f ? -1.0f : v);
        int16_t s = (int16_t)(c * 32000);
        fwrite(&s, 2, 1, f);
    }
    fclose(f);
}

void arpeggio(vector<float>& buf, const vector<int>& notes, int ms, float vol) {
    int pos = 0;
    for (int m : notes) {
        addTone(buf, pos, midiFreq(m), midiFreq(m), ms + 30, PULSE, vol, false);
        pos += RATE * ms / 1000;
    }
}

vector<float> makeSfx(Sfx s) {
    vector<float> b;
    switch (s) {
    case SFX_MOVE: addTone(b, 0, 1050, 900, 22, PULSE, 0.22f, false); break;
    case SFX_ROTATE: addTone(b, 0, 620, 1240, 55, PULSE, 0.22f, false); break;
    case SFX_DROP:
        addTone(b, 0, 0, 0, 70, NOISE, 0.30f, false);
        addTone(b, 0, 260, 55, 130, TRIANGLE, 0.55f, false);
        break;
    case SFX_LOCK: addTone(b, 0, 190, 110, 70, TRIANGLE, 0.45f, false); break;
    case SFX_CLEAR: arpeggio(b, {72, 76, 79, 84}, 45, 0.22f); break;
    case SFX_TETRIS: arpeggio(b, {72, 76, 79, 84, 88, 91, 96}, 50, 0.22f); break;
    case SFX_HOLD: addTone(b, 0, 520, 780, 80, TRIANGLE, 0.45f, false); break;
    case SFX_OVER: arpeggio(b, {67, 63, 60, 55, 48}, 170, 0.22f); break;
    case SFX_SELECT: arpeggio(b, {83, 88}, 35, 0.18f); break;
    case SFX_LEVEL: arpeggio(b, {76, 79, 84, 88, 91}, 60, 0.20f); break;
    default: break;
    }
    return b;
}

vector<float> makeMusic() {
    const int eighth = 190;
    const int eighthSamples = RATE * eighth / 1000;
    const int lead[][2] = {
        {69, 2}, {72, 1}, {76, 1}, {74, 2}, {72, 1}, {71, 1},
        {69, 2}, {65, 1}, {69, 1}, {72, 2}, {69, 2},
        {67, 2}, {72, 1}, {76, 1}, {79, 2}, {76, 1}, {72, 1},
        {74, 3}, {71, 1}, {67, 2}, {71, 2},
        {76, 2}, {81, 1}, {76, 1}, {72, 2}, {76, 1}, {74, 1},
        {72, 2}, {69, 1}, {72, 1}, {77, 2}, {76, 1}, {74, 1},
        {71, 2}, {74, 1}, {79, 1}, {77, 2}, {74, 1}, {71, 1},
        {76, 4}, {68, 2}, {71, 2},
    };
    const int roots[] = {45, 41, 48, 43, 45, 41, 43, 40};
    vector<float> b;
    for (int pass = 0; pass < 2; pass++) {
        int base = pass * 64 * eighthSamples;
        int pos = base;
        for (auto& n : lead) {
            int ms = n[1] * eighth;
            int note = pass == 1 && n[1] >= 2 ? n[0] + 12 : n[0];
            addTone(b, pos, midiFreq(note), midiFreq(note), ms - 15, PULSE, pass == 1 ? 0.10f : 0.13f, true);
            if (pass == 1) addTone(b, pos, midiFreq(n[0]), midiFreq(n[0]), ms - 15, TRIANGLE, 0.10f, true);
            pos += n[1] * eighthSamples;
        }
        for (int bar = 0; bar < 8; bar++)
            for (int e = 0; e < 8; e++) {
                int start = base + (bar * 8 + e) * eighthSamples;
                int note = roots[bar] + (e % 2 ? 12 : 0);
                addTone(b, start, midiFreq(note), midiFreq(note), eighth - 20, TRIANGLE, 0.28f, true);
                addTone(b, start, 0, 0, 18, NOISE, e % 4 == 2 ? 0.07f : 0.03f, false);
            }
    }
    return b;
}

pid_t spawnPlayer(const string& file, const char* volume) {
    if (!available) return -1;
    vector<string> args;
    args.push_back(player);
    if (player.find("afplay") != string::npos) {
        args.push_back("-v");
        args.push_back(volume);
    } else if (player.find("aplay") != string::npos && player.find("paplay") == string::npos) {
        args.push_back("-q");
    }
    args.push_back(file);
    vector<char*> argv;
    for (auto& a : args) argv.push_back(&a[0]);
    argv.push_back(nullptr);
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_addopen(&fa, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_addopen(&fa, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
    posix_spawn_file_actions_addopen(&fa, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
    pid_t pid = -1;
    if (posix_spawn(&pid, player.c_str(), &fa, nullptr, argv.data(), environ) != 0) pid = -1;
    posix_spawn_file_actions_destroy(&fa);
    return pid;
}

}

void initSound() {
    const char* candidates[] = {"/usr/bin/afplay", "/usr/bin/paplay", "/usr/bin/aplay"};
    for (const char* c : candidates)
        if (access(c, X_OK) == 0) {
            player = c;
            available = true;
            break;
        }
    if (!available) return;
    signal(SIGCHLD, SIG_IGN);
    const char* tmp = getenv("TMPDIR");
    soundDir = string(tmp && *tmp ? tmp : "/tmp");
    if (soundDir.back() != '/') soundDir += '/';
    soundDir += "terris-sounds-" + to_string(getuid());
    mkdir(soundDir.c_str(), 0700);
    for (int i = 0; i < SFX_COUNT; i++) writeWav(soundDir + "/" + sfxNames[i] + ".wav", makeSfx((Sfx)i));
    writeWav(soundDir + "/music.wav", makeMusic());
}

bool soundAvailable() {
    return available;
}

void playSfx(Sfx s) {
    if (!available || muted) return;
    long long t = nowMs();
    if (t - lastPlayed[s] < 35) return;
    lastPlayed[s] = t;
    spawnPlayer(soundDir + "/" + sfxNames[s] + ".wav", "0.9");
}

void startMusic() {
    musicWanted = true;
    updateMusic();
}

void stopMusic() {
    musicWanted = false;
    if (musicPid > 0) kill(musicPid, SIGTERM);
    musicPid = -1;
}

void updateMusic() {
    if (!available || muted || !musicWanted) return;
    if (musicPid > 0 && kill(musicPid, 0) == 0) return;
    musicPid = spawnPlayer(soundDir + "/music.wav", "0.45");
}

void toggleMute() {
    muted = !muted;
    if (muted && musicPid > 0) {
        kill(musicPid, SIGTERM);
        musicPid = -1;
    }
    updateMusic();
}

bool isMuted() {
    return muted || !available;
}

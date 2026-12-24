#pragma once
#include <cstdint>
namespace koyori {
constexpr int sampleRate=24000, maxPhones=64, exampleCount=7;
struct Input {const float* x; int n;};
using Sink=bool (*)(const int16_t*,int);
Input example(int index);
// Eagerly allocate the internal synthesis buffers (hidden-layer planes and
// FFT work area).  Call once at boot before the heap fragments; harmless to
// call again.  render() also allocates lazily when this is not used.
void prealloc();
// Synchronous. Sink receives temporary PCM blocks. Only one active call.
bool render(Input input, Sink sink, bool realFFT=true);
}

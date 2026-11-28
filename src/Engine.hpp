#pragma once
#include <array>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
 void prepare(double sampleRate,int,int) noexcept;
 void reset() noexcept;
 void setParameters(const std::array<float,paramCount>& v) noexcept { params_=v; }
 void process(float* const* channels,int count,int samples) noexcept;
 int latencySamples() const noexcept { return 0; }
private:
 std::array<float,paramCount> params_{};
 std::array<float,2> bassLow_{},subLow_{},harmonicDc_{},harmonicLow_{};
 double rate_{48000.0};
};
}

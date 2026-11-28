#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main(){
 g3x::Engine e;e.prepare(48000,512,1);
 std::array<float,g3x::paramCount> p{};p[g3x::frequencyHz]=100;p[g3x::mix]=1;
 e.setParameters(p);std::vector<float> a(4800);
 for(int i=0;i<4800;++i)a[i]=0.2F*std::sin(6.2831853F*60*i/48000);
 float* ch[]{a.data()};auto original=a;e.process(ch,1,4800);
 for(int i=0;i<4800;++i)if(a[i]!=original[i])return 1;
 e.reset();p[g3x::amount]=1;e.setParameters(p);a=original;ch[0]=a.data();e.process(ch,1,4800);
 float delta=0;for(int i=0;i<4800;++i){if(!std::isfinite(a[i]))return 2;delta+=std::abs(a[i]-original[i]);}
 return delta>1 ? 0 : 3;
}

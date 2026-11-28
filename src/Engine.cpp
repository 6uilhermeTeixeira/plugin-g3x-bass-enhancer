#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
void Engine::prepare(double sampleRate,int,int) noexcept{
 rate_=std::isfinite(sampleRate)?std::clamp(sampleRate,8000.0,192000.0):48000.0;reset();
}
void Engine::reset() noexcept{
 bassLow_.fill(0);subLow_.fill(0);harmonicDc_.fill(0);harmonicLow_.fill(0);
}
void Engine::process(float* const* ch,int count,int samples) noexcept{
 if(!ch||samples<=0)return;
 count=std::clamp(count,0,2);
 const double pi=3.14159265358979323846;
 const float freq=std::clamp(params_[frequencyHz],35.0F,180.0F);
 const float a=static_cast<float>(1.0-std::exp(-2.0*pi*freq/rate_));
 const float b=static_cast<float>(1.0-std::exp(-2.0*pi*25.0/rate_));
 const float c=static_cast<float>(1.0-std::exp(-2.0*pi*20.0/rate_));
 const float d=static_cast<float>(1.0-std::exp(-2.0*pi*1500.0/rate_));
 const float amount=std::clamp(params_[g3x::amount],0.0F,1.0F);
 const float balance=std::clamp(params_[harmonicBalance],0.0F,1.0F);
 const float wetMix=std::clamp(params_[mix],0.0F,1.0F);
 const float gain=std::pow(10.0F,std::clamp(params_[outputDb],-18.0F,12.0F)/20.0F);
 for(int i=0;i<samples;++i){
   float dry[2]{},bass[2]{},generated[2]{};
   for(int k=0;k<count;++k){
     if(!ch[k])continue;
     dry[k]=std::isfinite(ch[k][i])?ch[k][i]:0.0F;
     bassLow_[k]+=a*(dry[k]-bassLow_[k]);
     subLow_[k]+=b*(dry[k]-subLow_[k]);
     bass[k]=bassLow_[k]-subLow_[k];
   }
   if(count==2 && params_[monoBass]>0.5F)bass[0]=bass[1]=(bass[0]+bass[1])*0.5F;
   for(int k=0;k<count;++k){
     if(!ch[k])continue;
     const float x=std::clamp(bass[k]*3.0F,-2.0F,2.0F);
     const float raw=(1.0F-balance)*(x*x)+balance*(x*x*x);
     harmonicDc_[k]+=c*(raw-harmonicDc_[k]);
     const float high=raw-harmonicDc_[k];
     harmonicLow_[k]+=d*(high-harmonicLow_[k]);
     generated[k]=harmonicLow_[k]*0.35F*amount;
     const float wet=dry[k]+generated[k];
     const float output=params_[bypass]>0.5F?dry[k]:(dry[k]*(1.0F-wetMix)+wet*wetMix)*gain;
     ch[k][i]=std::isfinite(output)?output:0.0F;
   }
 }
}
}

#pragma once
#include "imgui.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace blitz {
using Fonts=std::array<ImFont*,4>;
using Color=ImU32;
constexpr Color white=0xffffffff, grey=IM_COL32(154,155,168,255), pink=IM_COL32(255,132,180,255),
    bg=IM_COL32(27,28,34,255), panel=IM_COL32(30,31,38,255), field=IM_COL32(36,37,46,255);
inline float unit(float x){return std::clamp(x,0.f,1.f);}
inline float ease(float x){x=unit(x);return x*x*(3-2*x);}
inline Color mix(Color a,Color b,float t){
    auto c=[&](int n){return int(((a>>n)&255)*(1-t)+((b>>n)&255)*t+.5f);};
    return IM_COL32(c(0),c(8),c(16),c(24));
}
inline Color alpha(Color c,float v){return (c&0xffffff)|(Color(unit(v)*(c>>24))<<24);}
inline float follow(float& value,float target,float rate=18){
    value+=(target-value)*(1-std::exp(-rate*ImGui::GetIO().DeltaTime));
    if(std::abs(value-target)<.00025f)value=target;
    return value;
}
struct Canvas{
    ImDrawList* d;
    Fonts f;
    bool enabled=true;
    bool over(float x,float y,float w,float h)const{
        auto m=ImGui::GetMousePos();
        return enabled&&m.x>=x&&m.x<x+w&&m.y>=y&&m.y<y+h;
    }
    bool hit(float x,float y,float w,float h)const{
        if(!over(x,y,w,h))return false;
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        return ImGui::IsMouseClicked(0);
    }
    void box(float x,float y,float w,float h,Color c,float r=0){
        d->AddRectFilled({x,y},{x+w,y+h},c,r);
    }
    void line(float x,float y,float a,float b,Color c,float w=1){
        d->AddLine({x,y},{a,b},c,w);
    }
    void text(float x,float y,const char* s,Color c=white,float size=15,int font=0,bool center=false){
        auto ft=f[font];
        auto dim=ft->CalcTextSizeA(size,9999,0,s);
        if(center){x-=dim.x*.5f;y-=dim.y*.5f;}
        d->AddText(ft,size,{roundf(x),roundf(y)},c,s);
    }
    // Fit ink bounds rather than advance widths, so the two logo colours share a baseline.
    void wide(float x,float y,float w,float h,const char* s,Color c){
        int n=d->VtxBuffer.Size;
        f[2]->RenderText(d,36,{0,0},c,{-1,-1,1000,1000},s,nullptr,0,false);
        ImVec2 lo{1000,1000},hi{};
        for(int i=n;i<d->VtxBuffer.Size;i++){
            auto p=d->VtxBuffer[i].pos;
            lo.x=std::min(lo.x,p.x);lo.y=std::min(lo.y,p.y);
            hi.x=std::max(hi.x,p.x);hi.y=std::max(hi.y,p.y);
        }
        for(int i=n;i<d->VtxBuffer.Size;i++){
            auto& p=d->VtxBuffer[i].pos;
            p={x+(p.x-lo.x)*w/(hi.x-lo.x),y+(p.y-lo.y)*h/(hi.y-lo.y)};
        }
    }
    void logo(float x,float y,float w,bool bolt){
        float s=w/155,h=15*s;
        if(bolt){
            box(x,y,15,14,white);
            d->AddCircleFilled({x+15,y+3.5f},3.5f,white);
            d->AddCircleFilled({x+15,y+10.5f},3.8f,white);
            d->AddTriangleFilled({x+3,y+8},{x+14,y},{x+9,y+8},bg);
            d->AddTriangleFilled({x+5,y+14},{x+15,y+6},{x+8,y+6},bg);
            x+=21;
        }else{wide(x,y,20*s,h,"B",white);x+=22*s;}
        box(x,y,5*s,h,white);box(x,y+11*s,16*s,4*s,white);
        box(x+19*s,y,5*s,h,white);box(x+26*s,y,19*s,4*s,white);
        box(x+33*s,y,5*s,h,white);
        box(x+47*s,y,20*s,4*s,white);box(x+47*s,y+11*s,20*s,4*s,white);
        d->AddQuadFilled({x+60*s,y+3*s},{x+67*s,y+3*s},{x+54*s,y+12*s},{x+47*s,y+12*s},white);
        box(x+70*s,y+11*s,7*s,4*s,pink);
        wide(x+80*s,y,26*s,h,"C",pink);wide(x+109*s,y,26*s,h,"C",pink);
    }
    void flag(float x,float y,bool ru){
        Color red=IM_COL32(226,31,60,255),blue=IM_COL32(22,67,139,255);
        d->AddCircleFilled({x,y},9,blue);
        if(ru){
            for(int i:{-1,1}){
                d->PushClipRect({x-10,y+(i<0?-10.f:3.f)},{x+10,y+(i<0?-3.f:10.f)},true);
                d->AddCircleFilled({x,y},9,i<0?white:red);
                d->PopClipRect();
            }
        }else{
            for(auto c:{white,red}){
                for(float s:{-1.f,1.f})line(x-6,y-s*6,x+6,y+s*6,c,c==white?3.f:1.f);
                line(x-9,y,x+9,y,c,c==white?5.f:3.f);
                line(x,y-9,x,y+9,c,c==white?5.f:3.f);
            }
        }
    }
    void clock(float x,float y){
        d->AddCircle({x,y},6.6f,grey,24,1.3f);
        line(x,y-4,x,y,grey,1.4f);line(x,y,x+3,y+2,grey,1.4f);
    }
    void toggle(float x,float y,bool& state,float& animation){
        if(hit(x-4,y-6,52,36))state=!state;
        float t=follow(animation,state?1.f:0.f,21);
        Color c=mix(grey,pink,t);
        box(x,y,44,24,mix(field,IM_COL32(58,38,53,255),t),12);
        float px=x+12+20*t;
        for(int i=4;i>0;i--)d->AddCircleFilled({px,y+12},10.f+2*i,alpha(c,.024f));
        d->AddCircleFilled({px,y+12},9.5f,c,32);
        d->AddCircleFilled({px,y+12},3.7f,field);
    }
};
}

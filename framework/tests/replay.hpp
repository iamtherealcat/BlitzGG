#pragma once
#include "loader.hpp"
#include <cstring>
namespace blitz::tests {
inline void replay(Loader& m,int n){
    auto& io=ImGui::GetIO();
    if(n==0||n==2856){Loader fresh(m.fonts); m=fresh; }
    if(n==0)m.russian=true;
    if(n==2856)m.russian=true;
    if(n==239)m.slide=1;
    if(n==1073||n==3350||n==2038||n==2453||n==4031)m.advance();
    if(n==3069)m.language=true;
    if(n==3127)m.russian=false;
    if(n==3155)m.language=false;
    constexpr int scrolls[][2]={{1150,36},{1305,0},{1376,36},{1462,0},{1608,36},{1663,0},
        {3412,36},{3440,0},{3479,36},{3516,0},{3595,36},{3661,0}};
    for(auto& step:scrolls)if(n==step[0])m.targetScroll=float(step[1]);
    constexpr int steps[][2]={{1188,1},{1219,2},{1404,4},{1447,3},{1499,2},{1517,1},{1535,0},{1573,1},{1592,2},{1634,3},{1650,4},{1691,3},{1709,2},{1727,1},{1746,0},{2366,1},{2395,2},{3549,1},{3567,2},{3586,3},{3642,4},{3995,2}};
    for(auto& step:steps)if(n==step[0])m.selected=step[1];
    if(n==1829||n==3750||n==3844)m.option=1;
    if(n==1876||n==3780||n==3880)m.option=0;
    if(n==1960||n==3912)m.switches[0]=true;
    if(n==419||n==670||n==990||n==3290)strcpy_s(m.values[0],n==670?"guest":"player");
    if(n==500||n==3310)strcpy_s(m.values[1],"example");
    if((n>=349&&n<362)||(n>=532&&n<620)||(n>=1050&&n<1073)||(n>=3330&&n<3350))io.AddMousePosEvent(210,351);
    else if((n>=2022&&n<2038)||(n>=2440&&n<2453)||(n>=4004&&n<4031))io.AddMousePosEvent(188,555);
    else if(n>=3127&&n<3155)io.AddMousePosEvent(338,553);
    else if(n>=430&&n<=533)io.AddMousePosEvent(196,293);
    else io.AddMousePosEvent(205,183);
}
inline void input(ImGuiIO& io,int n){
    struct Tap{int frame;float x,y;};
    constexpr Tap taps[]={{3,682,233},{31,421,556},{57,326,518},{90,173,246},{110,166,292},{124,221,345},{170,880,411},{221,330,496},{252,385,495},{268,241,557}};
    io.AddMouseButtonEvent(0,false);
    for(auto t:taps)if(n==t.frame||n==t.frame+1){
        io.AddMousePosEvent(t.x,t.y);io.AddMouseButtonEvent(0,n==t.frame);
    }
    if(n==95||n==115)io.AddInputCharactersUTF8("sample");
    if(n==203){io.AddMousePosEvent(683,230);io.AddMouseWheelEvent(0,-1);}
    if(n==230){io.AddMousePosEvent(180,497);io.AddMouseWheelEvent(0,-1);}
}
inline bool check(const Loader& m,int n,bool inputs){
    if(inputs){
        switch(n){
        case 26:return m.cover>.95f;
        case 45:return m.popup>.9f;
        case 75:return m.russian&&!m.language;
        case 105:return !strcmp(m.values[0],"sample");
        case 120:return !strcmp(m.values[1],"sample");
        case 160:return m.page==1&&!m.values[1][0];
        case 199:return m.selected==2&&m.expand[2]>.99f;
        case 218:return m.scroll>35;
        case 225:return m.switches[0];
        case 261:return m.switches[1]&&m.option==1;
        case 310:return m.overlay>.99f;
        case 519:return m.timer==0&&m.overlay<.1f;
        }
    }else{
        if(n==350)return m.slide==1;
        if(n==1150||n==3450)return m.page==1;
        if(n==3100)return m.language;
        if(n==2150||n==2500||n==4140)return m.timer>0;
    }
    return true;
}
}

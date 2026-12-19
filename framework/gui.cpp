#include "loader.hpp"
#include "oni.hpp"
#include <string>

namespace blitz {
namespace {
// Shade a rounded mesh in place, keeping the antialiased edge alpha.
void silk(Canvas& c,float x,float y,float w,float h,bool compact){
    auto d=c.d;
    int first=d->VtxBuffer.Size;
    c.box(x,y,w,h,white,15);
    for(int i=first;i<d->VtxBuffer.Size;i++){
        auto& v=d->VtxBuffer[i];
        float u=unit((v.pos.x-x)/w),t=unit((v.pos.y-y)/h);
        Color color=compact?mix(IM_COL32(255,154,199,255),IM_COL32(167,38,103,255),u):
            mix(IM_COL32(198,72,128,255),IM_COL32(249,119,166,255),t);
        v.col=alpha(color,(v.col>>24)/255.f);
    }
    d->PushClipRect({x,y},{x+w,y+h},true);
    float center=compact?x+w*.96f:x+w*.2f;
    float cy=y+h*.56f;
    for(int i=42;i>0;i--){
        float r=i*(compact?3.f:6.5f);
        d->AddCircleFilled({center,cy},r,alpha(IM_COL32(255,133,185,255),.068f),64);
    }
    float cx=x+(compact?92.f:357.f);
    float radius=compact?97.f:289.f;
    float scale=compact?.35f:1;
    for(int j=0;j<52;j++){
        float r=radius-(j%13)*6*scale;
        float start=3.12f+.031f*((j*73)%54);
        float end=std::min(start+.03f+.011f*(j%23),4.79f);
        d->PathArcTo({cx,y+radius+14*scale},r,start,end,16);
        d->PathStroke(alpha(white,.08f+.015f*(j%7)),0,(1+j%6)*scale);
    }
    if(!compact){
        for(int i=0;i<40;i++){
            float a=x+33+i*7.f,top=y+390+22*sinf(i*2.35f);
            d->AddTriangleFilled({a,top},{a+10,top+16},{a+96,y+574},alpha(white,.13f));
            d->AddTriangleFilled({a,top},{a+96,y+574},{a+85,y+574},alpha(white,.13f));
        }
    }else{
        for(int i=0;i<15;i++){
            float a=x+371+29*(i%4),b=y+1+29*(i/4);
            if(i%3==2||i%4==3)c.box(a,b,25,25,alpha(white,.12f),6);
        }
    }
    d->PopClipRect();
}
void emblem(Canvas& c,float x,float y,float s,int kind){
    auto d=c.d;
    for(int j=0;j<20;j++){
        float a=j*.07f+kind*.65f;
        d->PathArcTo({x,y},s*(72+j*2),a,a+4.9f,64);
        d->PathStroke(alpha(white,.42f-j*.018f),0,s);
    }
    for(int j=17;j>=0;j--){
        float off=j*s*.7f;
        auto point=[&](float u,float v){return ImVec2{x+s*u-off,y+s*v+off};};
        Color face=j?mix(IM_COL32(105,33,78,255),IM_COL32(38,17,41,255),j/17.f):white;
        if(!kind){
            d->AddTriangleFilled(point(42,-67),point(-53,7),point(2,7),face);
            d->AddTriangleFilled(point(-38,66),point(56,-9),point(0,-9),face);
        }else{
            for(int i=0;i<3;i++){
                float h=-51.f+i*34;
                d->AddQuadFilled(point(-54,h+27),point(-27,h),point(54,h),point(27,h+27),face);
            }
        }
    }
}
void cornerMask(Canvas& c,float x,float y,float w,float h,float r,Color color){
    for(int a:{0,1})for(int b:{0,1}){
        float px=x+a*w,py=y+b*h,sx=a?-1.f:1.f,sy=b?-1.f:1.f;
        ImVec2 last{px+sx*r,py};
        for(int i=1;i<=16;i++){
            float angle=i*1.57079633f/16;
            ImVec2 next{px+sx*r*(1-sinf(angle)),py+sy*r*(1-cosf(angle))};
            c.d->AddTriangleFilled({px,py},last,next,color);
            last=next;
        }
    }
}
}
void Loader::card(Canvas& c,float x,int i){
    auto d=c.d;
    d->PushClipRect({x,8},{x+398,582},true);
    silk(c,x,8,398,574,false);
    c.wide(x+36,44,152,22,"FIVEM",white);
    c.text(x+36,76,tr("A little about us: we create unique software,\nmaking the game more attractive and convenient. With our\nsoftware, you'll be able to progress faster\nand surpass them in terms of strength.",
        "Немного о нас: мы создаём уникальный софт,\nделая игру интереснее и удобнее. С нашим\nсофтом вы сможете развиваться быстрее\nи превзойти их по силе."),alpha(white,.94f));
    emblem(c,x+238,336,1.8f,i);
    c.text(x+36,532,i?"02":"01");
    cornerMask(c,x,8,398,574,15,bg);
    d->PopClipRect();
}
bool Loader::next(Canvas& c,float x,float y,float w,float h,float r){
    bool go=c.hit(x,y,w,h);
    follow(hover,c.over(x,y,w,h)?1.f:0.f,23);
    c.box(x,y,w,h,mix(white,pink,hover),r);
    c.text(x+w/2,y+h/2,tr("Continue","Продолжить"),IM_COL32(14,15,20,255),15,0,true);
    return go;
}
void Loader::login(Canvas& c){
    auto& io=ImGui::GetIO();
    auto d=c.d;
    if(c.over(480,8,472,574)){
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        if(io.MouseWheel!=0)slide=1-slide;
        if(ImGui::IsMouseClicked(0)){carouselDrag=true;slideStart=cover;}
    }
    if(carouselDrag){
        float dx=io.MousePos.x-io.MouseClickedPos[0].x;
        cover=std::clamp(slideStart-dx/407.f,-.08f,1.08f);
        if(!io.MouseDown[0]){
            if(c.over(480,8,472,574))slide=fabsf(dx)<6?1-slide:dx<0;
            carouselDrag=false;
        }
    }else follow(cover,float(slide),10.2f);
    d->PushClipRect({480,8},{952,582},true);
    for(int i=-1;i<=1;i++)card(c,roundf(552+407*(i-cover)),i==0?0:1);
    d->PopClipRect();
    bool submit=false;
    for(int i=0;i<2;i++){
        float y=227+i*47.f;
        float t=focus[i];
        bool h=c.over(110,y,266,38);
        c.box(110,y,266,38,mix(field,IM_COL32(40,41,50,255),t),19);
        if(t>.001f){
            for(int j=4;j>0;j--)
                d->AddRect({110.f-j,y-j},{376.f+j,y+38+j},alpha(pink,.028f*t),19.f+j);
            d->AddRect({110,y},{376,y+38},alpha(pink,t*.76f),19);
        }
        c.text(130,y+19,i?"\xef\x82\x84":"\xef\x80\x87",mix(grey,white,values[i][0]?1.f:t),13,3,true);
        ImGui::SetCursorScreenPos({147,y+5});
        ImGui::PushStyleColor(ImGuiCol_FrameBg,0u);
        ImGui::PushStyleColor(ImGuiCol_Text,white);
        ImGui::PushStyleColor(ImGuiCol_TextDisabled,grey);
        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg,alpha(pink,.4f));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,{1,7});
        ImGui::PushFont(fonts[0]);
        ImGui::SetNextItemWidth(212);
        if(h&&ImGui::IsMouseClicked(0)&&!c.over(147,y+5,212,29))ImGui::SetKeyboardFocusHere();
        if(!c.enabled)ImGui::BeginDisabled();
        submit|=ImGui::InputTextWithHint(i?"##pw":"##user",i?tr("Password","Пароль"):tr("Username","Логин"),values[i],sizeof(values[i]),
            ImGuiInputTextFlags_EnterReturnsTrue|(i?ImGuiInputTextFlags_Password:0));
        if(!c.enabled)ImGui::EndDisabled();
        follow(focus[i],ImGui::IsItemActive()?1.f:h?.34f:0.f,20);
        ImGui::PopFont();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(4);
    }
    c.line(170,322,318,322,alpha(white,.055f));
    if((next(c,110,332,266,38,19)||submit)&&c.enabled)advance();
    bool support=c.over(25,541,85,40);
    c.text(32,553,tr("Support","Поддержка"),support?white:grey);
    if(support){
        c.box(22,505,232,34,field,12);
        c.text(35,514,tr("Offline preview · Use sample text","Введите тестовый текст"));
    }
    c.text(375,550,russian?"Russia":"English",c.over(365,536,100,44)?white:grey);
    c.flag(442,558,russian);
    if(c.hit(365,536,100,44))language=true;
    if(popup>.001f){
        c.box(0,0,960,590,alpha(bg,.72f*popup),20);
        int first=d->VtxBuffer.Size;
        float y=495+90*(1-popup);
        c.box(257,y,206,80,field,17);
        c.enabled=language&&popup>.45f;
        for(int i=0;i<2;i++){
            float top=y+9+i*33.f;
            bool h=c.over(266,top,188,30);
            if(h)c.box(266,top,188,30,alpha(white,.06f),9);
            c.flag(288,top+15,!i);
            c.text(312,top+7,i?"English":"Russia");
            if(russian==!i||h){
                Color col=alpha(white,h?1.f:.42f);
                c.line(429,top+15,433,top+19,col,1.5f);c.line(433,top+19,441,top+11,col,1.5f);
            }
            if(c.hit(266,top,188,30)){russian=!i;language=false;}
        }
        if(c.enabled&&ImGui::IsMouseClicked(0)&&!c.over(257,y,206,80))language=false;
        for(int i=first;i<d->VtxBuffer.Size;i++)d->VtxBuffer[i].col=alpha(d->VtxBuffer[i].col,popup);
    }
}

void Loader::preview(Canvas& c,float x,float y){
    auto d=c.d;
    d->PushClipRect({x,y},{x+487,y+144},true);
    silk(c,x,y,487,144,true);
    float pos=0;
    for(int i=0;i<5;i++)pos+=i*dots[i];
    float mirror=(1-cosf(pos*3.14159265f))*.5f;
    emblem(c,x+86+320*mirror,y+72,.62f,banner%2);
    c.logo(x+170-mirror*90,y+54,225,false);
    c.text(x+273-mirror*90,y+93,"FiveM External",white,15,0,true);
    float sx=x+198;
    for(int i=0;i<5;i++){
        float w=22+22*dots[i];
        c.box(sx,y+132,w,4.5f,alpha(white,.4f+.6f*dots[i]),2);
        if(c.over(429,62,524,511)&&c.hit(sx-2,y+124,w+4,20))banner=i;
        sx+=w+4.5f;
    }
    cornerMask(c,x,y,487,144,14,panel);
    d->PopClipRect();
}
void Loader::dashboard(Canvas& c){
    auto& io=ImGui::GetIO();
    auto d=c.d;
    c.box(7,62,414,114,field,14);
    std::string hello=std::string(tr("Welcome back, ","С возвращением, "))+oni_profile::name+".";
    c.text(25,80,hello.c_str(),white,18,1);
    oni_profile::draw(d,{381,80},21,white);
    c.line(25,117,403,117,alpha(white,.085f));
    c.text(25,133,tr("We have refreshed ourselves and are now ready to continue our\nwork on the project with renewed energy.",
        "Мы отдохнули и теперь готовы с новыми силами продолжить\nработу над проектом."),grey);
    c.box(7,318,414,140,panel,14);
    const char* labels[]={tr("Game","Игра"),tr("Product status","Статус продукта"),tr("Sessions","Номер сессии"),tr("Last update","Последнее обновление")};
    const char* data[]={"FiveM majestic",tr("Undetected","Необнаруженный"),tr("18 sessions","18 сессий"),tr("March 1, 2026","1 марта 2026г")};
    for(int i=0;i<4;i++){
        float x=57+198.f*(i%2),y=336+69.f*(i/2);
        c.text(x,y,labels[i],grey);
        c.text(x,y+19,data[i]);
        if(i==3)c.clock(x-25,y+7);
        else if(i==0){
            ImVec2 shape[]={{26,340},{28,338},{36,338},{38,340},{39,347},{37,348},{34,345},{30,345},{27,348},{25,347}};
            d->AddPolyline(shape,10,grey,ImDrawFlags_Closed,1.3f);
            c.line(28,342,31,342,grey);c.line(29,341,29,344,grey);c.box(35,341,1.5f,1.5f,grey);
        }else{
            float cx=x-25,cy=y+7;
            d->PathArcTo({cx,cy},6.7f,-1.05f,4.18f,24);d->PathStroke(grey,0,1.2f);
            if(i==1){c.line(cx-4,cy,cx+2,cy,grey);d->AddCircle({cx+2,cy},1.6f,grey);}
            else{c.line(cx-6,cy-7,cx-6,cy-3,grey);c.line(cx-6,cy-3,cx-2,cy-3,grey);c.line(cx+6,cy+3,cx+6,cy+7,grey);}
        }
    }
    bool inOptions=c.over(7,466,414,56);
    if(inOptions){
        if(io.MouseWheel!=0||io.MouseWheelH!=0)option=(io.MouseWheel<0||io.MouseWheelH>0);
        if(ImGui::IsMouseClicked(0)){optionsDrag=true;optionStart=offset;}
    }
    if(optionsDrag){
        float dx=io.MousePos.x-io.MouseClickedPos[0].x;
        offset=unit(optionStart-dx/334.f);
        if(!io.MouseDown[0]){
            if(fabsf(dx)>5)option=offset>.5f;
            else if(inOptions&&((option==1&&io.MousePos.x<48)||(option==0&&io.MousePos.x>379)))option=1-option;
            optionsDrag=false;
        }
    }else follow(offset,float(option),15);
    d->PushClipRect({7,466},{421,522},true);
    for(int i=0;i<2;i++){
        float x=roundf(7+i*378-334*offset);
        c.box(x,466,369,56,panel,14);
        c.text(x+15,481,i?tr("Safe mode","Безопасный режим"):tr("Internal injector","Внутренний инжектор"));
        c.text(x+15,497,i?tr("Applies to this session.","Только для текущего сеанса."):tr("Activates via the internal channel.","Активируется через внутренний канал."),grey);
        bool enabled=c.enabled;
        c.enabled=inOptions;
        c.toggle(x+310,482,switches[i],knob[i]);
        c.enabled=enabled;
    }
    d->PopClipRect();
    if(next(c,7,531,414,51,14))advance();
    bool list=c.over(429,62,524,511);
    if(list)targetScroll=std::clamp(targetScroll-38*io.MouseWheel,0.f,36.f);
    for(int i=0;i<5;i++)follow(dots[i],banner==i?1.f:0.f,16);
    float y=62-follow(scroll,targetScroll,17);
    d->PushClipRect({429,62},{953,573},true);
    for(int i=0;i<5;i++){
        float h=68+176*follow(expand[i],selected==i?1.f:0.f,17);
        float top=roundf(y);
        c.box(429,top,524,h,panel,13);
        c.text(444,top+18,tr("FiveM Product","FiveM Продукт"));
        c.clock(452,top+43);
        c.text(466,top+35,tr("1 march 2026","1 марта 2026 г."),grey);
        bool over=list&&c.over(845,top+15,89,38);
        if(list&&c.hit(429,top,524,68)){selected=i;banner=0;}
        float k=follow(hot[i],over?1.f:0.f,19);
        c.box(845,top+15,89,38,mix(mix(field,white,expand[i]),pink,k),19);
        c.text(889,top+34,selected==i?tr("Selected","Выбрано"):tr("Select","Выбрать"),mix(white,bg,std::max(expand[i],k)),15,0,true);
        if(h>72){
            d->PushClipRect({429,top+68},{953,top+h-3},true);
            c.line(445,top+70,935,top+70,alpha(white,.09f));
            preview(c,447,top+86);
            d->PopClipRect();
        }
        y+=h+9;
    }
    d->AddRectFilledMultiColor({429,533},{953,573},alpha(bg,0),alpha(bg,0),bg,bg);
    d->PopClipRect();
}
void Loader::draw(){
    float dt=ImGui::GetIO().DeltaTime;
    timer=std::max(0.f,timer-dt);
    follow(overlay,timer>0?1.f:0.f,19);
    follow(popup,language?1.f:0.f,22);
    if(page>0&&page<1){
        page=unit(page+dt/.43f);
        if(page>=.5f)for(auto& input:values)std::fill_n(input,sizeof(input),0);
    }
    if(ImGui::IsKeyPressed(ImGuiKey_Escape)&&!ImGui::IsAnyItemActive()){
        if(language)language=false;
        else if(timer>0)timer=0;
        else if(page==1){page=0;hover=0;}
        else close=true;
    }
    ImGui::SetNextWindowPos({0,0});ImGui::SetNextWindowSize({960,590});
    ImGui::Begin("##Blitz",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoScrollWithMouse);
    auto d=ImGui::GetWindowDrawList();
    Canvas c{d,fonts,overlay<.01f&&popup<.01f&&!language&&(page==0||page==1)};
    c.box(0,0,960,590,bg,20);
    drag=c.over(0,0,page==0?418.f:903.f,60)&&ImGui::IsMouseClicked(0);
    if(page<.5f)login(c);else dashboard(c);
    if(page>0&&page<1)c.box(0,0,960,590,alpha(bg,ease(1-fabsf(2*page-1))),20);
    c.logo(32,29,155,true);
    float x=441+486*ease(page),y=37-6*ease(page);
    auto tint=c.over(x-14,y-14,28,28)?white:grey;
    c.line(x-5,y-5,x+5,y+5,tint,1.4f);c.line(x-5,y+5,x+5,y-5,tint,1.4f);
    if(!language&&popup<.01f&&c.hit(x-14,y-14,28,28))close=true;
    if(popup>.001f){
        c.box(27,24,167,26,alpha(bg,.72f*popup));
        c.box(429,22,25,29,alpha(bg,.72f*popup));
    }
    if(overlay>.001f){
        spinner+=dt*5.7f;
        c.box(0,0,960,590,alpha(bg,.7f*overlay),20);
        float top=494+102*(1-overlay);
        c.box(225,top,510,67,field,34);
        ImVec2 p{258,top+33};
        d->AddCircle(p,17,alpha(white,.12f),48,3.7f);
        d->PathArcTo(p,17,spinner,spinner+1.6f+1.2f*sinf(spinner*1.35f),36);
        d->PathStroke(white,0,3.6f);
        c.text(291,top+24,tr("Loading the product into the game, do not close the loader.","Загрузка продукта в игру, не закрывайте лоадер."),white,18.f);
    }
    ImGui::End();
}
}


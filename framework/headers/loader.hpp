#pragma once
#include "../widgets/canvas.hpp"

namespace blitz {
struct Loader {
    explicit Loader(Fonts fonts):fonts(fonts){}
    Fonts fonts;

    bool close=false,drag=false,russian=false,language=false,carouselDrag=false,optionsDrag=false;
    bool switches[2]{};
    char values[2][64]{};
    int slide=0,selected=0,banner=0,option=0;
    float page=0,cover=0,popup=0,hover=0,fade=0,scroll=0,targetScroll=0,offset=0;
    float timer=0,spinner=0,overlay=0,slideStart=0,optionStart=0;
    float focus[2]{},knob[2]{},expand[5]{1},hot[5]{},dots[5]{1};
    const char* tr(const char* en,const char* ru)const{return russian?ru:en;}
    void draw();
    void login(Canvas&);
    void dashboard(Canvas&);
    void card(Canvas&,float,int);
    void preview(Canvas&,float,float);
    bool next(Canvas&,float,float,float,float,float);
    void advance(){if(page==0)page=.001f;else if(page==1&&timer<=0)timer=4;}
};
}

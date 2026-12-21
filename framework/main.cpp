#include "loader.hpp"
#include "render.hpp"
#include "replay.hpp"
#include "oni_dx11.hpp"


#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <windows.h>
#include <filesystem>
#include <chrono>
#include <fstream>
#include <string>
#include <string_view>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND,UINT,WPARAM,LPARAM);
namespace {
using namespace blitz;

LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    if(ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd,msg,wp,lp)) return 1;
    if(msg==WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto* atlas=ImGui::GetIO().Fonts;
    static const ImWchar symbols[]{0xf000,0xf8ff,0};
    for(int i=0;i<4;++i) {
        HRSRC info=FindResourceW(instance,MAKEINTRESOURCEW(101+i),RT_RCDATA);
        if(!info)return {};
        const auto size=SizeofResource(instance,info);
        auto* bytes=LockResource(LoadResource(instance,info));
        if(!bytes)return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas=false;
        cfg.OversampleH=3;
        cfg.OversampleV=2;
        cfg.RasterizerMultiply=i==3?1.f:1.03f;
        fonts[i]=atlas->AddFontFromMemoryTTF(bytes,static_cast<int>(size),i==3?21.f:i==2?36.f:i==1?18.f:15.f,&cfg,i==3?symbols:atlas->GetGlyphRangesCyrillic());
    }
    return fonts;
}

constexpr int W=960,H=590;

int Run(HINSTANCE instance,std::wstring_view mode){
    bool replay=mode==L"--replay",capture=mode==L"--capture",smoke=mode==L"--smoke";
    bool inputs=mode==L"--input-test";
    bool test=replay||capture||smoke||inputs;
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize=sizeof(wc);wc.lpfnWndProc=WindowProc;wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=L"BlitzGGPreview";
    if(!RegisterClassExW(&wc))return 1;
    HWND hwnd=CreateWindowExW(test?0:WS_EX_NOREDIRECTIONBITMAP,wc.lpszClassName,L"BLITZ.CC Loader",WS_POPUP|WS_MINIMIZEBOX|WS_SYSMENU,
        (GetSystemMetrics(SM_CXSCREEN)-W)/2,(GetSystemMetrics(SM_CYSCREEN)-H)/2,W,H,nullptr,nullptr,instance,nullptr);
    if(!hwnd)return 1;
    dx11::Render render;
    if(!render.Init(hwnd,!test))return 2;
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.IniFilename=io.LogFilename=nullptr;
    auto fonts=LoadFonts(instance);
    if(!fonts[3])return 3;
    if(!ImGui_ImplWin32_Init(hwnd)||!ImGui_ImplDX11_Init(render.device.Get(),render.context.Get()))return 4;
    Loader menu(fonts);
    oni_profile::Texture avatar;
    if(!avatar.load(render.device.Get()))return 5;
    bool running=true,moving=false;
    POINT offset{};
    int status=0;
    if(capture)std::filesystem::create_directories("work/previews");
    for(int i=0;running&&!menu.close&&(!test||i<(inputs?520:4437));++i){
        if(!test && !render.Wait()){status=8;break;}
        MSG msg{};
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            if(msg.message==WM_QUIT)running=false;
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!running)break;
        if(!test&&IsIconic(hwnd)){WaitMessage();continue;}
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        if(test){
            io.DeltaTime=1.f/60;
            io.ConfigInputTrickleEventQueue=false;
            io.ClearEventsQueue();
            io.AddFocusEvent(true);
            if(inputs)tests::input(io,i);
            else tests::replay(menu,i);
        }
        ImGui::NewFrame();
        menu.draw();
        ImGui::Render();
        if(test){
            if(!tests::check(menu,i,inputs)){status=10000+i;break;}
            if(replay){
                render.Draw();
                if(!render.Capture(0,0,W,H)){status=6;break;}
            }else if(capture||smoke){
                for(int n:{180,247,405,525,1079,1120,1170,1440,1920,2150,2900,3117,3180,3420,3520,3900,4080}){
                    if(i!=n)continue;
                    render.Draw();
                    if(capture&&!render.Capture(0,0,W,H,std::filesystem::path("work/previews")/(std::to_string(i)+".png")))status=7;
                }
            }
        }else{
            if(menu.drag){
                RECT rect{};GetWindowRect(hwnd,&rect);GetCursorPos(&offset);
                offset.x-=rect.left;offset.y-=rect.top;moving=true;
            }
            if(!io.MouseDown[0])moving=false;
            if(moving){
                POINT p{};GetCursorPos(&p);
                SetWindowPos(hwnd,nullptr,p.x-offset.x,p.y-offset.y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
            }


            render.Draw();
            if(!render.Present()){status=8;break;}
            if(!i)ShowWindow(hwnd,SW_SHOW);
        }
    }
    ImGui_ImplDX11_Shutdown();ImGui_ImplWin32_Shutdown();ImGui::DestroyContext();
    if(IsWindow(hwnd))DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName,instance);
    return status;
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 1;
    int result=Run(instance,args);CoUninitialize();return result;
}

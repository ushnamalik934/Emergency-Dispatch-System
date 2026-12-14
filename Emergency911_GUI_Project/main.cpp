// Creates a colorful Windows dashboard for the Emergency 911 Dispatch System.
// GUI controls call the C++ Dispatcher, which manages the project's data structures.
#include <windows.h>
#include <string>
#include "Dispatcher.h"
Dispatcher app;
HWND hDesc,hSeverity,hX,hY,hUnit,hType,hUX,hUY,hOutput;
HFONT titleFont,labelFont,inputFont,buttonFont;
HBRUSH bgBrush,navyBrush,whiteBrush;
enum { ADD_INC=1, ADD_UNIT, VIEW_INC, VIEW_UNITS, ASSIGN, RESOLVE, SUMMARY };
const COLORREF NAVY=RGB(20,33,61), TEAL=RGB(0,150,150), GREEN=RGB(38,166,115);
const COLORREF RED=RGB(220,75,75), BLUE=RGB(55,105,180), BG=RGB(241,245,249);
std::string getText(HWND h){char b[256]{};GetWindowTextA(h,b,255);return b;}
int getNum(HWND h,int d=0){try{return std::stoi(getText(h));}catch(...){return d;}}
void show(const std::string&s){SetWindowTextA(hOutput,s.c_str());}
void label(HWND w,const char*t,int x,int y,int width=110){
 HWND h=CreateWindowA("STATIC",t,WS_CHILD|WS_VISIBLE,x,y,width,25,w,nullptr,nullptr,nullptr);
 SendMessageA(h,WM_SETFONT,(WPARAM)labelFont,TRUE);
}
HWND edit(HWND w,int id,const char*v,int x,int y,int width){
 HWND h=CreateWindowA("EDIT",v,WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,x,y,width,30,w,(HMENU)(INT_PTR)id,nullptr,nullptr);
 SendMessageA(h,WM_SETFONT,(WPARAM)inputFont,TRUE);return h;
}
void button(HWND w,const char*t,int id,int x,int y,int width,COLORREF c){
 HWND h=CreateWindowA("BUTTON",t,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,x,y,width,38,w,(HMENU)(INT_PTR)id,nullptr,nullptr);
 SetPropA(h,"btnColor",(HANDLE)(ULONG_PTR)c);SendMessageA(h,WM_SETFONT,(WPARAM)buttonFont,TRUE);
}
void heading(HWND w,const char*t,int x,int y,int width){
 HWND h=CreateWindowA("STATIC",t,WS_CHILD|WS_VISIBLE,x,y,width,25,w,nullptr,nullptr,nullptr);
 SendMessageA(h,WM_SETFONT,(WPARAM)labelFont,TRUE);
}
LRESULT CALLBACK WindowProc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 if(m==WM_CREATE){
  bgBrush=CreateSolidBrush(BG);navyBrush=CreateSolidBrush(NAVY);whiteBrush=CreateSolidBrush(RGB(255,255,255));
  titleFont=CreateFontA(25,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
  labelFont=CreateFontA(15,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
  inputFont=CreateFontA(16,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
  buttonFont=CreateFontA(14,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
  HWND hd=CreateWindowA("STATIC","EMERGENCY 911  |  DISPATCH CONTROL CENTER",WS_CHILD|WS_VISIBLE|SS_CENTER,25,15,920,58,w,(HMENU)100,nullptr,nullptr);
  SendMessageA(hd,WM_SETFONT,(WPARAM)titleFont,TRUE);
  heading(w,"INCIDENT INFORMATION",40,92,400);
  label(w,"Description",40,130);hDesc=edit(w,10,"",150,126,275);
  label(w,"Severity (1-4)",40,172);hSeverity=edit(w,11,"3",150,168,80);
  label(w,"Location X",250,172,90);hX=edit(w,12,"2",345,168,80);
  label(w,"Location Y",40,214);hY=edit(w,13,"3",150,210,80);
  button(w,"+  ADD INCIDENT",ADD_INC,250,207,175,TEAL);
  heading(w,"RESPONSE UNIT INFORMATION",520,92,420);
  label(w,"Unit name",520,130);hUnit=edit(w,14,"Ambulance-02",625,126,295);
  label(w,"Unit type",520,172);hType=edit(w,15,"Ambulance",625,168,130);
  label(w,"Location X",520,214);hUX=edit(w,16,"3",625,210,75);
  label(w,"Location Y",750,214,85);hUY=edit(w,17,"2",835,210,85);
  button(w,"+  ADD UNIT",ADD_UNIT,750,252,170,GREEN);
  heading(w,"DISPATCH ACTIONS",40,270,400);
  button(w,"View Incidents",VIEW_INC,40,307,170,BLUE);
  button(w,"View Units",VIEW_UNITS,225,307,170,BLUE);
  button(w,"Assign Best Unit",ASSIGN,410,307,170,TEAL);
  button(w,"Resolve Incident",RESOLVE,595,307,170,RED);
  button(w,"Dispatch Summary",SUMMARY,780,307,160,GREEN);
  heading(w,"SYSTEM ACTIVITY  /  OUTPUT",40,365,400);
  hOutput=CreateWindowA("EDIT","Welcome to the Dispatch Control Center.\r\nAdd an incident or response unit to begin.\r\n\r\nSeverity: 4 Critical | 3 High | 2 Medium | 1 Low",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY|WS_VSCROLL,40,397,900,190,w,nullptr,nullptr,nullptr);
  SendMessageA(hOutput,WM_SETFONT,(WPARAM)inputFont,TRUE);return 0;
 }
 if(m==WM_CTLCOLORSTATIC){
  HDC dc=(HDC)wp;HWND c=(HWND)lp;
  if(GetDlgCtrlID(c)==100){SetTextColor(dc,RGB(255,255,255));SetBkColor(dc,NAVY);return (LRESULT)navyBrush;}
  SetTextColor(dc,NAVY);SetBkMode(dc,TRANSPARENT);return (LRESULT)bgBrush;
 }
 if(m==WM_CTLCOLOREDIT){HDC dc=(HDC)wp;SetTextColor(dc,NAVY);SetBkColor(dc,RGB(255,255,255));return (LRESULT)whiteBrush;}
 if(m==WM_DRAWITEM){
  DRAWITEMSTRUCT*d=(DRAWITEMSTRUCT*)lp;
  if(d->CtlType==ODT_BUTTON){
   COLORREF c=(COLORREF)(ULONG_PTR)GetPropA(d->hwndItem,"btnColor");
   HBRUSH b=CreateSolidBrush(c);FillRect(d->hDC,&d->rcItem,b);DeleteObject(b);
   SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,RGB(255,255,255));
   char t[100]{};GetWindowTextA(d->hwndItem,t,99);
   DrawTextA(d->hDC,t,-1,(LPRECT)&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE);return TRUE;
  }
 }
 if(m==WM_COMMAND){
  switch(LOWORD(wp)){
   case ADD_INC:
    if(getText(hDesc).empty()){show("Please enter an incident description.");break;}
    if(getNum(hSeverity,3)<1||getNum(hSeverity,3)>4){show("Severity must be between 1 and 4.");break;}
    app.addIncident(getText(hDesc),getNum(hSeverity,3),getNum(hX),getNum(hY));show("SUCCESS | New incident added and saved.");break;
   case ADD_UNIT:
    if(getText(hUnit).empty()){show("Please enter a response unit name.");break;}
    app.addUnit(getText(hUnit),getText(hType),getNum(hUX),getNum(hUY));show("SUCCESS | New response unit added and saved.");break;
   case VIEW_INC:show(app.incidentList());break;
   case VIEW_UNITS:show(app.unitList());break;
   case ASSIGN:show(app.assignBest());break;
   case RESOLVE:show(app.resolveNext());break;
   case SUMMARY:show(app.summary());break;
  }return 0;
 }
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
 return DefWindowProcA(w,m,wp,lp);
}
int WINAPI WinMain(HINSTANCE h,HINSTANCE,LPSTR,int n){
 const char C[]="Emergency911Dashboard";WNDCLASSA wc{};wc.lpfnWndProc=WindowProc;wc.hInstance=h;wc.lpszClassName=C;
 wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassA(&wc);
 HWND w=CreateWindowA(C,"Emergency 911 Dispatch Control Center",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,990,680,nullptr,nullptr,h,nullptr);
 if(!w)return 0;ShowWindow(w,n);UpdateWindow(w);MSG msg{};
 while(GetMessageA(&msg,nullptr,0,0)){TranslateMessage(&msg);DispatchMessageA(&msg);}return (int)msg.wParam;
}

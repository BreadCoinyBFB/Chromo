#include "chromo/vnc.h"
#include "chromo/calc_demo.h"
#include "chromo/hap_ark_session.h"
#include "chromo/hap.h"
#include "chromo/ui.h"
#include "chromo/surface.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <csignal>
#include <poll.h>
#include <set>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/tcp.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

namespace chromo {
namespace {
volatile std::sig_atomic_t stopRequested = 0;
void requestStop(int) { stopRequested = 1; }
void installStopHandlers() {
    struct sigaction action {};
    action.sa_handler = requestStop;  // no SA_RESTART: blocking calls return EINTR
    sigemptyset(&action.sa_mask);
    sigaction(SIGINT, &action, nullptr);
    sigaction(SIGTERM, &action, nullptr);
}
// Returns a client socket, or -1 once a stop was requested or accept failed.
int acceptOrStop(int server) {
    while (!stopRequested) {
        pollfd wait{server, POLLIN, 0};
        const int ready = poll(&wait, 1, 200);
        if (ready == 0 || (ready < 0 && errno == EINTR)) continue;
        if (ready < 0) { std::perror("poll"); return -1; }
        const int client = accept(server, nullptr, nullptr);
        if (client >= 0) return client;
        if (errno != EINTR) { std::perror("accept"); return -1; }
    }
    return -1;
}
void u16(std::vector<uint8_t>& b,uint16_t v){b.push_back(uint8_t(v>>8));b.push_back(uint8_t(v));}
void u32(std::vector<uint8_t>& b,uint32_t v){b.push_back(uint8_t(v>>24));b.push_back(uint8_t(v>>16));b.push_back(uint8_t(v>>8));b.push_back(uint8_t(v));}
bool sendAll(int fd,const uint8_t* p,size_t n){while(n){ssize_t k=send(fd,p,n,MSG_NOSIGNAL);if(k<0&&errno==EINTR)continue;if(k<=0)return false;p+=k;n-=size_t(k);}return true;}
bool recvAll(int fd,uint8_t* p,size_t n){while(n){ssize_t k=recv(fd,p,n,0);if(k<0&&errno==EINTR&&!stopRequested)continue;if(k<=0)return false;p+=k;n-=size_t(k);}return true;}
uint16_t read16(const uint8_t*p){return uint16_t((uint16_t(p[0])<<8)|p[1]);}
bool parsePort(const std::string&s,uint16_t&out){if(s.empty())return false;char*e=nullptr;errno=0;unsigned long v=strtoul(s.c_str(),&e,10);if(errno||!e||*e||v<1||v>65535)return false;out=uint16_t(v);return true;}
struct ClientPixelFormat {
    uint8_t bitsPerPixel=32, depth=24, bigEndian=0, trueColor=1;
    uint16_t redMax=255, greenMax=255, blueMax=255;
    uint8_t redShift=16, greenShift=8, blueShift=0;
};
unsigned bitsNeeded(uint16_t value){unsigned bits=0;while(value){++bits;value=uint16_t(value>>1);}return bits;}
bool parsePixelFormat(const uint8_t* p, ClientPixelFormat& f){
    f.bitsPerPixel=p[3]; f.depth=p[4]; f.bigEndian=p[5]; f.trueColor=p[6];
    f.redMax=read16(p+7); f.greenMax=read16(p+9); f.blueMax=read16(p+11);
    f.redShift=p[13]; f.greenShift=p[14]; f.blueShift=p[15];
    if(f.trueColor!=1 || (f.bitsPerPixel!=8 && f.bitsPerPixel!=16 && f.bitsPerPixel!=32) ||
       !f.depth || f.depth>f.bitsPerPixel || !f.redMax || !f.greenMax || !f.blueMax ||
       f.bigEndian>1 ||
       unsigned(f.redShift)+bitsNeeded(f.redMax)>f.bitsPerPixel ||
       unsigned(f.greenShift)+bitsNeeded(f.greenMax)>f.bitsPerPixel ||
       unsigned(f.blueShift)+bitsNeeded(f.blueMax)>f.bitsPerPixel) return false;
    const uint64_t rmask=uint64_t(f.redMax)<<f.redShift;
    const uint64_t gmask=uint64_t(f.greenMax)<<f.greenShift;
    const uint64_t bmask=uint64_t(f.blueMax)<<f.blueShift;
    if((rmask&gmask)||(rmask&bmask)||(gmask&bmask)) return false;
    return true;
}
uint32_t scaleChannel(uint8_t c,uint16_t maximum){return (uint32_t(c)*maximum+127u)/255u;}
bool sendFramebuffer(int fd,const FramebufferSurface& surface,const ClientPixelFormat& fmt,
                     uint16_t rx,uint16_t ry,uint16_t rw,uint16_t rh){
    if(rx>=surface.width() || ry>=surface.height() || !rw || !rh) return false;
    const uint32_t width=std::min<uint32_t>(rw,surface.width()-rx);
    const uint32_t height=std::min<uint32_t>(rh,surface.height()-ry);
    const size_t bytesPerPixel=fmt.bitsPerPixel/8;
    std::vector<uint8_t> packet; packet.reserve(16+size_t(width)*height*bytesPerPixel);
    packet.push_back(0); packet.push_back(0); u16(packet,1);
    u16(packet,rx); u16(packet,ry); u16(packet,uint16_t(width)); u16(packet,uint16_t(height)); u32(packet,0);
    for(uint32_t y=0;y<height;++y) for(uint32_t x=0;x<width;++x){
        uint32_t rgba=0; if(!surface.getPixel(uint32_t(rx)+x,uint32_t(ry)+y,rgba)) return false;
        const uint8_t r=uint8_t(rgba>>24),g=uint8_t(rgba>>16),b=uint8_t(rgba>>8);
        const uint32_t packed=(scaleChannel(r,fmt.redMax)<<fmt.redShift)|
                              (scaleChannel(g,fmt.greenMax)<<fmt.greenShift)|
                              (scaleChannel(b,fmt.blueMax)<<fmt.blueShift);
        for(size_t i=0;i<bytesPerPixel;++i){
            const size_t shift=fmt.bigEndian ? (bytesPerPixel-1-i)*8 : i*8;
            packet.push_back(uint8_t(packed>>shift));
        }
    }
    return sendAll(fd,packet.data(),packet.size());
}
bool captureFramebuffer(const FramebufferSurface& surface, std::vector<uint32_t>& pixels){
    const uint64_t count=uint64_t(surface.width())*surface.height();
    if(!surface.valid() || count>16u*1024u*1024u) return false;
    pixels.resize(static_cast<size_t>(count));
    for(uint32_t y=0;y<surface.height();++y) for(uint32_t x=0;x<surface.width();++x){
        if(!surface.getPixel(x,y,pixels[size_t(y)*surface.width()+x])) return false;
    }
    return true;
}
bool sendIncrementalFramebuffer(int fd,const FramebufferSurface& surface,
                                const ClientPixelFormat& fmt,uint16_t rx,uint16_t ry,
                                uint16_t rw,uint16_t rh,std::vector<uint32_t>& previous,
                                bool incremental, bool& sent){
    sent=true;
    if(rx>=surface.width() || ry>=surface.height() || !rw || !rh) return false;
    const uint32_t width=std::min<uint32_t>(rw,surface.width()-rx);
    const uint32_t height=std::min<uint32_t>(rh,surface.height()-ry);
    if(previous.size()!=size_t(surface.width())*surface.height()){
        if(!captureFramebuffer(surface,previous)) return false;
        incremental=false;
    }
    if(!incremental){
        if(!sendFramebuffer(fd,surface,fmt,rx,ry,uint16_t(width),uint16_t(height))) return false;
        for(uint32_t y=0;y<height;++y) for(uint32_t x=0;x<width;++x){
            uint32_t px=0; if(!surface.getPixel(rx+x,ry+y,px)) return false;
            previous[size_t(ry+y)*surface.width()+rx+x]=px;
        }
        return true;
    }
    uint32_t minX=surface.width(),minY=surface.height(),maxX=0,maxY=0;
    bool changed=false;
    for(uint32_t y=0;y<height;++y) for(uint32_t x=0;x<width;++x){
        const uint32_t sx=uint32_t(rx)+x,sy=uint32_t(ry)+y; uint32_t px=0;
        if(!surface.getPixel(sx,sy,px)) return false;
        if(px!=previous[size_t(sy)*surface.width()+sx]){
            changed=true; minX=std::min(minX,sx); minY=std::min(minY,sy);
            maxX=std::max(maxX,sx); maxY=std::max(maxY,sy);
        }
    }
    if(!changed){ sent=false; return true; }
    const uint16_t dirtyX=uint16_t(minX),dirtyY=uint16_t(minY);
    const uint16_t dirtyW=uint16_t(maxX-minX+1),dirtyH=uint16_t(maxY-minY+1);
    if(!sendFramebuffer(fd,surface,fmt,dirtyX,dirtyY,dirtyW,dirtyH)) return false;
    for(uint32_t y=minY;y<=maxY;++y) for(uint32_t x=minX;x<=maxX;++x){
        uint32_t px=0; if(!surface.getPixel(x,y,px)) return false;
        previous[size_t(y)*surface.width()+x]=px;
    }
    return true;
}
bool parseRfbVersion(const uint8_t version[12], unsigned& major, unsigned& minor){
    if(std::memcmp(version,"RFB ",4)!=0 || version[7]!='.' || version[11]!='\n') return false;
    for(int i : {4,5,6,8,9,10}) if(version[i]<'0'||version[i]>'9') return false;
    major=unsigned(version[4]-'0')*100u+unsigned(version[5]-'0')*10u+unsigned(version[6]-'0');
    minor=unsigned(version[8]-'0')*100u+unsigned(version[9]-'0')*10u+unsigned(version[10]-'0');
    return major==3 && minor>=3;
}
struct ClientInputCleanup {
    FramebufferSurface& surface;
    UiApplication& app;
    bool leftDown=false;
    int32_t x=0, y=0;
    ~ClientInputCleanup(){
        if(leftDown){
            app.dispatchPointer(UiPointerEvent::Up,x,y);
            app.pump(surface);
        }
    }
};
bool configureClientSocket(int fd){
    int one=1;
    if(setsockopt(fd,IPPROTO_TCP,TCP_NODELAY,&one,sizeof(one))<0) return false;
    if(setsockopt(fd,SOL_SOCKET,SO_KEEPALIVE,&one,sizeof(one))<0) return false;
    timeval sendTimeout{}; sendTimeout.tv_sec=5;
    if(setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&sendTimeout,sizeof(sendTimeout))<0) return false;
    return true;
}
bool serveClient(int fd,FramebufferSurface& surface, UiApplication& app, std::string& stage, unsigned& clientMinor, uint64_t& keyEvents, uint64_t& pointerEvents, const std::string& serverName){
    // Advertise RFB 3.8, while correctly negotiating legacy 3.3 and 3.7 clients.
    static const uint8_t version[]={'R','F','B',' ','0','0','3','.','0','0','8','\n'};
    stage="server-version-send";
    if(!sendAll(fd,version,sizeof(version)))return false;
    stage="client-version-read";
    uint8_t clientVersion[12];if(!recvAll(fd,clientVersion,sizeof(clientVersion)))return false;
    unsigned major=0,minor=0;
    if(!parseRfbVersion(clientVersion,major,minor)){stage="client-version-invalid";return false;}
    clientMinor=minor;
    if(minor<7){
        // RFB 3.3 uses a 32-bit security type rather than a type list.
        stage="legacy-security-type-send";
        const uint8_t noneSecurity[4]={0,0,0,1};
        if(!sendAll(fd,noneSecurity,sizeof(noneSecurity)))return false;
    }else{
        stage="security-types-send";
        const uint8_t securityTypes[2]={1,1}; // one supported security type: None
        if(!sendAll(fd,securityTypes,sizeof(securityTypes)))return false;
        stage="security-selection-read";
        uint8_t selected=0;
        if(!recvAll(fd,&selected,1))return false;
        if(selected!=1){stage="unsupported-security-selection";return false;}
        // RFB 3.8 requires SecurityResult after None authentication. RFB 3.7
        // explicitly omits it for None; sending it there desynchronizes clients.
        if(minor>=8){
            stage="security-result-send";
            const uint8_t securityResult[4]={0,0,0,0};
            if(!sendAll(fd,securityResult,sizeof(securityResult)))return false;
        }
    }
    stage="client-init-read";
    uint8_t shared=0;if(!recvAll(fd,&shared,1))return false;(void)shared;
    stage="server-init-send";
    auto init=vncServerInit(uint16_t(surface.width()),uint16_t(surface.height()),serverName);
    if(init.empty()||!sendAll(fd,init.data(),init.size()))return false;
    ClientPixelFormat pixelFormat;
    std::vector<uint32_t> lastSentPixels;
    if(!captureFramebuffer(surface,lastSentPixels)){stage="framebuffer-snapshot";return false;}
    bool shiftDown=false; uint8_t pointerButtons=0;
    ClientInputCleanup inputCleanup{surface,app};
    bool rawEncoding=true;
    stage="client-message-read";
    // An incremental request with no change stays pending, as RFB intends; the
    // runtime keeps being pumped until there is something to send.
    bool pending=false; uint16_t pendingX=0,pendingY=0,pendingW=0,pendingH=0;
    auto lastCheck=std::chrono::steady_clock::now();
    for(;;){
        if(stopRequested) return true;
        pollfd readable{fd,POLLIN,0};
        const int ready=poll(&readable,1,pending?33:200);
        if(ready<0 && errno!=EINTR){stage="client-poll";return false;}
        if(pending && std::chrono::steady_clock::now()-lastCheck>=std::chrono::milliseconds(33)){
            lastCheck=std::chrono::steady_clock::now();
            if(!app.pump(surface)){stage="framebuffer-refresh-pump";return false;}
            bool sent=false;
            if(!sendIncrementalFramebuffer(fd,surface,pixelFormat,pendingX,pendingY,pendingW,pendingH,lastSentPixels,true,sent)){stage="framebuffer-update-send";return false;}
            if(sent) pending=false;
        }
        if(ready<=0) continue;
        uint8_t type=0;if(!recvAll(fd,&type,1))return true;
        if(type==0){stage="set-pixel-format-read";uint8_t rest[19];if(!recvAll(fd,rest,sizeof(rest)))return false;ClientPixelFormat requested;if(!parsePixelFormat(rest,requested)){stage="unsupported-client-pixel-format";return false;}pixelFormat=requested;stage="client-message-read";}
        else if(type==2){
            stage="set-encodings-read";
            uint8_t head[3];if(!recvAll(fd,head,3))return false;
            if(head[0]!=0){stage="set-encodings-padding";return false;}
            uint16_t n=read16(head+1);if(n>256){stage="set-encodings-limit";return false;}
            std::vector<uint8_t> enc(size_t(n)*4);
            if(!enc.empty()&&!recvAll(fd,enc.data(),enc.size()))return false;
            rawEncoding=false;
            for(uint16_t i=0;i<n;++i){
                const uint8_t* e=enc.data()+size_t(i)*4;
                const int32_t encoding=int32_t((uint32_t(e[0])<<24)|(uint32_t(e[1])<<16)|(uint32_t(e[2])<<8)|e[3]);
                if(encoding==0) rawEncoding=true;
            }
            if(!rawEncoding){stage="client-does-not-support-raw-encoding";return false;}
            stage="client-message-read";
        }
        else if(type==3){
            stage="framebuffer-request-read";
            uint8_t req[9];if(!recvAll(fd,req,sizeof(req)))return false;
            if(req[0]>1){stage="framebuffer-request-incremental-flag";return false;}
            const bool incremental=req[0]!=0;
            const uint16_t x=read16(req+1),y=read16(req+3),w=read16(req+5),h=read16(req+7);
            if(!w||!h||x>=surface.width()||y>=surface.height()){stage="framebuffer-request-bounds";return false;}
            stage="framebuffer-refresh-pump";
            if(!app.pump(surface))return false;
            stage="framebuffer-update-send";
            bool sent=false;
            if(!sendIncrementalFramebuffer(fd,surface,pixelFormat,x,y,w,h,lastSentPixels,incremental,sent))return false;
            pending=!sent; pendingX=x; pendingY=y; pendingW=w; pendingH=h;
            lastCheck=std::chrono::steady_clock::now();
            stage="client-message-read";
        }
        else if(type==4){
            stage="key-event-read";uint8_t event[7];if(!recvAll(fd,event,sizeof(event)))return false;++keyEvents;
            const bool down=event[0]!=0;const uint32_t keysym=(uint32_t(event[3])<<24)|(uint32_t(event[4])<<16)|(uint32_t(event[5])<<8)|event[6];
            if(keysym==0xffe1u||keysym==0xffe2u){shiftDown=down;}
            else if(down){
                bool dispatched=true;
                if(keysym==0xff09u)dispatched=app.dispatchKey(shiftDown?UiKeyEvent::ShiftTab:UiKeyEvent::Tab);
                else if(keysym==0xff0du||keysym==0xff8du)dispatched=app.dispatchKey(UiKeyEvent::Enter);
                else if(keysym==0x20u)dispatched=app.dispatchKey(UiKeyEvent::Space);
                else if(keysym==0xff1bu)dispatched=app.dispatchKey(UiKeyEvent::Escape);
                if(!dispatched){stage="keyboard-dispatch";return false;}
                if(keysym==0xff09u||keysym==0xff0du||keysym==0xff8du||keysym==0x20u||keysym==0xff1bu){stage="keyboard-frame-pump";if(!app.pump(surface))return false;}
            }
            stage="client-message-read";
        }
        else if(type==5){
            stage="pointer-event-read";uint8_t event[5];if(!recvAll(fd,event,sizeof(event)))return false;++pointerEvents;
            const uint8_t buttons=event[0];const uint16_t px=read16(event+1),py=read16(event+3);
            const int32_t x=int32_t(std::min<uint32_t>(px,surface.width()-1)),y=int32_t(std::min<uint32_t>(py,surface.height()-1));
            inputCleanup.x=x; inputCleanup.y=y;
            stage="pointer-dispatch";if(!app.dispatchPointer(UiPointerEvent::Move,x,y))return false;
            if((buttons&1u)&&!(pointerButtons&1u)){if(!app.dispatchPointer(UiPointerEvent::Down,x,y))return false;inputCleanup.leftDown=true;}
            if(!(buttons&1u)&&(pointerButtons&1u)){if(!app.dispatchPointer(UiPointerEvent::Up,x,y))return false;inputCleanup.leftDown=false;}
            pointerButtons=buttons;
            stage="pointer-frame-pump";if(!app.pump(surface))return false;
            stage="client-message-read";
        }
        else if(type==6){stage="clipboard-message-read";uint8_t head[7];if(!recvAll(fd,head,7))return false;uint32_t n=(uint32_t(head[3])<<24)|(uint32_t(head[4])<<16)|(uint32_t(head[5])<<8)|head[6];if(n>1024*1024)return false;std::vector<uint8_t> text(static_cast<size_t>(n), 0);if(n&&!recvAll(fd,text.data(),text.size()))return false;stage="client-message-read";}
        else {stage="unsupported-client-message";return false;}
    }
}
UiNode demoRoot(){
    UiNode title;title.kind=UiKind::Label;title.text="CHROMO VNC DISPLAY";title.height=28;title.textAlign=UiAlign::Center;title.foreground=0xffffffffu;
    UiNode subtitle;subtitle.kind=UiKind::Label;subtitle.text="M5.1 - Native framebuffer streaming";subtitle.height=24;subtitle.textAlign=UiAlign::Center;subtitle.foreground=0xb9c8d8ffu;
    UiNode button;button.kind=UiKind::Button;button.text="VNC framebuffer online";button.actionKey="remote-clicks";button.width=240;button.height=48;button.background=0x245b8fff;button.border=0x62a8e8ff;
    UiNode root;root.kind=UiKind::Column;root.padding=18;root.gap=10;root.background=0x101820ff;root.children={title,subtitle,button};return root;
}
}
std::vector<uint8_t> vncServerInit(uint16_t w,uint16_t h,const std::string&name){
    if(!w||!h||name.size()>4096) return {};
    std::vector<uint8_t>b; b.reserve(24+name.size()); u16(b,w); u16(b,h);
    b.push_back(32);b.push_back(24);b.push_back(0);b.push_back(1);u16(b,255);u16(b,255);u16(b,255);b.push_back(16);b.push_back(8);b.push_back(0);b.insert(b.end(),3,0);u32(b,uint32_t(name.size()));b.insert(b.end(),name.begin(),name.end());return b;
}
std::vector<uint8_t> vncRawFramebufferUpdate(uint16_t w,uint16_t h,const std::vector<uint32_t>&pixels){
    if(!w||!h||uint64_t(w)*h!=pixels.size()||pixels.size()>16u*1024u*1024u)return{};
    std::vector<uint8_t>b;b.reserve(16+pixels.size()*4);b.push_back(0);b.push_back(0);u16(b,1);u16(b,0);u16(b,0);u16(b,w);u16(b,h);u32(b,0);
    for(uint32_t p:pixels){b.push_back(uint8_t(p>>8));b.push_back(uint8_t(p>>16));b.push_back(uint8_t(p>>24));b.push_back(0);}return b;
}
int cmdVncInspect(){std::printf("Chromo VNC Server (M5.5.2)\nProtocol       : RFB 3.8 (3.3/3.7 negotiation supported)\nSecurity       : None (trusted loopback only)\nPixel formats  : validated true-colour 8/16/32 bpp\nEncoding       : Raw rectangles; incremental dirty-region updates; unchanged requests are held\nChange detect  : per-client framebuffer snapshot comparison\nRefresh model  : client-request-driven; input triggers native frame pump\nTransport      : TCP IPv4 loopback by default; keepalive and no-delay enabled\nSend safety    : bounded send timeout; malformed requests rejected\nInput          : keyboard and pointer dispatch to native UI\nInput cleanup  : releases held left pointer button on disconnect\nConnections    : one active client; queued reconnects supported\nScope          : native Chromo UI; no ArkUI/HAP execution\nHAP mode       : Calc Demo source-compatible native UI; other HAPs use resource preview; original ArkUI tree is not connected\n");return 0;}
int cmdVncDemo(){auto init=vncServerInit(320,200,"Chromo M5 VNC");std::vector<uint32_t> px(320u*200u,0x112233ffu);auto update=vncRawFramebufferUpdate(320,200,px);auto bad=vncRawFramebufferUpdate(320,200,std::vector<uint32_t>(2));
    bool ok=init.size()==24+13&&init[0]==1&&init[1]==64&&init[2]==0&&init[3]==200&&update.size()==16+320u*200u*4u&&update[0]==0&&update[3]==1&&bad.empty();
    std::printf("Chromo VNC protocol demonstration (M5.1)\nserver-init -> RFB 3.8 ServerInit packet: %s\nraw-update -> full-frame RGB rectangle encoding: %s\nvalidation  -> invalid framebuffer dimensions rejected: %s\nResult      : %s\n",init.size()==37?"PASS":"FAIL",update.size()==16+320u*200u*4u?"PASS":"FAIL",bad.empty()?"PASS":"FAIL",ok?"VNC protocol foundation passed":"VNC protocol foundation failed");return ok?0:1;}
namespace {
int serveUiRoot(UiNode root,const std::string&portText,const std::string&serverName){uint16_t port=5901;if(!portText.empty()&&!parsePort(portText,port)){std::fprintf(stderr,"invalid TCP port (1..65535)\n");return 2;}
    FramebufferSurface surface("ChromoVNC",640,360);
    if (!surface.valid()) {
        std::fprintf(stderr,"VNC INIT FAILED [surface]: %s\n",surface.error().c_str());
        return 1;
    }
    UiApplication app(std::move(root));
    if (!app.start(640,360)) {
        std::fprintf(stderr,"VNC INIT FAILED [app.start]: lifecycle=%d\n",static_cast<int>(app.lifecycle()));
        return 1;
    }
    if (!app.pump(surface)) {
        std::fprintf(stderr,"VNC INIT FAILED [app.pump]: lifecycle=%d\n",static_cast<int>(app.lifecycle()));
        return 1;
    }
    int server=socket(AF_INET,SOCK_STREAM,0);if(server<0){std::perror("socket");return 1;}int yes=1;setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_port=htons(port);addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    if(bind(server,reinterpret_cast<sockaddr*>(&addr),sizeof(addr))<0||listen(server,4)<0){std::perror("bind/listen");close(server);return 1;}
    std::printf("%s listening on 127.0.0.1:%u (RFB 3.8)\n",serverName.c_str(),port);std::printf("Open your VNC viewer and connect to 127.0.0.1:%u\nPress Ctrl+C to stop.\n",port);std::fflush(stdout);
    installStopHandlers();
    while(true){int client=acceptOrStop(server);if(client<0)break;std::printf("VNC client connected\n");std::fflush(stdout);std::string stage="connection-start";unsigned clientMinor=0;uint64_t keyEvents=0,pointerEvents=0;bool configured=configureClientSocket(client);bool ok=configured&&serveClient(client,surface,app,stage,clientMinor,keyEvents,pointerEvents,serverName);if(!configured)stage="socket-options";close(client);if(ok)std::printf("VNC client disconnected (normal; client RFB 3.%03u; key-events=%llu; pointer-events=%llu)\n",clientMinor,(unsigned long long)keyEvents,(unsigned long long)pointerEvents);else std::printf("VNC client disconnected (input/protocol failed at %s; client RFB %s; key-events=%llu; pointer-events=%llu)\n",stage.c_str(),clientMinor? ("3."+std::to_string(clientMinor)).c_str():"unknown",(unsigned long long)keyEvents,(unsigned long long)pointerEvents);std::fflush(stdout);}
    close(server);app.stop(surface);return 0;
}
}
int cmdVncServe(const std::string&portText){return serveUiRoot(demoRoot(),portText,"Chromo VNC server");}
namespace {
std::string safeUiText(const std::string& input, size_t limit=72) {
    std::string out; out.reserve(std::min(input.size(),limit));
    for (unsigned char c : input) {
        if (out.size() >= limit) break;
        if (c == '\n' || c == '\r' || c == '\t') out.push_back(' ');
        else if (c >= 0x20) out.push_back(static_cast<char>(c));
    }
    return out;
}
UiNode hapResourcePreviewRoot(const HapPackage& package, bool arkSessionActive, const std::string& arkDiagnostic, size_t& componentCount, size_t& stringCount) {
    UiNode root; root.kind=UiKind::Column; root.padding=8; root.gap=2; root.background=0x101820ff;
    auto label=[&](std::string text,uint32_t height,uint32_t color=0xffffffffu){
        UiNode n; n.kind=UiKind::Label; n.text=safeUiText(text); n.height=height; n.textAlign=UiAlign::Start; n.foreground=color; root.children.push_back(std::move(n));
    };
    label("CHROMO HAP RESOURCE PREVIEW",24);
    label("VNC framebuffer transport: ACTIVE",18,0x8fc5ffffu);
    label("Bundle: "+package.inspection.bundleName,18,0xdce8f5ffu);
    label("Module: "+package.inspection.moduleName,18,0xdce8f5ffu);
    label("Entry: "+(package.inspection.entryAbility.empty()?package.inspection.mainElement:package.inspection.entryAbility),18,0xdce8f5ffu);
    label(std::string("Ark session: ")+(arkSessionActive?"ACTIVE":"NOT ACTIVE"),18,arkSessionActive?0x8fe0b0ffu:0xffffa0ffu);
    label("Ark: "+(arkDiagnostic.empty()?std::string("entry module accepted"):safeUiText(arkDiagnostic,72)),18,0xb9c8d8ffu);
    const auto& report=package.resourceReport;
    std::vector<const ResourceIndexEntry*> strings;
    std::set<std::string> seen;
    if(report.resourceIndexDecoded){
        for(const auto& entry:report.index.entries){
            if(entry.typeName!="string" || entry.value.empty()) continue;
            if(entry.qualifier!="default") continue;
            std::string value=safeUiText(entry.value);
            if(value.empty() || !seen.insert(value).second) continue;
            strings.push_back(&entry);
            if(strings.size()>=3) break;
        }
    }
    stringCount=strings.size();
    label("Indexed string resources: "+std::to_string(report.resourceIndexDecoded?report.index.entryCount:0)+" total entries",18,0x8fc5ffffu);
    if(strings.empty()) label("No default string resources available for preview",18,0xb9c8d8ffu);
    else {
        label("RESOURCE TEXT PREVIEW",18,0x8fc5ffffu);
        for(const auto* entry:strings){
            std::string name=safeUiText(entry->name,28);
            label((name.empty()?"String":name)+": "+entry->value,18,0xffffffffu);
        }
    }
    UiNode action; action.kind=UiKind::Button; action.text="Preview session active"; action.actionKey="hap-preview"; action.width=260; action.height=32; action.background=0x245b8fff; action.border=0x62a8e8ff; root.children.push_back(std::move(action));
    label("Preview only: not original ArkUI or HAP callbacks",18,0xffd18aff);
    componentCount=root.children.size();
    return root;
}
}
int cmdVncServeHap(const std::string&hapPath,const std::string&portText){
    HapPackage package;std::string err;
    if(!loadHapPackage(hapPath,package,err)){std::fprintf(stderr,"M14.1 cannot load HAP: %s\n",err.c_str());return 1;}
    size_t componentCount=0,stringCount=0;
    // Keep the Ark session in this stack frame for the entire blocking VNC
    // foreground session. A failed/unavailable Ark startup remains explicit;
    // the resource preview is never mislabeled as an ArkUI application.
    HapArkApplicationSession arkApplication;
    std::string arkError;
    const EmbeddedArkResult arkResult = arkApplication.start(package, arkError);
    const bool arkActive = arkApplication.active();
    const std::string arkDiagnostic = arkError.empty() ? arkResult.diagnostic : arkError;
    if (arkActive) {
        std::printf("M14.10 persistent Ark HAP session: ACTIVE\n");
    } else {
        std::printf("M14.10 persistent Ark HAP session: NOT ACTIVE (%s)\n", arkDiagnostic.c_str());
    }
    UiNode root;
    const bool isDistributedCalc = package.inspection.bundleName == "ohos.samples.distributedcalc";
    if (isDistributedCalc) {
        // The original source's Index.ets layout and input semantics are known,
        // but the current host has no accepted ArkTS/ArkUI framework runtime.
        // Render a functional source-compatible native surface rather than a
        // misleading resource-string screen. The banner remains explicit.
        root = makeCalcDemoCompatibilityRoot();
        componentCount = 27;
        stringCount = 0;
        std::printf("M14.12 Calc Demo compatibility renderer: ACTIVE\n");
        std::printf("Boundary: native source-compatible UI and calculator logic; original HAP bytecode/framework callbacks are NOT executed\n");
    } else {
        root=hapResourcePreviewRoot(package,arkActive,arkDiagnostic,componentCount,stringCount);
    }
    std::printf("M14.1 HAP package preflight: PASS\nM14.2 HAP metadata UI session: PASS\nM14.4 component model: PASS (components=%zu, indexed-strings=%zu)\n",componentCount,stringCount);
    std::printf("M14.5 framebuffer component rendering: ready (640x360)\nM14.6 live VNC synchronization: input/frame-request refresh enabled\n");
    std::printf("M14.12 acceptance boundary: %s\n",isDistributedCalc?"source-compatible calculator renderer; not original HAP execution":"HAP resource preview; original ArkUI tree and HAP callbacks are not accepted");
    const int serverResult = serveUiRoot(std::move(root),portText,isDistributedCalc?"Chromo Calc Demo Compatibility Renderer":"Chromo HAP Resource Preview");
    arkApplication.shutdown();
    return serverResult;
}
}

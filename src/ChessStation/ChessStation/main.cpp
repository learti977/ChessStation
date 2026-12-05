#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/libkernel.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <sstream>
#include "graphics.h"
#include "chess.hpp"

std::stringstream debugLogStream;
static constexpr int W=1920, H=1080, SQUARE=100, BOARD_X=140, BOARD_Y=110;

static Color rgb(int r,int g,int b) { return Color{(uint8_t)r,(uint8_t)g,(uint8_t)b}; }

static const uint8_t* glyph(char c) {
    static const uint8_t blank[7]={0,0,0,0,0,0,0};
    static const uint8_t question[7]={14,17,1,2,4,0,4};
    static const uint8_t A[7]={14,17,17,31,17,17,17}, B[7]={30,17,17,30,17,17,30};
    static const uint8_t C[7]={14,17,16,16,16,17,14}, D[7]={30,17,17,17,17,17,30};
    static const uint8_t E[7]={31,16,16,30,16,16,31}, F[7]={31,16,16,30,16,16,16};
    static const uint8_t G[7]={14,17,16,23,17,17,15}, Hh[7]={17,17,17,31,17,17,17};
    static const uint8_t I[7]={14,4,4,4,4,4,14}, J[7]={7,2,2,2,18,18,12};
    static const uint8_t K[7]={17,18,20,24,20,18,17}, L[7]={16,16,16,16,16,16,31};
    static const uint8_t M[7]={17,27,21,21,17,17,17}, N[7]={17,25,21,19,17,17,17};
    static const uint8_t O[7]={14,17,17,17,17,17,14}, P[7]={30,17,17,30,16,16,16};
    static const uint8_t Q[7]={14,17,17,17,21,18,13}, R[7]={30,17,17,30,20,18,17};
    static const uint8_t S[7]={15,16,16,14,1,1,30}, T[7]={31,4,4,4,4,4,4};
    static const uint8_t U[7]={17,17,17,17,17,17,14}, V[7]={17,17,17,17,17,10,4};
    static const uint8_t W[7]={17,17,17,21,21,21,10}, X[7]={17,17,10,4,10,17,17};
    static const uint8_t Y[7]={17,17,10,4,4,4,4}, Z[7]={31,1,2,4,8,16,31};
    static const uint8_t n0[7]={14,17,19,21,25,17,14}, n1[7]={4,12,4,4,4,4,14};
    static const uint8_t n2[7]={14,17,1,2,4,8,31}, n3[7]={30,1,1,14,1,1,30};
    static const uint8_t n4[7]={2,6,10,18,31,2,2}, n5[7]={31,16,16,30,1,1,30};
    static const uint8_t n6[7]={14,16,16,30,17,17,14}, n7[7]={31,1,2,4,8,8,8};
    static const uint8_t n8[7]={14,17,17,14,17,17,14}, n9[7]={14,17,17,15,1,1,14};
    static const uint8_t colon[7]={0,4,4,0,4,4,0}, dash[7]={0,0,0,31,0,0,0};
    static const uint8_t dot[7]={0,0,0,0,0,12,12};
    switch(c) {
        case 'A':return A; case 'B':return B; case 'C':return C; case 'D':return D;
        case 'E':return E; case 'F':return F; case 'G':return G; case 'H':return Hh;
        case 'I':return I; case 'J':return J; case 'K':return K; case 'L':return L;
        case 'M':return M; case 'N':return N; case 'O':return O; case 'P':return P;
        case 'Q':return Q; case 'R':return R; case 'S':return S; case 'T':return T;
        case 'U':return U; case 'V':return V; case 'W':return W; case 'X':return X;
        case 'Y':return Y; case 'Z':return Z;
        case '0':return n0; case '1':return n1; case '2':return n2; case '3':return n3;
        case '4':return n4; case '5':return n5; case '6':return n6; case '7':return n7;
        case '8':return n8; case '9':return n9; case ':':return colon; case '-':return dash;
        case '.':return dot; case ' ':return blank; default:return question;
    }
}

static void drawChar(Scene2D* scene,char ch,int x,int y,int scale,Color color) {
    const uint8_t* rows=glyph(ch);
    for(int r=0;r<7;++r) for(int c=0;c<5;++c)
        if(rows[r] & (1u << (4-c))) scene->DrawRectangle(x+c*scale,y+r*scale,scale,scale,color);
}
static void drawText(Scene2D* scene,const char* text,int x,int y,int scale,Color color) {
    for(int i=0;text[i];++i) drawChar(scene,text[i],x+i*6*scale,y,scale,color);
}

// Compact original pixel-art silhouettes: each piece has its own recognizable shape.
static void drawPiece(Scene2D* scene,char piece,int x,int y,Color fill,Color outline) {
    static const uint16_t shapes[6][12]={
        {0x000,0x180,0x3C0,0x3C0,0x180,0x180,0x3C0,0x7E0,0x7E0,0xFF0,0xFF0,0x000}, // pawn
        {0x000,0x660,0x660,0x3C0,0x3C0,0x7E0,0x7E0,0x7E0,0xFF0,0xFF0,0xFF0,0x000}, // bishop
        {0x000,0x660,0x660,0x3C0,0x3C0,0x7E0,0x7E0,0x7E0,0xFF0,0xFF0,0xFF0,0x000}, // knight base (head added below)
        {0x000,0x000,0xFF0,0x990,0xFF0,0xFF0,0xFF0,0xFF0,0xFF0,0xFF0,0xFF0,0x000}, // rook
        {0x000,0x180,0x3C0,0x7E0,0xDB0,0xFF0,0x7E0,0x7E0,0xFF0,0xFF0,0xFF0,0x000}, // queen
        {0x000,0x180,0x3C0,0x7E0,0x7E0,0xFF0,0x7E0,0x7E0,0xFF0,0xFF0,0xFF0,0x000}  // king
    };
    const char p=(piece>='a'&&piece<='z')?(char)(piece-'a'+'A'):piece;
    int type=0;
    switch(p) { case 'P':type=0;break; case 'B':type=1;break; case 'N':type=2;break;
                case 'R':type=3;break; case 'Q':type=4;break; case 'K':type=5;break; default:return; }
    for(int r=0;r<12;++r) for(int col=0;col<12;++col) {
        bool on=(shapes[type][r] & (1u << (11-col)))!=0;
        if(type==2 && r<6) on=(r==0?(col>=3&&col<=8):r==1?(col>=2&&col<=9):r==2?(col>=1&&col<=9):r==3?(col>=1&&col<=8):r==4?(col>=2&&col<=7):r==5?(col>=4&&col<=7):false);
        if(type==1 && r>=1&&r<=4&&col==6) on=false;
        if(type==5 && r==0) on=(col>=4&&col<=7);
        if(on) scene->DrawRectangle(x+col*5,y+r*5,5,5,outline);
    }
    for(int r=0;r<12;++r) for(int col=0;col<12;++col) {
        bool on=(shapes[type][r] & (1u << (11-col)))!=0;
        if(type==2 && r<6) on=(r==0?(col>=3&&col<=8):r==1?(col>=2&&col<=9):r==2?(col>=1&&col<=9):r==3?(col>=1&&col<=8):r==4?(col>=2&&col<=7):r==5?(col>=4&&col<=7):false);
        if(type==1 && r>=1&&r<=4&&col==6) on=false;
        if(type==5 && r==0) on=(col>=4&&col<=7);
        if(on && r>0 && col>0 && col<11 && !(shapes[type][r] & (1u << (11-col-1))) && !(shapes[type][r-1] & (1u << (11-col))))
            scene->DrawRectangle(x+col*5+1,y+r*5+1,3,3,fill);
    }
    if(type==5) scene->DrawRectangle(x+25,y-5,10,5,fill);
}
static void border(Scene2D* scene,int x,int y,int w,int h,int t,Color c) {
    scene->DrawRectangle(x,y,w,t,c); scene->DrawRectangle(x,y+h-t,w,t,c);
    scene->DrawRectangle(x,y,t,h,c); scene->DrawRectangle(x+w-t,y,t,h,c);
}
static void render(Scene2D* scene,const chess::Game& game,int cursor,int selected) {
    const Color bg=rgb(17,22,31), light=rgb(224,211,185), dark=rgb(92,112,105);
    const Color whitePiece=rgb(248,246,230), blackPiece=rgb(21,29,34);
    scene->FrameBufferFill(bg);
    drawText(scene,"CHESSSTATION",BOARD_X,30,7,rgb(238,194,105));
    drawText(scene,"LOCAL BUILD - PS4",BOARD_X+590,44,3,rgb(151,168,177));
    for(int r=0;r<8;++r) for(int c=0;c<8;++c) {
        const int x=BOARD_X+c*SQUARE, y=BOARD_Y+r*SQUARE, index=r*8+c;
        scene->DrawRectangle(x,y,SQUARE,SQUARE,((r+c)&1)?dark:light);
        if(index==selected) border(scene,x+2,y+2,SQUARE-4,SQUARE-4,5,rgb(235,185,69));
        if(index==cursor) border(scene,x+7,y+7,SQUARE-14,SQUARE-14,4,rgb(90,206,171));
        const char p=game.pieceAt(index);
        if(p!='.') {
            const bool wp=p>='A'&&p<='Z';
            const int px=x+20, py=y+20;
            drawPiece(scene,p,px,py,wp?whitePiece:blackPiece,wp?rgb(39,45,43):rgb(220,224,211));
        }
    }
    for(int i=0;i<8;++i) {
        char file[2]={(char)('A'+i),0}, rank[2]={(char)('8'-i),0};
        drawText(scene,file,BOARD_X+i*SQUARE+42,BOARD_Y+8*SQUARE+12,3,rgb(198,207,204));
        drawText(scene,rank,BOARD_X-27,BOARD_Y+i*SQUARE+43,3,rgb(198,207,204));
    }
    const int panelX=1050;
    drawText(scene,"GAME",panelX,150,6,rgb(238,194,105));
    drawText(scene,game.sideToMove()==chess::Side::White?"WHITE TO MOVE":"BLACK TO MOVE",panelX,220,4,rgb(235,239,231));
    if(game.checkmate()) drawText(scene,"CHECKMATE",panelX,290,5,rgb(240,110,110));
    else if(game.stalemate()) drawText(scene,"STALEMATE",panelX,290,5,rgb(240,190,110));
    else if(game.inCheck(game.sideToMove())) drawText(scene,"CHECK",panelX,290,5,rgb(240,110,110));
    drawText(scene,"D-PAD  MOVE CURSOR",panelX,430,3,rgb(174,190,197));
    drawText(scene,"CROSS  SELECT / MOVE",panelX,475,3,rgb(174,190,197));
    drawText(scene,"CIRCLE CANCEL SELECTION",panelX,520,3,rgb(174,190,197));
    drawText(scene,"OPTIONS NEW GAME",panelX,565,3,rgb(174,190,197));
    drawText(scene,"TWO PLAYER LOCAL",panelX,700,4,rgb(238,194,105));
    drawText(scene,"ONLINE AND ENGINE MODES",panelX,755,3,rgb(174,190,197));
    drawText(scene,"ARE NOT IN THIS BUILD",panelX,795,3,rgb(174,190,197));
}


static void renderStartup(Scene2D* scene,int cursor) {
    scene->FrameBufferFill(rgb(17,22,31));
    drawText(scene,"CHESSSTATION",490,175,10,rgb(238,194,105));
    drawText(scene,"CHESS ON YOUR PS4",650,300,4,rgb(151,168,177));
    const char* items[3]={"PLAY OFFLINE","PLAY ONLINE","SETTINGS"};
    for(int i=0;i<3;++i) {
        const int y=455+i*115;
        const Color c=(i==cursor)?rgb(238,194,105):rgb(220,226,222);
        if(i==cursor) {
            scene->DrawRectangle(560,y-20,800,78,rgb(39,49,60));
            border(scene,560,y-20,800,78,3,rgb(238,194,105));
        }
        drawText(scene,items[i],690,y,5,c);
    }
    drawText(scene,"D-PAD SELECT    CROSS CONFIRM",585,900,3,rgb(151,168,177));
}
static void renderInfo(Scene2D* scene,bool settings) {
    scene->FrameBufferFill(rgb(17,22,31));
    drawText(scene,"CHESSSTATION",490,175,10,rgb(238,194,105));
    if(settings) {
        drawText(scene,"SETTINGS",760,390,6,rgb(238,194,105));
        drawText(scene,"STARTUP: SHOW MENU",650,520,4,rgb(220,226,222));
        drawText(scene,"ONLINE PROVIDER: LICHESS ONLY",510,600,3,rgb(151,168,177));
    } else {
        drawText(scene,"ONLINE PLAY",700,390,6,rgb(238,194,105));
        drawText(scene,"LICHESS CONNECTION IS NOT READY YET",420,520,4,rgb(220,226,222));
        drawText(scene,"OFFLINE CHESS IS AVAILABLE NOW",500,600,3,rgb(151,168,177));
    }
    drawText(scene,"CIRCLE BACK TO MENU",650,850,3,rgb(151,168,177));
}

int main() {
    setvbuf(stdout,nullptr,_IONBF,0);
    auto scene = new Scene2D(W,H,4);
    if(!scene->Init(0xC000000,2)) { printf("ChessStation: video init failed\n"); for(;;) sceKernelUsleep(1000000); }
    if(scePadInit()!=0) printf("ChessStation: pad init failed\n");
    OrbisUserServiceInitializeParams params{};
    params.priority=ORBIS_KERNEL_PRIO_FIFO_LOWEST;
    sceUserServiceInitialize(&params);
    int userId=0;
    sceUserServiceGetInitialUser(&userId);
    const int pad=scePadOpen(userId,0,0,nullptr);
    chess::Game game;
    int screen=0, menuCursor=0;
    int cursor=52, selected=-1;
    uint32_t previous=0;
    int frame=0;
    for(;;) {
        if(pad>=0) {
            OrbisPadData data{};
            if(scePadReadState(pad,&data)==0) {
                const uint32_t buttons=(uint32_t)data.buttons;
                const uint32_t pressed=buttons & ~previous;
                previous=buttons;
                if(screen==0) {
                    if(pressed & ORBIS_PAD_BUTTON_UP) menuCursor=(menuCursor+2)%3;
                    if(pressed & ORBIS_PAD_BUTTON_DOWN) menuCursor=(menuCursor+1)%3;
                    if(pressed & ORBIS_PAD_BUTTON_CROSS) {
                        if(menuCursor==0) { game.reset(); selected=-1; cursor=52; screen=1; }
                        else if(menuCursor==1) screen=2;
                        else screen=3;
                    }
                } else if(screen==2 || screen==3) {
                    if(pressed & ORBIS_PAD_BUTTON_CIRCLE) screen=0;
                } else {
                    if(pressed & ORBIS_PAD_BUTTON_UP) cursor=(cursor/8>0)?cursor-8:cursor;
                    if(pressed & ORBIS_PAD_BUTTON_DOWN) cursor=(cursor/8<7)?cursor+8:cursor;
                    if(pressed & ORBIS_PAD_BUTTON_LEFT) cursor=(cursor%8>0)?cursor-1:cursor;
                    if(pressed & ORBIS_PAD_BUTTON_RIGHT) cursor=(cursor%8<7)?cursor+1:cursor;
                    if(pressed & ORBIS_PAD_BUTTON_CIRCLE) {
                        if(selected>=0) selected=-1;
                        else screen=0;
                    }
                    if(pressed & ORBIS_PAD_BUTTON_OPTIONS) { game.reset(); selected=-1; cursor=52; }
                    if(pressed & ORBIS_PAD_BUTTON_CROSS && !game.checkmate() && !game.stalemate()) {
                    if(selected<0) {
                        const char p=game.pieceAt(cursor);
                        const bool mine=game.sideToMove()==chess::Side::White?(p>='A'&&p<='Z'):(p>='a'&&p<='z');
                        if(mine) selected=cursor;
                    } else if(cursor==selected) selected=-1;
                    else if(game.tryMove(selected,cursor)) selected=-1;
                    else {
                        const char p=game.pieceAt(cursor);
                        const bool mine=game.sideToMove()==chess::Side::White?(p>='A'&&p<='Z'):(p>='a'&&p<='z');
                        selected=mine?cursor:-1;
                    }
                    }
                }
            }
        }
        if(screen==0) renderStartup(scene,menuCursor);
        else if(screen==2) renderInfo(scene,false);
        else if(screen==3) renderInfo(scene,true);
        else render(scene,game,cursor,selected);
        scene->SubmitFlip(frame);
        scene->FrameWait(frame);
        scene->FrameBufferSwap();
        ++frame;
    }
    return 0;
}

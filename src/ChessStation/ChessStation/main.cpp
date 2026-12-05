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
#include "piece_assets.hpp"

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

// Piece images are embedded in the executable by the build step.
static void drawPieceImage(Scene2D* scene,char piece,int x,int y,Color background) {
    const char p=(piece>='a'&&piece<='z')?(char)(piece-'a'+'A'):piece;
    int asset=-1;
    switch(p) {
        case 'K': asset=(piece>='a'&&piece<='z')?6:0; break;
        case 'Q': asset=(piece>='a'&&piece<='z')?7:1; break;
        case 'R': asset=(piece>='a'&&piece<='z')?8:2; break;
        case 'B': asset=(piece>='a'&&piece<='z')?9:3; break;
        case 'N': asset=(piece>='a'&&piece<='z')?10:4; break;
        case 'P': asset=(piece>='a'&&piece<='z')?11:5; break;
        default: return;
    }
    constexpr int sourceSize=45, drawSize=76;
    const uint8_t* pixels=CHESS_PIECE_RGBA[asset];
    for(int py=0;py<drawSize;++py) for(int px=0;px<drawSize;++px) {
        const int sx=px*sourceSize/drawSize, sy=py*sourceSize/drawSize;
        const int offset=(sy*sourceSize+sx)*4;
        const int alpha=pixels[offset+3];
        if(alpha==0) continue;
        const int inv=255-alpha;
        const uint8_t r=(uint8_t)((pixels[offset]*alpha+background.r*inv)/255);
        const uint8_t g=(uint8_t)((pixels[offset+1]*alpha+background.g*inv)/255);
        const uint8_t blue=(uint8_t)((pixels[offset+2]*alpha+background.b*inv)/255);
        scene->DrawPixel(x+px,y+py,rgb(r,g,blue));
    }
}
static void border(Scene2D* scene,int x,int y,int w,int h,int t,Color c) {
    scene->DrawRectangle(x,y,w,t,c); scene->DrawRectangle(x,y+h-t,w,t,c);
    scene->DrawRectangle(x,y,t,h,c); scene->DrawRectangle(x+w-t,y,t,h,c);
}
static void render(Scene2D* scene,const chess::Game& game,int cursor,int selected,bool flipBoard=false) {
    const Color bg=rgb(17,22,31), light=rgb(224,211,185), dark=rgb(92,112,105);
    const Color whitePiece=rgb(248,246,230), blackPiece=rgb(21,29,34);
    scene->FrameBufferFill(bg);
    const auto legalHints=(selected>=0)?game.legalMovesFrom(selected):std::vector<chess::Move>{};
    drawText(scene,"CHESSSTATION",BOARD_X,30,7,rgb(238,194,105));
    drawText(scene,"LOCAL BUILD - PS4",BOARD_X+590,44,3,rgb(151,168,177));
    for(int r=0;r<8;++r) for(int c=0;c<8;++c) {
        const int x=BOARD_X+c*SQUARE, y=BOARD_Y+r*SQUARE;
        const int boardIndex=flipBoard?(7-r)*8+(7-c):r*8+c;
        const Color squareColor=((r+c)&1)?dark:light;
        scene->DrawRectangle(x,y,SQUARE,SQUARE,squareColor);
        if(boardIndex==selected) border(scene,x+2,y+2,SQUARE-4,SQUARE-4,5,rgb(235,185,69));
        if(selected>=0) {
            for(const auto& move:legalHints) if(move.to==boardIndex) {
                border(scene,x+5,y+5,SQUARE-10,SQUARE-10,5,rgb(91,214,164));
                scene->DrawRectangle(x+44,y+44,12,12,rgb(91,214,164));
                break;
            }
        }
        if(boardIndex==cursor) border(scene,x+7,y+7,SQUARE-14,SQUARE-14,4,rgb(90,206,171));
        const char p=game.pieceAt(boardIndex);
        if(p!='.') drawPieceImage(scene,p,x+12,y+12,squareColor);
    }
    for(int i=0;i<8;++i) {
        char file[2]={(char)(flipBoard?'H'-i:'A'+i),0};
        char rank[2]={(char)(flipBoard?'1'+i:'8'-i),0};
        drawText(scene,file,BOARD_X+i*SQUARE+42,BOARD_Y+8*SQUARE+12,3,rgb(198,207,204));
        drawText(scene,rank,BOARD_X-27,BOARD_Y+i*SQUARE+43,3,rgb(198,207,204));
    }
    const int panelX=1050;
    drawText(scene,"GAME",panelX,150,6,rgb(238,194,105));
    drawText(scene,game.sideToMove()==chess::Side::White?"WHITE TO MOVE":"BLACK TO MOVE",panelX,220,4,rgb(235,239,231));
    if(game.checkmate()) drawText(scene,"CHECKMATE",panelX,290,5,rgb(240,110,110));
    else if(game.stalemate()) drawText(scene,"STALEMATE",panelX,290,5,rgb(240,190,110));
    else if(game.inCheck(game.sideToMove())) drawText(scene,"CHECK",panelX,290,5,rgb(240,110,110));
    drawText(scene,"D-PAD OR TOUCHPAD SELECT",panelX,430,3,rgb(174,190,197));
    drawText(scene,"CROSS OR TOUCH TAP PICK",panelX,475,3,rgb(174,190,197));
    drawText(scene,"GREEN = LEGAL DESTINATION",panelX,520,3,rgb(91,214,164));
    drawText(scene,"CIRCLE CANCEL SELECTION",panelX,565,3,rgb(174,190,197));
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
    // Set from online match metadata when the authenticated Lichess player is Black.
    // Offline games always keep White at the bottom.
    bool onlineBlackPerspective=false;
    uint32_t previous=0;
    bool touchWasDown=false;
    int frame=0;
    for(;;) {
        if(pad>=0) {
            OrbisPadData data{};
            if(scePadReadState(pad,&data)==0) {
                const uint32_t buttons=(uint32_t)data.buttons;
                const uint32_t pressed=buttons & ~previous;
                previous=buttons;
                const bool touchDown=(data.touch.fingers>0);
                const bool touchTap=touchDown && !touchWasDown;
                touchWasDown=touchDown;
                int touchSquare=-1;
                if(touchTap) {
                    const int tx=(int)data.touch.touch[0].x;
                    const int ty=(int)data.touch.touch[0].y;
                    if(tx>=BOARD_X && tx<BOARD_X+8*SQUARE && ty>=BOARD_Y && ty<BOARD_Y+8*SQUARE) {
                        const int col=(tx-BOARD_X)/SQUARE, row=(ty-BOARD_Y)/SQUARE;
                        const int viewIndex=row*8+col;
                        touchSquare=onlineBlackPerspective?63-viewIndex:viewIndex;
                    }
                }
                const bool selectPressed=(pressed & ORBIS_PAD_BUTTON_CROSS) || (touchTap && touchSquare>=0);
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
                    int viewCursor=onlineBlackPerspective?63-cursor:cursor;
                    if(pressed & ORBIS_PAD_BUTTON_UP) viewCursor=(viewCursor/8>0)?viewCursor-8:viewCursor;
                    if(pressed & ORBIS_PAD_BUTTON_DOWN) viewCursor=(viewCursor/8<7)?viewCursor+8:viewCursor;
                    if(pressed & ORBIS_PAD_BUTTON_LEFT) viewCursor=(viewCursor%8>0)?viewCursor-1:viewCursor;
                    if(pressed & ORBIS_PAD_BUTTON_RIGHT) viewCursor=(viewCursor%8<7)?viewCursor+1:viewCursor;
                    cursor=onlineBlackPerspective?63-viewCursor:viewCursor;
                    if(pressed & ORBIS_PAD_BUTTON_CIRCLE) {
                        if(selected>=0) selected=-1;
                        else screen=0;
                    }
                    if(pressed & ORBIS_PAD_BUTTON_OPTIONS) { game.reset(); selected=-1; cursor=52; }
                    if(touchSquare>=0) cursor=touchSquare;
                    if(selectPressed && !game.checkmate() && !game.stalemate()) {
                        const int target=touchSquare>=0?touchSquare:cursor;
                        if(selected<0) {
                            const char p=game.pieceAt(target);
                            const bool mine=game.sideToMove()==chess::Side::White?(p>='A'&&p<='Z'):(p>='a'&&p<='z');
                            if(mine) selected=target;
                        } else if(target==selected) selected=-1;
                        else if(game.tryMove(selected,target)) selected=-1;
                        else {
                            const char p=game.pieceAt(target);
                            const bool mine=game.sideToMove()==chess::Side::White?(p>='A'&&p<='Z'):(p>='a'&&p<='z');
                            selected=mine?target:-1;
                        }
                    }
                }
            }
        }
        if(screen==0) renderStartup(scene,menuCursor);
        else if(screen==2) renderInfo(scene,false);
        else if(screen==3) renderInfo(scene,true);
        else render(scene,game,cursor,selected,onlineBlackPerspective);
        scene->SubmitFlip(frame);
        scene->FrameWait(frame);
        scene->FrameBufferSwap();
        ++frame;
    }
    return 0;
}

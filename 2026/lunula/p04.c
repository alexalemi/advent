// Written by lunula.
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
typedef uint64_t V;typedef int64_t i64;typedef uint64_t u64;typedef uint32_t u32;typedef uint8_t u8;
typedef struct{u8 op,a,b,c;int32_t k;}Ins;typedef struct{u32 rc;u8 type,flag;uint16_t pad;u32 n,cap;}Obj;
typedef struct Frame{const Ins*ip;V*r;void*p;u32 prev,aux;}Fr;
typedef struct Pr{Ins*code;V*k;int nreg,npar,rest,ncap,ncode,nk;V self,name;void*own;int sig;u32 id;void*need0,*dig;V(*nat)(V*,struct Frame*,V*,int);}Pr;
struct Cur{const Ins*ip;V*r;Fr*fs;V*K;};
typedef struct Rt{V(*flo)(double);void(*free)(void*);V(*arith_d)(int,V,V,int);bool(*lt_d)(V,V,int);bool(*le_d)(V,V,int);bool(*eq_d)(V,V,int);V(*nthv)(V,V);V(*getv)(V,V,V);i64(*countv)(V);V(*ncall)(void*,V*,int);V(*clos)(void*,V*,int);V(*vec)(V*,int);void(*take)(V*,const void*);bool(*callnat)(V*,int);struct Cur*cur;char**gl;V*stk_end;Fr*fr_end;char**cstack;V(*mkstr)(const char*,size_t);V(*mkint)(i64);void(*err)(const char*,...);void(*impure)(const char*);V(*massoc)(V,V,V);V**top;void**topf;}Rt;
struct LnAotE{char dig[33];V(*f)(V*,Fr*,V*,int);};struct LnFn{const char*s;V(*f)(V*,int);int n;};struct LnC{char dig[33];const struct LnFn*fns;Rt**rt;};struct LnAot{u32 abi;int n;const struct LnAotE*e;Rt*rt;const char*src;size_t nsrc;int optimised,nc;const struct LnC*c;};
__attribute__((unused)) static Rt R;
#define UN(x) __builtin_expect(!!(x),0)
#define LIKELY(x) __builtin_expect(!!(x),1)
#define NIL 6ull
#define FALSE 14ull
#define TRUE 22ull
#define HOLE 30ull
#define GONE 46ull
#define BOOL(b) ((b)?TRUE:FALSE)
#define TAG(v) ((v)&7)
#define ISINT(v) (TAG(v)==0)
#define ISPTR(v) (TAG(v)==2)
#define OB(v) ((Obj*)((v)-2))
#define ISSF(v) (0x32>>TAG(v)&1)
#define ISFLO(v) (ISSF(v)||(ISPTR(v)&&OB(v)->type==0))
#define ISNUM(v) (ISINT(v)||ISFLO(v))
#define ISVEC(v) (ISPTR(v)&&OB(v)->type==2)
#define ISFN(v) (ISPTR(v)&&OB(v)->type==4)
#define ISEXPR(v) (ISPTR(v)&&OB(v)->type==12)
#define FNP(v) (*(Pr**)(OB(v)+1))
#define FALSY(v) (((v)&~8ull)==6)
#define GLOB(k) (*(V*)(*R.gl+(size_t)(k)*GLOBSZ+GLOBV))
__attribute__((unused)) static inline void inc(V v){if(ISPTR(v))OB(v)->rc++;}
__attribute__((unused)) static inline void dec(V v){if(ISPTR(v)&&UN(--OB(v)->rc==0))R.free(OB(v));}
__attribute__((unused)) static inline double unflo(V v){if(LIKELY(ISSF(v))){u64 u=(v-1)<<60|(v-1)>>4;double d;memcpy(&d,&u,8);return d;}double d=*(double*)(OB(v)+1);dec(v);return d;}
__attribute__((unused)) static inline bool same(V x,V y){if(x==y)return true;if((0xc9>>TAG(x)&1)&&(0xc9>>TAG(y)&1))return false;if(TAG(x)==0||TAG(x)==3||(TAG(x)==6&&x<HOLE)||TAG(y)==0||TAG(y)==3||(TAG(y)==6&&y<HOLE))return false;return R.eq_d(x,y,0);}
__attribute__((unused)) static inline void at(const Ins*ip,V*r,Fr*fs,V*K){*(const Ins*volatile*)&R.cur->ip=ip;*(V*volatile*)&R.cur->r=r;*(Fr*volatile*)&R.cur->fs=fs;*(V*volatile*)&R.cur->K=K;}
__attribute__((unused,noinline,cold)) static V leave(const Ins*ip,V*r,Fr*fs,V*K){at(ip,r,fs,K);return GONE;}
#define LN_ABI 812468779u
#define GLOBSZ 64
#define GLOBV 8
static V fn0(V*,Fr*,V*,int);static V fn1(V*,Fr*,V*,int);static V fn2(V*,Fr*,V*,int);static V fn3(V*,Fr*,V*,int);static V fn4(V*,Fr*,V*,int);static V fn5(V*,Fr*,V*,int);static V fn6(V*,Fr*,V*,int);static V fn7(V*,Fr*,V*,int);static V fn8(V*,Fr*,V*,int);static V fn9(V*,Fr*,V*,int);static V fn10(V*,Fr*,V*,int);static V fn11(V*,Fr*,V*,int);static V fn12(V*,Fr*,V*,int);static V fn13(V*,Fr*,V*,int);static V fn14(V*,Fr*,V*,int);static V fn15(V*,Fr*,V*,int);static V fn16(V*,Fr*,V*,int);static V fn17(V*,Fr*,V*,int);static V fn18(V*,Fr*,V*,int);static V fn19(V*,Fr*,V*,int);static V fn20(V*,Fr*,V*,int);static V fn21(V*,Fr*,V*,int);static V fn22(V*,Fr*,V*,int);static V fn23(V*,Fr*,V*,int);static V fn24(V*,Fr*,V*,int);static V fn25(V*,Fr*,V*,int);static V fn26(V*,Fr*,V*,int);static V fn27(V*,Fr*,V*,int);static V fn28(V*,Fr*,V*,int);static V fn29(V*,Fr*,V*,int);static V fn30(V*,Fr*,V*,int);static V fn31(V*,Fr*,V*,int);static V fn32(V*,Fr*,V*,int);static V fn33(V*,Fr*,V*,int);static V fn34(V*,Fr*,V*,int);static V fn35(V*,Fr*,V*,int);
static char*fzlim;static __attribute__((unused,noinline)) i64 fzat(V*r,Fr*fs){long nf=(long)(R.fr_end-fs)-8,nr=((long)(R.stk_end-r)-701)/1,d=nf<nr?nf:nr;fzlim=*R.cstack-4000000;return d;}
static V fn0(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;
if(UN(e==0&&(r+612>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+612>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=GLOB(414);if(UN(v==HOLE)){return leave(code+1,r,fs,K);}inc(v);r[7]=v;}
r[8]=r[1];
{V f=GLOB(260);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+3,r,fs,K);fs->ip=code+4;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[6]=f;}else r[6]=0;V v=p->nat(r+6,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[6]=v;}else {{return leave(code+3,r,fs,K);}}}
r[4]=r[6];
{V f=GLOB(411);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==0&&p->nat)){at(code+5,r,fs,K);fs->ip=code+6;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[5]=f;}else r[5]=0;V v=p->nat==fn18?fn18(r+5,fs+1,p->k,0):p->nat(r+5,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[5]=v;}else {{return leave(code+5,r,fs,K);}}}
{return leave(code+6,r,fs,K);}
}
static V fn1(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;
if(UN(e==0&&(r+609>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+609>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
r[2]=((V*)(r[0]-2))[3+0];inc(r[2]);
r[3]=((V*)(r[0]-2))[3+1];inc(r[3]);
r[6]=((V*)(r[0]-2))[3+2];inc(r[6]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L1;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L2;}
{return leave(code+4,r,fs,K);}
L1:;{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[6]=i_6;return leave(code+4,r,fs,K);}i_4=x;}
r[5]=((V*)(r[0]-2))[3+3];inc(r[5]);
{r[4]=i_4;return leave(code+6,r,fs,K);}
L2:;f_4=f_6+1.0;
r[5]=((V*)(r[0]-2))[3+3];inc(r[5]);
{r[4]=R.flo(f_4);return leave(code+6,r,fs,K);}
}
static V fn2(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn3(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn4(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;i64 i_12;double f_12;V u_12;(void)i_12;(void)f_12;(void)u_12;i64 i_13;double f_13;V u_13;(void)i_13;(void)f_13;(void)u_13;i64 i_14;double f_14;V u_14;(void)i_14;(void)f_14;(void)u_14;i64 i_15;double f_15;V u_15;(void)i_15;(void)f_15;(void)u_15;i64 i_16;double f_16;V u_16;(void)i_16;(void)f_16;(void)u_16;i64 i_17;double f_17;V u_17;(void)i_17;(void)f_17;(void)u_17;i64 i_18;double f_18;V u_18;(void)i_18;(void)f_18;(void)u_18;i64 i_19;double f_19;V u_19;(void)i_19;(void)f_19;(void)u_19;i64 i_20;double f_20;V u_20;(void)i_20;(void)f_20;(void)u_20;i64 i_21;double f_21;V u_21;(void)i_21;(void)f_21;(void)u_21;i64 i_22;double f_22;V u_22;(void)i_22;(void)f_22;(void)u_22;i64 i_23;double f_23;V u_23;(void)i_23;(void)f_23;(void)u_23;
if(UN(e==0&&(r+624>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+624>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;case 7:if(UN(r+624>R.stk_end||fs+4>R.fr_end)){at(code+7,r,fs,K);R.err("stack overflow");}goto L1;case 16:if(UN(r+624>R.stk_end||fs+4>R.fr_end)){at(code+16,r,fs,K);R.err("stack overflow");}goto L2;default:__builtin_unreachable();}
L0:;
r[3]=R.vec(r+4,0);
r[5]=r[1];
at(code+3,r,fs,K);*R.top=r+24;*R.topf=fs;r[4]=R.ncall((void*)(K[0]-2),r+5,1);
{V v=r[4];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{at(code+4,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
r[7]=r[3];
{goto L3;}
L1:;
if(ISINT(r[6])){i_6=(i64)r[6];goto L4;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L5;}
{return leave(code+8,r,fs,K);}
L2:;
if(ISINT(r[13])){i_13=(i64)r[13];goto L6;}
if(ISFLO(r[13])){f_13=unflo(r[13]);goto L7;}
{return leave(code+17,r,fs,K);}
L3:;
t=i_6<i_5;if(!t){goto L8;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=i_5;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
r[14]=r[7];
{goto L9;}
L4:;if(ISINT(r[5])){i_5=(i64)r[5];goto L10;}
if(ISFLO(r[5])){f_5=unflo(r[5]);goto L11;}
{r[6]=i_6;return leave(code+8,r,fs,K);}
L5:;if(ISINT(r[5])){i_5=(i64)r[5];goto L12;}
if(ISFLO(r[5])){f_5=unflo(r[5]);goto L13;}
{r[6]=R.flo(f_6);return leave(code+8,r,fs,K);}
L6:;if(ISINT(r[12])){i_12=(i64)r[12];goto L14;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L15;}
{r[13]=i_13;return leave(code+17,r,fs,K);}
L7:;if(ISINT(r[12])){i_12=(i64)r[12];goto L16;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L17;}
{r[13]=R.flo(f_13);return leave(code+17,r,fs,K);}
L8:;dec(r[4]);


{V v=r[7];return v;}
L9:;
t=i_13<i_12;if(!t){goto L18;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[5]=i_5;r[8]=i_8;r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[8]=i_8;r[12]=i_12;r[13]=i_13;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[5]=i_5;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

r[18]=r[14];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L19;}
r[5]=i_5;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L9;}
L10:;t=i_6<i_5;if(!t){goto L8;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=i_5;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
r[14]=r[7];
{goto L9;}
L11:;{V x=((V)i_6),y=R.flo(f_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[5]=R.flo(f_5);r[6]=i_6;return leave(code+8,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L20;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=R.flo(f_5);r[6]=i_6;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[6]=i_6;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=0;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=0;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
r[14]=r[7];
{goto L21;}
L12:;{V x=R.flo(f_6),y=((V)i_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[5]=i_5;r[6]=R.flo(f_6);return leave(code+8,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L22;}

f_8=f_6+1.0;
{r[5]=i_5;r[6]=R.flo(f_6);r[8]=R.flo(f_8);return leave(code+10,r,fs,K);}
L13:;t=f_6<f_5;if(!t){goto L23;}

f_8=f_6+1.0;
{r[5]=R.flo(f_5);r[6]=R.flo(f_6);r[8]=R.flo(f_8);return leave(code+10,r,fs,K);}
L14:;t=i_13<i_12;if(!t){goto L24;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[12]=i_12;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

r[18]=r[14];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L25;}
r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L26;}
L15:;{V x=((V)i_13),y=R.flo(f_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[12]=R.flo(f_12);r[13]=i_13;return leave(code+17,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L27;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=R.flo(f_12);r[13]=i_13;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=0;r[13]=i_13;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[12]=0;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

r[18]=r[14];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L28;}
r[12]=0;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{r[12]=R.flo(f_12);r[13]=i_13;goto L2;}
L16:;{V x=R.flo(f_13),y=((V)i_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[12]=i_12;r[13]=R.flo(f_13);return leave(code+17,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L29;}

f_15=f_13+1.0;
{r[12]=i_12;r[13]=R.flo(f_13);r[15]=R.flo(f_15);return leave(code+19,r,fs,K);}
L17:;t=f_13<f_12;if(!t){r[12]=R.flo(f_12);r[13]=R.flo(f_13);goto L30;}

f_15=f_13+1.0;
{r[12]=R.flo(f_12);r[13]=R.flo(f_13);r[15]=R.flo(f_15);return leave(code+19,r,fs,K);}
L18:;dec(r[10]);
dec(r[11]);


r[9]=r[14];
i_6=i_8;
r[7]=r[9];
{goto L3;}
L19:;i_13=i_15;
{goto L31;}
L20:;dec(r[4]);


{V v=r[7];return v;}
L21:;
t=i_13<i_12;if(!t){r[5]=R.flo(f_5);r[8]=i_8;r[12]=i_12;r[13]=i_13;goto L30;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[5]=R.flo(f_5);r[8]=i_8;r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[8]=i_8;r[12]=i_12;r[13]=i_13;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[5]=0;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

r[18]=r[14];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L32;}
r[5]=0;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L21;}
L22:;dec(r[4]);


{V v=r[7];return v;}
L23:;dec(r[4]);


{V v=r[7];return v;}
L24:;dec(r[10]);
dec(r[11]);


r[9]=r[14];
r[6]=r[8];
r[7]=r[9];
{goto L1;}
L25:;i_13=i_15;
{goto L33;}
L26:;
t=i_13<i_12;if(!t){goto L24;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[12]=i_12;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

r[18]=r[14];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L25;}
r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L26;}
L27:;dec(r[10]);
dec(r[11]);


r[9]=r[14];
r[6]=r[8];
r[7]=r[9];
{goto L1;}
L28:;i_13=i_15;
{goto L34;}
L29:;dec(r[10]);
dec(r[11]);


r[9]=r[14];
r[6]=r[8];
r[7]=r[9];
{goto L1;}
L30:;dec(r[10]);
dec(r[11]);
dec(r[12]);
dec(r[13]);
r[9]=r[14];
r[6]=r[8];
r[7]=r[9];
{goto L1;}
L31:;
t=i_13<i_12;if(!t){goto L35;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[5]=i_5;r[8]=i_8;r[12]=i_12;r[13]=i_13;r[14]=u_14;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[8]=i_8;r[12]=i_12;r[13]=i_13;r[14]=u_14;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[5]=i_5;r[8]=i_8;r[12]=i_12;r[14]=u_14;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

u_18=u_14;
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L19;}
r[18]=u_18;r[5]=i_5;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L9;}
L32:;i_13=i_15;
{goto L36;}
L33:;
t=i_13<i_12;if(!t){goto L37;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;r[14]=u_14;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;r[14]=u_14;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[12]=i_12;r[14]=u_14;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

u_18=u_14;
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L25;}
r[18]=u_18;r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L26;}
L34:;
{V x=((V)i_13),y=R.flo(f_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[12]=R.flo(f_12);r[13]=i_13;r[14]=u_14;return leave(code+17,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L38;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=R.flo(f_12);r[13]=i_13;r[14]=u_14;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=0;r[13]=i_13;r[14]=u_14;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[12]=0;r[14]=u_14;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

u_18=u_14;
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L28;}
r[18]=u_18;r[12]=0;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{r[12]=R.flo(f_12);r[13]=i_13;goto L2;}
L35:;dec(r[10]);
dec(r[11]);


u_9=u_14;
i_6=i_8;
u_7=u_9;
{goto L39;}
L36:;
t=i_13<i_12;if(!t){goto L40;}

{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[5]=R.flo(f_5);r[8]=i_8;r[12]=i_12;r[13]=i_13;r[14]=u_14;return leave(code+18,r,fs,K);}i_15=x;}
{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[8]=i_8;r[12]=i_12;r[13]=i_13;r[14]=u_14;r[15]=i_15;at(code+19,r,fs,K);x=R.nthv(v,(V)(j*8));}r[17]=x;}
r[20]=r[10];inc(r[20]);
r[21]=r[17];
r[5]=0;r[8]=i_8;r[12]=i_12;r[14]=u_14;r[15]=i_15;at(code+22,r,fs,K);*R.top=r+24;*R.topf=fs;r[19]=R.ncall((void*)(K[2]-2),r+20,2);

u_18=u_14;
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L32;}
r[18]=u_18;r[5]=0;r[8]=i_8;r[12]=i_12;r[15]=i_15;at(code+25,r,fs,K);*R.top=r+24;*R.topf=fs;r[14]=R.ncall((void*)(K[3]-2),r+18,2);}
i_13=i_15;
{goto L21;}
L37:;dec(r[10]);
dec(r[11]);


u_9=u_14;
r[6]=r[8];
u_7=u_9;
{goto L41;}
L38:;dec(r[10]);
dec(r[11]);


u_9=u_14;
r[6]=r[8];
u_7=u_9;
{goto L41;}
L39:;
t=i_6<i_5;if(!t){goto L42;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;r[7]=u_7;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[7]=u_7;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=i_5;r[7]=u_7;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[7]=u_7;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
u_14=u_7;
{goto L31;}
L40:;dec(r[10]);
dec(r[11]);


u_9=u_14;
i_6=i_8;
u_7=u_9;
{goto L43;}
L41:;
if(ISINT(r[6])){i_6=(i64)r[6];goto L44;}
{r[7]=u_7;return leave(code+8,r,fs,K);}
L42:;dec(r[4]);


{V v=u_7;return v;}
L43:;
{V x=((V)i_6),y=R.flo(f_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[5]=R.flo(f_5);r[6]=i_6;r[7]=u_7;return leave(code+8,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L45;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=R.flo(f_5);r[6]=i_6;r[7]=u_7;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[6]=i_6;r[7]=u_7;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=0;r[7]=u_7;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=0;r[7]=u_7;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
u_14=u_7;
{goto L36;}
L44:;if(ISINT(r[5])){i_5=(i64)r[5];goto L46;}
{r[6]=i_6;r[7]=u_7;return leave(code+8,r,fs,K);}
L45:;dec(r[4]);


{V v=u_7;return v;}
L46:;t=i_6<i_5;if(!t){goto L42;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;r[7]=u_7;return leave(code+9,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[7]=u_7;r[8]=i_8;at(code+10,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=K[1];inc(v);r[12]=v;}
r[5]=i_5;r[7]=u_7;r[8]=i_8;at(code+12,r,fs,K);*R.top=r+24;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[7]=u_7;r[8]=i_8;at(code+13,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
u_14=u_7;
{goto L31;}
}
static V fn5(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
{return leave(code+3,r,fs,K);}
}
static V fn6(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
r[6]=r[1];
r[7]=r[2];
{V f=GLOB(369);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+3,r,fs,K);fs->ip=code+4;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[5]=f;}else r[5]=0;V v=p->nat(r+5,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[5]=v;}else {{return leave(code+3,r,fs,K);}}}
{return leave(code+4,r,fs,K);}
}
static V fn7(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;
if(UN(e==0&&(r+607>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+607>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=GLOB(407);if(UN(v==HOLE)){return leave(code+1,r,fs,K);}inc(v);r[3]=v;}
{V f=GLOB(416);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+2,r,fs,K);fs->ip=code+3;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[2]=f;}else r[2]=0;V v=p->nat==fn11?fn11(r+2,fs+1,p->k,0):p->nat(r+2,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[2]=v;}else {{return leave(code+2,r,fs,K);}}}
{return leave(code+3,r,fs,K);}
}
static V fn8(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;i64 i_12;double f_12;V u_12;(void)i_12;(void)f_12;(void)u_12;i64 i_13;double f_13;V u_13;(void)i_13;(void)f_13;(void)u_13;i64 i_14;double f_14;V u_14;(void)i_14;(void)f_14;(void)u_14;i64 i_15;double f_15;V u_15;(void)i_15;(void)f_15;(void)u_15;i64 i_16;double f_16;V u_16;(void)i_16;(void)f_16;(void)u_16;i64 i_17;double f_17;V u_17;(void)i_17;(void)f_17;(void)u_17;
if(UN(e==0&&(r+618>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+618>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;case 11:if(UN(r+618>R.stk_end||fs+4>R.fr_end)){at(code+11,r,fs,K);R.err("stack overflow");}goto L1;case 41:if(UN(r+618>R.stk_end||fs+4>R.fr_end)){at(code+41,r,fs,K);R.err("stack overflow");}goto L2;default:__builtin_unreachable();}
L0:;
r[2]=R.vec(r+3,0);
r[4]=r[2];inc(r[4]);
{V f=GLOB(171);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+3,r,fs,K);fs->ip=code+4;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[3]=f;}else r[3]=0;V v=p->nat(r+3,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[3]=v;}else {{return leave(code+3,r,fs,K);}}}
if(FALSY(r[3])){goto L3;}
if(UN(ISEXPR(r[3]))){return leave(code+4,r,fs,K);}dec(r[3]);
dec(r[2]);
{V v=GLOB(408);if(UN(v==HOLE)){return leave(code+6,r,fs,K);}inc(v);r[4]=v;}
at(code+7,r,fs,K);*R.top=r+18;*R.topf=fs;r[3]=R.ncall((void*)(K[0]-2),r+4,1);
{V v=r[3];if(ISVEC(v))i_4=(i64)((Obj*)(v-2))->n*8;else{at(code+8,r,fs,K);i_4=R.countv(v)*8;}}
i_5=0;
r[6]=R.vec(r+7,0);
{goto L4;}
L1:;
if(ISINT(r[5])){i_5=(i64)r[5];goto L5;}
if(ISFLO(r[5])){f_5=unflo(r[5]);goto L6;}
{return leave(code+12,r,fs,K);}
L2:;
if(ISINT(r[9])){i_9=(i64)r[9];goto L7;}
if(ISFLO(r[9])){f_9=unflo(r[9]);goto L8;}
{return leave(code+42,r,fs,K);}
L3:;i_3=8;
{V v=r[2];if(ISVEC(v))i_4=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;at(code+26,r,fs,K);i_4=R.countv(v)*8;}}
t=i_3==i_4;if(!t){goto L9;}

{V v=GLOB(415);if(UN(v==HOLE)){return leave(code+28,r,fs,K);}inc(v);r[4]=v;}
{V v=GLOB(408);if(UN(v==HOLE)){return leave(code+29,r,fs,K);}inc(v);r[5]=v;}
r[7]=r[2];
{V f=GLOB(168);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+31,r,fs,K);fs->ip=code+32;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[6]=f;}else r[6]=0;V v=p->nat(r+6,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[6]=v;}else {{return leave(code+31,r,fs,K);}}}
{return leave(code+32,r,fs,K);}
L4:;
t=i_5<i_4;if(!t){goto L10;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=i_4;r[5]=i_5;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=i_4;r[5]=i_5;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=i_4;r[5]=i_5;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=i_4;r[5]=i_5;return GONE;}r[11]=v;}else {{r[4]=i_4;r[5]=i_5;return leave(code+16,r,fs,K);}}}

r[10]=r[6];
{V v=r[10];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L11;}
r[4]=i_4;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L4;}
L5:;if(ISINT(r[4])){i_4=(i64)r[4];goto L12;}
if(ISFLO(r[4])){f_4=unflo(r[4]);goto L13;}
{r[5]=i_5;return leave(code+12,r,fs,K);}
L6:;if(ISINT(r[4])){i_4=(i64)r[4];goto L14;}
if(ISFLO(r[4])){f_4=unflo(r[4]);goto L15;}
{r[5]=R.flo(f_5);return leave(code+12,r,fs,K);}
L7:;if(ISINT(r[8])){i_8=(i64)r[8];goto L16;}
if(ISFLO(r[8])){f_8=unflo(r[8]);goto L17;}
{r[9]=i_9;return leave(code+42,r,fs,K);}
L8:;if(ISINT(r[8])){i_8=(i64)r[8];goto L18;}
if(ISFLO(r[8])){f_8=unflo(r[8]);goto L19;}
{r[9]=R.flo(f_9);return leave(code+42,r,fs,K);}
L9:;{V v=GLOB(415);if(UN(v==HOLE)){return leave(code+33,r,fs,K);}inc(v);r[4]=v;}
{V v=GLOB(408);if(UN(v==HOLE)){return leave(code+34,r,fs,K);}inc(v);r[7]=v;}
r[6]=R.vec(r+7,1);
r[8]=r[2];
at(code+37,r,fs,K);*R.top=r+18;*R.topf=fs;r[7]=R.ncall((void*)(K[0]-2),r+8,1);
{V v=r[7];if(ISVEC(v))i_8=(i64)((Obj*)(v-2))->n*8;else{at(code+38,r,fs,K);i_8=R.countv(v)*8;}}
i_9=0;
r[10]=r[6];
{goto L20;}
L10:;dec(r[3]);


{V v=r[6];return v;}
L11:;{goto L21;}
L12:;t=i_5<i_4;if(!t){goto L10;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=i_4;r[5]=i_5;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=i_4;r[5]=i_5;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=i_4;r[5]=i_5;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=i_4;r[5]=i_5;return GONE;}r[11]=v;}else {{r[4]=i_4;r[5]=i_5;return leave(code+16,r,fs,K);}}}

r[10]=r[6];
{V v=r[10];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L11;}
r[4]=i_4;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L4;}
L13:;{V x=((V)i_5),y=R.flo(f_4);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[4]=R.flo(f_4);r[5]=i_5;return leave(code+12,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L22;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=0;r[5]=i_5;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=R.flo(f_4);r[5]=i_5;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=0;r[5]=i_5;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=R.flo(f_4);r[5]=i_5;return GONE;}r[11]=v;}else {{r[4]=R.flo(f_4);r[5]=i_5;return leave(code+16,r,fs,K);}}}

r[10]=r[6];
{V v=r[10];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L23;}
r[4]=0;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L24;}
L14:;{V x=R.flo(f_5),y=((V)i_4);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[4]=i_4;r[5]=R.flo(f_5);return leave(code+12,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L25;}

{r[4]=i_4;r[5]=R.flo(f_5);return leave(code+13,r,fs,K);}
L15:;t=f_5<f_4;if(!t){goto L26;}

{r[4]=R.flo(f_4);r[5]=R.flo(f_5);return leave(code+13,r,fs,K);}
L16:;t=i_9<i_8;if(!t){goto L27;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;return leave(code+44,r,fs,K);}i_9=x;}

r[14]=r[10];
r[15]=r[11];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L28;}
r[8]=i_8;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L20;}
L17:;{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+42,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L29;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;return leave(code+44,r,fs,K);}i_9=x;}

r[14]=r[10];
r[15]=r[11];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L30;}
r[8]=0;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L31;}
L18:;{V x=R.flo(f_9),y=((V)i_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[8]=i_8;r[9]=R.flo(f_9);return leave(code+42,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L32;}

{r[8]=i_8;r[9]=R.flo(f_9);return leave(code+43,r,fs,K);}
L19:;t=f_9<f_8;if(!t){goto L33;}

{r[8]=R.flo(f_8);r[9]=R.flo(f_9);return leave(code+43,r,fs,K);}
L20:;
t=i_9<i_8;if(!t){goto L27;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;return leave(code+44,r,fs,K);}i_9=x;}

r[14]=r[10];
r[15]=r[11];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L28;}
r[8]=i_8;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L20;}
L21:;
t=i_5<i_4;if(!t){goto L34;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=i_4;r[5]=i_5;r[6]=u_6;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=i_4;r[5]=i_5;r[6]=u_6;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=i_4;r[5]=i_5;r[6]=u_6;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=i_4;r[5]=i_5;r[6]=u_6;return GONE;}r[11]=v;}else {{r[4]=i_4;r[5]=i_5;r[6]=u_6;return leave(code+16,r,fs,K);}}}

u_10=u_6;
{V v=u_10;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L11;}
r[10]=u_10;r[4]=i_4;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L4;}
L22:;dec(r[3]);


{V v=r[6];return v;}
L23:;{goto L35;}
L24:;
{V x=((V)i_5),y=R.flo(f_4);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[4]=R.flo(f_4);r[5]=i_5;return leave(code+12,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L22;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=0;r[5]=i_5;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=R.flo(f_4);r[5]=i_5;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=0;r[5]=i_5;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=R.flo(f_4);r[5]=i_5;return GONE;}r[11]=v;}else {{r[4]=R.flo(f_4);r[5]=i_5;return leave(code+16,r,fs,K);}}}

r[10]=r[6];
{V v=r[10];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L23;}
r[4]=0;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L24;}
L25:;dec(r[3]);


{V v=r[6];return v;}
L26:;dec(r[3]);


{V v=r[6];return v;}
L27:;dec(r[7]);


r[5]=r[10];
{goto L36;}
L28:;{goto L37;}
L29:;dec(r[7]);


r[5]=r[10];
{goto L36;}
L30:;{goto L38;}
L31:;
{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+42,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L29;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;return leave(code+44,r,fs,K);}i_9=x;}

r[14]=r[10];
r[15]=r[11];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L30;}
r[8]=0;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L31;}
L32:;dec(r[7]);


r[5]=r[10];
{goto L36;}
L33:;dec(r[7]);


r[5]=r[10];
{goto L36;}
L34:;dec(r[3]);


{V v=u_6;return v;}
L35:;
{V x=((V)i_5),y=R.flo(f_4);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[4]=R.flo(f_4);r[5]=i_5;r[6]=u_6;return leave(code+12,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L39;}

{V v=r[3],x;i64 j=(i64)((V)i_5)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[4]=0;r[5]=i_5;r[6]=u_6;at(code+13,r,fs,K);x=R.nthv(v,(V)(j*8));}r[7]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_5,8ll,&x))){r[4]=R.flo(f_4);r[5]=i_5;r[6]=u_6;return leave(code+14,r,fs,K);}i_5=x;}
r[12]=r[7];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[4]=0;r[5]=i_5;r[6]=u_6;at(code+16,r,fs,K);fs->ip=code+17;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[11]=f;}else r[11]=0;V v=p->nat==fn0?fn0(r+11,fs+1,p->k,0):p->nat(r+11,fs+1,p->k,0);if(UN(v==GONE)){r[4]=R.flo(f_4);r[5]=i_5;r[6]=u_6;return GONE;}r[11]=v;}else {{r[4]=R.flo(f_4);r[5]=i_5;r[6]=u_6;return leave(code+16,r,fs,K);}}}

u_10=u_6;
{V v=u_10;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[11];u_6=v;goto L23;}
r[10]=u_10;r[4]=0;r[5]=i_5;at(code+19,r,fs,K);*R.top=r+18;*R.topf=fs;r[6]=R.ncall((void*)(K[1]-2),r+10,2);}
{goto L24;}
L36:;{return leave(code+55,r,fs,K);}
L37:;
t=i_9<i_8;if(!t){goto L40;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;r[10]=u_10;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;r[10]=u_10;return leave(code+44,r,fs,K);}i_9=x;}

u_14=u_10;
r[15]=r[11];
{V v=u_14;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L28;}
r[14]=u_14;r[8]=i_8;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L20;}
L38:;
{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return leave(code+42,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L41;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;r[10]=u_10;at(code+43,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return leave(code+44,r,fs,K);}i_9=x;}

u_14=u_10;
r[15]=r[11];
{V v=u_14;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L30;}
r[14]=u_14;r[8]=0;r[9]=i_9;at(code+48,r,fs,K);*R.top=r+18;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L31;}
L39:;dec(r[3]);


{V v=u_6;return v;}
L40:;dec(r[7]);


u_5=u_10;
{goto L42;}
L41:;dec(r[7]);


u_5=u_10;
{goto L42;}
L42:;r[5]=u_5;{return leave(code+55,r,fs,K);}
}
static V fn9(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn10(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;
if(UN(e==0&&(r+610>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+610>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
r[4]=R.vec(r+7,0);
i_5=0;
r[6]=r[1];
{r[5]=i_5;return leave(code+5,r,fs,K);}
}
static V fn11(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;i64 i_12;double f_12;V u_12;(void)i_12;(void)f_12;(void)u_12;i64 i_13;double f_13;V u_13;(void)i_13;(void)f_13;(void)u_13;i64 i_14;double f_14;V u_14;(void)i_14;(void)f_14;(void)u_14;i64 i_15;double f_15;V u_15;(void)i_15;(void)f_15;(void)u_15;i64 i_16;double f_16;V u_16;(void)i_16;(void)f_16;(void)u_16;i64 i_17;double f_17;V u_17;(void)i_17;(void)f_17;(void)u_17;i64 i_18;double f_18;V u_18;(void)i_18;(void)f_18;(void)u_18;i64 i_19;double f_19;V u_19;(void)i_19;(void)f_19;(void)u_19;i64 i_20;double f_20;V u_20;(void)i_20;(void)f_20;(void)u_20;i64 i_21;double f_21;V u_21;(void)i_21;(void)f_21;(void)u_21;
if(UN(e==0&&(r+622>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+622>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;case 12:if(UN(r+622>R.stk_end||fs+4>R.fr_end)){at(code+12,r,fs,K);R.err("stack overflow");}goto L1;case 46:if(UN(r+622>R.stk_end||fs+4>R.fr_end)){at(code+46,r,fs,K);R.err("stack overflow");}goto L2;case 66:if(UN(r+622>R.stk_end||fs+4>R.fr_end)){at(code+66,r,fs,K);R.err("stack overflow");}goto L3;default:__builtin_unreachable();}
L0:;
i_3=0;
r[6]=R.vec(r+7,0);
r[8]=r[6];inc(r[8]);
{V f=GLOB(171);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[3]=i_3;at(code+4,r,fs,K);fs->ip=code+5;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[7]=f;}else r[7]=0;V v=p->nat(r+7,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;return GONE;}r[7]=v;}else {{r[3]=i_3;return leave(code+4,r,fs,K);}}}
if(FALSY(r[7])){goto L4;}
if(UN(ISEXPR(r[7]))){r[3]=i_3;return leave(code+5,r,fs,K);}dec(r[7]);
dec(r[6]);
r[8]=r[1];
r[3]=i_3;at(code+8,r,fs,K);*R.top=r+22;*R.topf=fs;r[7]=R.ncall((void*)(K[0]-2),r+8,1);
{V v=r[7];if(ISVEC(v))i_8=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;at(code+9,r,fs,K);i_8=R.countv(v)*8;}}
i_9=0;
r[10]=R.vec(r+11,0);
{goto L5;}
L1:;
if(ISINT(r[9])){i_9=(i64)r[9];goto L6;}
if(ISFLO(r[9])){f_9=unflo(r[9]);goto L7;}
{return leave(code+13,r,fs,K);}
L2:;
if(ISINT(r[13])){i_13=(i64)r[13];goto L8;}
if(ISFLO(r[13])){f_13=unflo(r[13]);goto L9;}
{return leave(code+47,r,fs,K);}
L3:;
if(ISINT(r[6])){i_6=(i64)r[6];goto L10;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L11;}
{return leave(code+67,r,fs,K);}
L4:;i_7=8;
{V v=r[6];if(ISVEC(v))i_8=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;r[7]=i_7;at(code+29,r,fs,K);i_8=R.countv(v)*8;}}
t=i_7==i_8;if(!t){goto L12;}

{V v=GLOB(415);if(UN(v==HOLE)){r[3]=i_3;return leave(code+31,r,fs,K);}inc(v);r[8]=v;}
r[11]=r[6];
{V f=GLOB(168);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[3]=i_3;at(code+33,r,fs,K);fs->ip=code+34;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[10]=f;}else r[10]=0;V v=p->nat(r+10,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;return GONE;}r[10]=v;}else {{r[3]=i_3;return leave(code+33,r,fs,K);}}}
r[9]=r[1];
{V f=GLOB(181);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==3&&p->nat)){r[3]=i_3;at(code+35,r,fs,K);fs->ip=code+36;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[7]=f;}else r[7]=0;V v=p->nat(r+7,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;return GONE;}r[7]=v;}else {{r[3]=i_3;return leave(code+35,r,fs,K);}}}
r[5]=r[7];
{goto L13;}
L5:;
t=i_9<i_8;if(!t){goto L14;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[3]=i_3;r[8]=i_8;r[9]=i_9;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[3]=i_3;r[8]=i_8;r[9]=i_9;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[3]=i_3;r[8]=i_8;r[9]=i_9;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;r[8]=i_8;r[9]=i_9;return GONE;}r[15]=v;}else {{r[3]=i_3;r[8]=i_8;r[9]=i_9;return leave(code+17,r,fs,K);}}}

r[14]=r[10];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L15;}
r[3]=i_3;r[8]=i_8;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L5;}
L6:;if(ISINT(r[8])){i_8=(i64)r[8];goto L16;}
if(ISFLO(r[8])){f_8=unflo(r[8]);goto L17;}
{r[9]=i_9;return leave(code+13,r,fs,K);}
L7:;if(ISINT(r[8])){i_8=(i64)r[8];goto L18;}
if(ISFLO(r[8])){f_8=unflo(r[8]);goto L19;}
{r[9]=R.flo(f_9);return leave(code+13,r,fs,K);}
L8:;if(ISINT(r[12])){i_12=(i64)r[12];goto L20;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L21;}
{r[13]=i_13;return leave(code+47,r,fs,K);}
L9:;if(ISINT(r[12])){i_12=(i64)r[12];goto L22;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L23;}
{r[13]=R.flo(f_13);return leave(code+47,r,fs,K);}
L10:;if(ISINT(r[5])){i_5=(i64)r[5];goto L24;}
if(ISFLO(r[5])){f_5=unflo(r[5]);goto L25;}
{r[6]=i_6;return leave(code+67,r,fs,K);}
L11:;if(ISINT(r[5])){i_5=(i64)r[5];goto L26;}
if(ISFLO(r[5])){f_5=unflo(r[5]);goto L27;}
{r[6]=R.flo(f_6);return leave(code+67,r,fs,K);}
L12:;{V v=GLOB(415);if(UN(v==HOLE)){r[3]=i_3;return leave(code+38,r,fs,K);}inc(v);r[8]=v;}
r[11]=r[1];
r[10]=R.vec(r+11,1);
r[12]=r[6];
r[3]=i_3;at(code+42,r,fs,K);*R.top=r+22;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,1);
{V v=r[11];if(ISVEC(v))i_12=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;at(code+43,r,fs,K);i_12=R.countv(v)*8;}}
i_13=0;
r[14]=r[10];
{goto L28;}
L13:;r[3]=i_3;at(code+62,r,fs,K);*R.top=r+22;*R.topf=fs;r[4]=R.ncall((void*)(K[0]-2),r+5,1);
{V v=r[4];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;at(code+63,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
i_7=i_3;
{goto L29;}
L14:;dec(r[7]);


r[5]=r[10];
{goto L30;}
L15:;{goto L31;}
L16:;t=i_9<i_8;if(!t){goto L32;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=i_8;r[9]=i_9;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=i_8;r[9]=i_9;return GONE;}r[15]=v;}else {{r[8]=i_8;r[9]=i_9;return leave(code+17,r,fs,K);}}}

r[14]=r[10];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L33;}
r[8]=i_8;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L34;}
L17:;{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+13,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L35;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=0;r[9]=i_9;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=R.flo(f_8);r[9]=i_9;return GONE;}r[15]=v;}else {{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+17,r,fs,K);}}}

r[14]=r[10];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L36;}
r[8]=0;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L37;}
L18:;{V x=R.flo(f_9),y=((V)i_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[8]=i_8;r[9]=R.flo(f_9);return leave(code+13,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L38;}

{r[8]=i_8;r[9]=R.flo(f_9);return leave(code+14,r,fs,K);}
L19:;t=f_9<f_8;if(!t){r[8]=R.flo(f_8);r[9]=R.flo(f_9);goto L39;}

{r[8]=R.flo(f_8);r[9]=R.flo(f_9);return leave(code+14,r,fs,K);}
L20:;t=i_13<i_12;if(!t){goto L40;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;return leave(code+49,r,fs,K);}i_13=x;}

r[18]=r[14];
r[19]=r[15];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L41;}
r[12]=i_12;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L42;}
L21:;{V x=((V)i_13),y=R.flo(f_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[12]=R.flo(f_12);r[13]=i_13;return leave(code+47,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L43;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=0;r[13]=i_13;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=R.flo(f_12);r[13]=i_13;return leave(code+49,r,fs,K);}i_13=x;}

r[18]=r[14];
r[19]=r[15];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L44;}
r[12]=0;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L45;}
L22:;{V x=R.flo(f_13),y=((V)i_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[12]=i_12;r[13]=R.flo(f_13);return leave(code+47,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L46;}

{r[12]=i_12;r[13]=R.flo(f_13);return leave(code+48,r,fs,K);}
L23:;t=f_13<f_12;if(!t){goto L47;}

{r[12]=R.flo(f_12);r[13]=R.flo(f_13);return leave(code+48,r,fs,K);}
L24:;t=i_6<i_5;if(!t){goto L48;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;return leave(code+68,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[8]=i_8;at(code+69,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=r[10];if(ISVEC(v))i_11=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[8]=i_8;at(code+70,r,fs,K);i_11=R.countv(v)*8;}dec(v);}
if(ISINT(r[7])){i_7=(i64)r[7];goto L49;}
{r[5]=i_5;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}
L25:;{V x=((V)i_6),y=R.flo(f_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[5]=R.flo(f_5);r[6]=i_6;return leave(code+67,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L50;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=R.flo(f_5);r[6]=i_6;return leave(code+68,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[6]=i_6;r[8]=i_8;at(code+69,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=r[10];if(ISVEC(v))i_11=(i64)((Obj*)(v-2))->n*8;else{r[5]=0;r[8]=i_8;at(code+70,r,fs,K);i_11=R.countv(v)*8;}dec(v);}
if(ISINT(r[7])){i_7=(i64)r[7];goto L51;}
{r[5]=R.flo(f_5);r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}
L26:;{V x=R.flo(f_6),y=((V)i_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[5]=i_5;r[6]=R.flo(f_6);return leave(code+67,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L52;}

f_8=f_6+1.0;
{r[5]=i_5;r[6]=R.flo(f_6);r[8]=R.flo(f_8);return leave(code+69,r,fs,K);}
L27:;t=f_6<f_5;if(!t){goto L53;}

f_8=f_6+1.0;
{r[5]=R.flo(f_5);r[6]=R.flo(f_6);r[8]=R.flo(f_8);return leave(code+69,r,fs,K);}
L28:;
t=i_13<i_12;if(!t){r[3]=i_3;r[12]=i_12;r[13]=i_13;goto L54;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[3]=i_3;r[12]=i_12;r[13]=i_13;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[3]=i_3;r[12]=i_12;r[13]=i_13;return leave(code+49,r,fs,K);}i_13=x;}

r[18]=r[14];
r[19]=r[15];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L55;}
r[3]=i_3;r[12]=i_12;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L28;}
L29:;
t=i_6<i_5;if(!t){r[5]=i_5;r[6]=i_6;r[7]=i_7;goto L56;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;r[7]=i_7;return leave(code+68,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[7]=i_7;r[8]=i_8;at(code+69,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=r[10];if(ISVEC(v))i_11=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[7]=i_7;r[8]=i_8;at(code+70,r,fs,K);i_11=R.countv(v)*8;}dec(v);}
{i64 x;if(UN(__builtin_add_overflow(i_7,i_11,&x))){r[5]=i_5;r[7]=i_7;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}i_7=x;}
i_6=i_8;
{goto L29;}
L30:;{goto L13;}
L31:;
t=i_9<i_8;if(!t){goto L57;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[3]=i_3;r[8]=i_8;r[9]=i_9;r[10]=u_10;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[3]=i_3;r[8]=i_8;r[9]=i_9;r[10]=u_10;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[3]=i_3;r[8]=i_8;r[9]=i_9;r[10]=u_10;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;r[8]=i_8;r[9]=i_9;r[10]=u_10;return GONE;}r[15]=v;}else {{r[3]=i_3;r[8]=i_8;r[9]=i_9;r[10]=u_10;return leave(code+17,r,fs,K);}}}

u_14=u_10;
{V v=u_14;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L15;}
r[14]=u_14;r[3]=i_3;r[8]=i_8;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L5;}
L32:;dec(r[7]);


r[5]=r[10];
{goto L58;}
L33:;{goto L59;}
L34:;
t=i_9<i_8;if(!t){goto L32;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=i_8;r[9]=i_9;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=i_8;r[9]=i_9;return GONE;}r[15]=v;}else {{r[8]=i_8;r[9]=i_9;return leave(code+17,r,fs,K);}}}

r[14]=r[10];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L33;}
r[8]=i_8;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L34;}
L35:;dec(r[7]);


r[5]=r[10];
{goto L58;}
L36:;{goto L60;}
L37:;
{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+13,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L35;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=0;r[9]=i_9;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=R.flo(f_8);r[9]=i_9;return GONE;}r[15]=v;}else {{r[8]=R.flo(f_8);r[9]=i_9;return leave(code+17,r,fs,K);}}}

r[14]=r[10];
{V v=r[14];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L36;}
r[8]=0;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L37;}
L38:;dec(r[7]);


r[5]=r[10];
{goto L58;}
L39:;dec(r[7]);
dec(r[8]);
dec(r[9]);
r[5]=r[10];
{goto L58;}
L40:;dec(r[11]);


r[9]=r[14];
{goto L61;}
L41:;{goto L62;}
L42:;
t=i_13<i_12;if(!t){goto L40;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;return leave(code+49,r,fs,K);}i_13=x;}

r[18]=r[14];
r[19]=r[15];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L41;}
r[12]=i_12;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L42;}
L43:;dec(r[11]);


r[9]=r[14];
{goto L61;}
L44:;{goto L63;}
L45:;
{V x=((V)i_13),y=R.flo(f_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[12]=R.flo(f_12);r[13]=i_13;return leave(code+47,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L43;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=0;r[13]=i_13;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=R.flo(f_12);r[13]=i_13;return leave(code+49,r,fs,K);}i_13=x;}

r[18]=r[14];
r[19]=r[15];
{V v=r[18];if(LIKELY(ISVEC(v)&&OB(v)->rc==1&&OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L44;}
r[12]=0;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L45;}
L46:;dec(r[11]);


r[9]=r[14];
{goto L61;}
L47:;dec(r[11]);


r[9]=r[14];
{goto L61;}
L48:;dec(r[4]);


{V v=r[7];return v;}
L49:;{i64 x;if(UN(__builtin_add_overflow(i_7,i_11,&x))){r[5]=i_5;r[7]=i_7;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}i_7=x;}
i_6=i_8;
{goto L29;}
L50:;dec(r[4]);


{V v=r[7];return v;}
L51:;{i64 x;if(UN(__builtin_add_overflow(i_7,i_11,&x))){r[5]=R.flo(f_5);r[7]=i_7;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}i_7=x;}
i_6=i_8;
{goto L64;}
L52:;dec(r[4]);


{V v=r[7];return v;}
L53:;dec(r[4]);


{V v=r[7];return v;}
L54:;dec(r[11]);
dec(r[12]);
dec(r[13]);
r[9]=r[14];
{goto L61;}
L55:;{goto L65;}
L56:;dec(r[4]);
dec(r[5]);
dec(r[6]);
{V v=r[7];return v;}
L57:;dec(r[7]);


u_5=u_10;
{goto L66;}
L58:;{goto L67;}
L59:;
t=i_9<i_8;if(!t){goto L68;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=i_8;r[9]=i_9;r[10]=u_10;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=i_8;r[9]=i_9;r[10]=u_10;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=i_8;r[9]=i_9;r[10]=u_10;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=i_8;r[9]=i_9;r[10]=u_10;return GONE;}r[15]=v;}else {{r[8]=i_8;r[9]=i_9;r[10]=u_10;return leave(code+17,r,fs,K);}}}

u_14=u_10;
{V v=u_14;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L33;}
r[14]=u_14;r[8]=i_8;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L34;}
L60:;
{V x=((V)i_9),y=R.flo(f_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return leave(code+13,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L69;}

{V v=r[7],x;i64 j=(i64)((V)i_9)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[8]=0;r[9]=i_9;r[10]=u_10;at(code+14,r,fs,K);x=R.nthv(v,(V)(j*8));}r[11]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_9,8ll,&x))){r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return leave(code+15,r,fs,K);}i_9=x;}
r[16]=r[11];
{V f=GLOB(415);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[8]=0;r[9]=i_9;r[10]=u_10;at(code+17,r,fs,K);fs->ip=code+18;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[15]=f;}else r[15]=0;V v=p->nat==fn0?fn0(r+15,fs+1,p->k,0):p->nat(r+15,fs+1,p->k,0);if(UN(v==GONE)){r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return GONE;}r[15]=v;}else {{r[8]=R.flo(f_8);r[9]=i_9;r[10]=u_10;return leave(code+17,r,fs,K);}}}

u_14=u_10;
{V v=u_14;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[15];u_10=v;goto L36;}
r[14]=u_14;r[8]=0;r[9]=i_9;at(code+20,r,fs,K);*R.top=r+22;*R.topf=fs;r[10]=R.ncall((void*)(K[1]-2),r+14,2);}
{goto L37;}
L61:;{V f=GLOB(182);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+60,r,fs,K);fs->ip=code+61;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[7]=f;}else r[7]=0;V v=p->nat(r+7,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[7]=v;}else {{return leave(code+60,r,fs,K);}}}
r[5]=r[7];
{goto L67;}
L62:;
t=i_13<i_12;if(!t){goto L70;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=i_12;r[13]=i_13;r[14]=u_14;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=i_12;r[13]=i_13;r[14]=u_14;return leave(code+49,r,fs,K);}i_13=x;}

u_18=u_14;
r[19]=r[15];
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L41;}
r[18]=u_18;r[12]=i_12;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L42;}
L63:;
{V x=((V)i_13),y=R.flo(f_12);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[12]=R.flo(f_12);r[13]=i_13;r[14]=u_14;return leave(code+47,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){goto L71;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[12]=0;r[13]=i_13;r[14]=u_14;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[12]=R.flo(f_12);r[13]=i_13;r[14]=u_14;return leave(code+49,r,fs,K);}i_13=x;}

u_18=u_14;
r[19]=r[15];
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L44;}
r[18]=u_18;r[12]=0;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L45;}
L64:;
{V x=((V)i_6),y=R.flo(f_5);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&0)dec(x);if(ISPTR(y)&&1)dec(y);{r[5]=R.flo(f_5);r[6]=i_6;r[7]=i_7;return leave(code+67,r,fs,K);}}else t=R.lt_d(x,y,2);}if(!t){r[5]=R.flo(f_5);r[6]=i_6;r[7]=i_7;goto L56;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=R.flo(f_5);r[6]=i_6;r[7]=i_7;return leave(code+68,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=0;r[6]=i_6;r[7]=i_7;r[8]=i_8;at(code+69,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=r[10];if(ISVEC(v))i_11=(i64)((Obj*)(v-2))->n*8;else{r[5]=0;r[7]=i_7;r[8]=i_8;at(code+70,r,fs,K);i_11=R.countv(v)*8;}dec(v);}
{i64 x;if(UN(__builtin_add_overflow(i_7,i_11,&x))){r[5]=R.flo(f_5);r[7]=i_7;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}i_7=x;}
i_6=i_8;
{goto L64;}
L65:;
t=i_13<i_12;if(!t){goto L72;}

{V v=r[11],x;i64 j=(i64)((V)i_13)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[3]=i_3;r[12]=i_12;r[13]=i_13;r[14]=u_14;at(code+48,r,fs,K);x=R.nthv(v,(V)(j*8));}r[15]=x;}
{i64 x;if(UN(__builtin_add_overflow(i_13,8ll,&x))){r[3]=i_3;r[12]=i_12;r[13]=i_13;r[14]=u_14;return leave(code+49,r,fs,K);}i_13=x;}

u_18=u_14;
r[19]=r[15];
{V v=u_18;if(LIKELY(OB(v)->n<OB(v)->cap)){((V*)(OB(v)+1))[OB(v)->n++]=r[19];u_14=v;goto L55;}
r[18]=u_18;r[3]=i_3;r[12]=i_12;r[13]=i_13;at(code+53,r,fs,K);*R.top=r+22;*R.topf=fs;r[14]=R.ncall((void*)(K[1]-2),r+18,2);}
{goto L28;}
L66:;{goto L73;}
L67:;at(code+62,r,fs,K);*R.top=r+22;*R.topf=fs;r[4]=R.ncall((void*)(K[0]-2),r+5,1);
{V v=r[4];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{at(code+63,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
r[7]=r[3];
{goto L74;}
L68:;dec(r[7]);


u_5=u_10;
{goto L75;}
L69:;dec(r[7]);


u_5=u_10;
{goto L75;}
L70:;dec(r[11]);


u_9=u_14;
{goto L76;}
L71:;dec(r[11]);


u_9=u_14;
{goto L76;}
L72:;dec(r[11]);


u_9=u_14;
{goto L77;}
L73:;r[5]=u_5;r[3]=i_3;at(code+62,r,fs,K);*R.top=r+22;*R.topf=fs;r[4]=R.ncall((void*)(K[0]-2),r+5,1);
{V v=r[4];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{r[3]=i_3;at(code+63,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
i_7=i_3;
{goto L29;}
L74:;
t=i_6<i_5;if(!t){goto L48;}

{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[5]=i_5;r[6]=i_6;return leave(code+68,r,fs,K);}i_8=x;}
{V v=r[4],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[5]=i_5;r[6]=i_6;r[8]=i_8;at(code+69,r,fs,K);x=R.nthv(v,(V)(j*8));}r[10]=x;}
{V v=r[10];if(ISVEC(v))i_11=(i64)((Obj*)(v-2))->n*8;else{r[5]=i_5;r[8]=i_8;at(code+70,r,fs,K);i_11=R.countv(v)*8;}dec(v);}
if(ISINT(r[7])){i_7=(i64)r[7];goto L49;}
{r[5]=i_5;r[8]=i_8;r[11]=i_11;return leave(code+71,r,fs,K);}
L75:;{goto L78;}
L76:;r[9]=u_9;{V f=GLOB(182);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+60,r,fs,K);fs->ip=code+61;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[7]=f;}else r[7]=0;V v=p->nat(r+7,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[7]=v;}else {{return leave(code+60,r,fs,K);}}}
r[5]=r[7];
{goto L67;}
L77:;r[9]=u_9;{V f=GLOB(182);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){r[3]=i_3;at(code+60,r,fs,K);fs->ip=code+61;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[7]=f;}else r[7]=0;V v=p->nat(r+7,fs+1,p->k,0);if(UN(v==GONE)){r[3]=i_3;return GONE;}r[7]=v;}else {{r[3]=i_3;return leave(code+60,r,fs,K);}}}
r[5]=r[7];
{goto L13;}
L78:;r[5]=u_5;at(code+62,r,fs,K);*R.top=r+22;*R.topf=fs;r[4]=R.ncall((void*)(K[0]-2),r+5,1);
{V v=r[4];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{at(code+63,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
r[7]=r[3];
{goto L74;}
}
static V fn12(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn13(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;
if(UN(e==0&&(r+607>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+607>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V f=GLOB(269);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+2,r,fs,K);fs->ip=code+3;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[2]=f;}else r[2]=0;V v=p->nat(r+2,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[2]=v;}else {{return leave(code+2,r,fs,K);}}}
{return leave(code+3,r,fs,K);}
}
static V fn14(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
{return leave(code+3,r,fs,K);}
}
static V fn15(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;i64 i_12;double f_12;V u_12;(void)i_12;(void)f_12;(void)u_12;i64 i_13;double f_13;V u_13;(void)i_13;(void)f_13;(void)u_13;i64 i_14;double f_14;V u_14;(void)i_14;(void)f_14;(void)u_14;i64 i_15;double f_15;V u_15;(void)i_15;(void)f_15;(void)u_15;i64 i_16;double f_16;V u_16;(void)i_16;(void)f_16;(void)u_16;
if(UN(e==0&&(r+617>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+617>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;case 4:if(UN(r+617>R.stk_end||fs+4>R.fr_end)){at(code+4,r,fs,K);R.err("stack overflow");}goto L1;default:__builtin_unreachable();}
L0:;
r[5]=r[1];
r[6]=r[2];
r[7]=r[3];
{goto L1;}
L1:;
{V v=r[5];if(ISVEC(v))i_8=(i64)((Obj*)(v-2))->n*8;else{at(code+5,r,fs,K);i_8=R.countv(v)*8;}}
if(ISINT(r[6])){i_6=(i64)r[6];goto L2;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L3;}
{r[8]=i_8;return leave(code+6,r,fs,K);}
L2:;t=i_6<i_8;if(!t){goto L4;}

{V v=r[5],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[6]=i_6;at(code+7,r,fs,K);x=R.nthv(v,(V)(j*8));}r[8]=x;}
{V v=K[1];inc(v);r[11]=v;}
r[12]=r[5];
i_13=i_6;
r[14]=r[7];
r[13]=i_13;r[10]=R.clos((void*)K[0],r+11,4);
{V f=GLOB(364);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+13,r,fs,K);fs->ip=code+14;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[9]=f;}else r[9]=0;V v=p->nat(r+9,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[9]=v;}else {{return leave(code+13,r,fs,K);}}}
r[4]=R.vec(r+8,2);
{V v=r[4];return v;}
L3:;{V x=R.flo(f_6),y=((V)i_8);if(!((x|y)&7))t=(i64)x<(i64)y;else if(!(ISNUM(x)&&ISNUM(y))){t=0;if(ISPTR(x)&&1)dec(x);if(ISPTR(y)&&0)dec(y);{r[6]=R.flo(f_6);r[8]=i_8;return leave(code+6,r,fs,K);}}else t=R.lt_d(x,y,1);}if(!t){goto L5;}

{r[6]=R.flo(f_6);return leave(code+7,r,fs,K);}
L4:;dec(r[5]);

r[9]=r[7];inc(r[9]);
{V f=GLOB(172);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+19,r,fs,K);fs->ip=code+20;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+19,r,fs,K);}}}
if(FALSY(r[8])){goto L6;}
if(UN(ISEXPR(r[8]))){return leave(code+20,r,fs,K);}dec(r[8]);
dec(r[7]);
u_4=(V)(i64)6;
{V v=u_4;return v;}
L5:;dec(r[5]);

r[9]=r[7];inc(r[9]);
{V f=GLOB(172);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+19,r,fs,K);fs->ip=code+20;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+19,r,fs,K);}}}
if(FALSY(r[8])){goto L6;}
if(UN(ISEXPR(r[8]))){return leave(code+20,r,fs,K);}dec(r[8]);
dec(r[7]);
u_4=(V)(i64)6;
{V v=u_4;return v;}
L6:;u_8=(V)(i64)2883;
r[8]=u_8;if(FALSY(r[8])){goto L7;}
if(UN(ISEXPR(r[8]))){return leave(code+25,r,fs,K);}dec(r[8]);
{V v=r[7],x;if(ISVEC(v)&&0ull<((Obj*)(v-2))->n){x=((V*)(v-2))[2+0];inc(x);}else{at(code+26,r,fs,K);x=R.nthv(v,(V)(0ll*8));}r[5]=x;}
i_6=0;
r[11]=r[7];
{V f=GLOB(367);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){r[6]=i_6;at(code+29,r,fs,K);fs->ip=code+30;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[10]=f;}else r[10]=0;V v=p->nat(r+10,fs+1,p->k,0);if(UN(v==GONE)){r[6]=i_6;return GONE;}r[10]=v;}else {{r[6]=i_6;return leave(code+29,r,fs,K);}}}
r[7]=r[10];
{goto L8;}
L7:;dec(r[7]);
u_4=(V)(i64)6;
{V v=u_4;return v;}
L8:;
{V v=r[5];if(ISVEC(v))i_8=(i64)((Obj*)(v-2))->n*8;else{r[6]=i_6;at(code+5,r,fs,K);i_8=R.countv(v)*8;}}
t=i_6<i_8;if(!t){goto L4;}

{V v=r[5],x;i64 j=(i64)((V)i_6)>>3;if(ISVEC(v)&&(u64)j<((Obj*)(v-2))->n){x=((V*)(v-2))[2+j];inc(x);}else{r[6]=i_6;at(code+7,r,fs,K);x=R.nthv(v,(V)(j*8));}r[8]=x;}
{V v=K[1];inc(v);r[11]=v;}
r[12]=r[5];
i_13=i_6;
r[14]=r[7];
r[13]=i_13;r[10]=R.clos((void*)K[0],r+11,4);
{V f=GLOB(364);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+13,r,fs,K);fs->ip=code+14;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[9]=f;}else r[9]=0;V v=p->nat(r+9,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[9]=v;}else {{return leave(code+13,r,fs,K);}}}
r[4]=R.vec(r+8,2);
{V v=r[4];return v;}
}
static V fn16(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
u_6=(V)(i64)22;
u_7=(V)(i64)6;
r[5]=u_5;r[6]=u_6;r[7]=u_7;{return leave(code+6,r,fs,K);}
}
static V fn17(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
{return leave(code+3,r,fs,K);}
}
static V fn18(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V f=GLOB(409);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==0&&p->nat)){at(code+1,r,fs,K);fs->ip=code+2;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[4]=f;}else r[4]=0;V v=p->nat==fn22?fn22(r+4,fs+1,p->k,0):p->nat(r+4,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[4]=v;}else {{return leave(code+1,r,fs,K);}}}
{V f=GLOB(410);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+2,r,fs,K);fs->ip=code+3;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[3]=f;}else r[3]=0;V v=p->nat==fn10?fn10(r+3,fs+1,p->k,0):p->nat(r+3,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[3]=v;}else {{return leave(code+2,r,fs,K);}}}
{return leave(code+3,r,fs,K);}
}
static V fn19(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
{return leave(code+3,r,fs,K);}
}
static V fn20(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn21(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
i_6=128;
u_7=(V)(i64)6;
r[5]=u_5;r[7]=u_7;{r[6]=i_6;return leave(code+6,r,fs,K);}
}
static V fn22(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[5]=v;}
r[4]=R.vec(r+5,1);
{return leave(code+4,r,fs,K);}
}
static V fn23(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V x=r[1],y=r[2];if(UN(ISEXPR(x)||ISEXPR(y))){{return leave(code+1,r,fs,K);}}t=same(x,y);dec(y);}r[4]=BOOL(t);
r[5]=r[4];inc(r[5]);
if(FALSY(r[5])){goto L1;}
if(UN(ISEXPR(r[5]))){return leave(code+3,r,fs,K);}dec(r[5]);
dec(r[1]);
{V v=r[4];return v;}
L1:;dec(r[4]);
{V v=K[0];inc(v);r[5]=v;}
{V x=r[1],y=r[5];if(UN(ISEXPR(x)||ISEXPR(y))){{return leave(code+8,r,fs,K);}}t=same(x,y);dec(x);dec(y);}r[3]=BOOL(t);
{V v=r[3];return v;}
}
static V fn24(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;
if(UN(e==0&&(r+606>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+606>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
i_2=40;
i_3=24;
{i64 x=i_2>>3,y=i_3>>3;if(UN(!y||y==-1)){r[2]=i_2;r[3]=i_3;return leave(code+3,r,fs,K);}i_1=({i64 m=x%y;(m&&(m<0)!=(y<0)?m+y:m)*8;});}
return (V)i_1;
}
static V fn25(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
{V v=K[2];inc(v);r[6]=v;}
u_7=(V)(i64)6;
r[5]=u_5;r[7]=u_7;{return leave(code+6,r,fs,K);}
}
static V fn26(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
{V f=r[3];Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+3,r,fs,K);fs->ip=code+4;fs->r=r;fs->p=K;if(!p->ncap){((Obj*)(f-2))->rc--;r[3]=0;}V v=p->nat(r+3,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[3]=v;}else {at(code+3,r,fs,K);*R.top=r+8;*R.topf=fs;if(!R.callnat(r+3,1)){return leave(code+3,r,fs,K);}}}
{V f=GLOB(269);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==1&&p->nat)){at(code+4,r,fs,K);fs->ip=code+5;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[2]=f;}else r[2]=0;V v=p->nat(r+2,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[2]=v;}else {{return leave(code+4,r,fs,K);}}}
{return leave(code+5,r,fs,K);}
}
static V fn27(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn28(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
u_6=(V)(i64)22;
u_7=(V)(i64)6;
r[5]=u_5;r[6]=u_6;r[7]=u_7;{return leave(code+6,r,fs,K);}
}
static V fn29(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
u_6=(V)(i64)14;
u_7=(V)(i64)6;
r[5]=u_5;r[6]=u_6;r[7]=u_7;{return leave(code+6,r,fs,K);}
}
static V fn30(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;
if(UN(e==0&&(r+607>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+607>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=GLOB(408);if(UN(v==HOLE)){return leave(code+1,r,fs,K);}inc(v);r[3]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn31(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;
if(UN(e==0&&(r+611>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+611>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[3]=v;}
{V v=K[1];inc(v);r[4]=v;}
u_5=(V)(i64)22;
u_6=(V)(i64)22;
u_7=(V)(i64)6;
r[5]=u_5;r[6]=u_6;r[7]=u_7;{return leave(code+6,r,fs,K);}
}
static V fn32(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static V fn33(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;i64 i_8;double f_8;V u_8;(void)i_8;(void)f_8;(void)u_8;i64 i_9;double f_9;V u_9;(void)i_9;(void)f_9;(void)u_9;i64 i_10;double f_10;V u_10;(void)i_10;(void)f_10;(void)u_10;i64 i_11;double f_11;V u_11;(void)i_11;(void)f_11;(void)u_11;i64 i_12;double f_12;V u_12;(void)i_12;(void)f_12;(void)u_12;i64 i_13;double f_13;V u_13;(void)i_13;(void)f_13;(void)u_13;i64 i_14;double f_14;V u_14;(void)i_14;(void)f_14;(void)u_14;i64 i_15;double f_15;V u_15;(void)i_15;(void)f_15;(void)u_15;
if(UN(e==0&&(r+616>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+616>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;case 4:if(UN(r+616>R.stk_end||fs+4>R.fr_end)){at(code+4,r,fs,K);R.err("stack overflow");}goto L1;default:__builtin_unreachable();}
L0:;
{V v=r[1];if(ISVEC(v))i_4=(i64)((Obj*)(v-2))->n*8;else{at(code+1,r,fs,K);i_4=R.countv(v)*8;}}
{V v=r[2];if(ISVEC(v))i_5=(i64)((Obj*)(v-2))->n*8;else{r[4]=i_4;at(code+2,r,fs,K);i_5=R.countv(v)*8;}}
i_6=0;
{goto L2;}
L1:;
{V x=r[6],y=r[4];if(UN(ISEXPR(x)||ISEXPR(y))){{return leave(code+5,r,fs,K);}}t=same(x,y);}r[7]=BOOL(t);
r[8]=r[7];inc(r[8]);
if(FALSY(r[8])){goto L3;}
if(UN(ISEXPR(r[8]))){return leave(code+7,r,fs,K);}dec(r[8]);
dec(r[1]);
dec(r[2]);
dec(r[4]);
dec(r[5]);
dec(r[6]);
{V v=r[7];return v;}
L2:;
t=i_6==i_4;r[7]=BOOL(t);
r[8]=r[7];inc(r[8]);
if(FALSY(r[8])){goto L4;}
if(UN(ISEXPR(r[8]))){r[4]=i_4;r[5]=i_5;r[6]=i_6;return leave(code+7,r,fs,K);}dec(r[8]);
dec(r[1]);
dec(r[2]);



{V v=r[7];return v;}
L3:;dec(r[7]);
{V m=r[1],k=r[6];at(code+15,r,fs,K);V x=R.getv(m,k,NIL);r[9]=x;}
r[12]=r[6];inc(r[12]);
r[13]=r[5];inc(r[13]);
if(ISINT(r[12])){i_12=(i64)r[12];goto L5;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L6;}
{return leave(code+18,r,fs,K);}
L4:;dec(r[7]);
r[6]=i_6;{V m=r[1],k=r[6];r[4]=i_4;r[5]=i_5;at(code+15,r,fs,K);V x=R.getv(m,k,NIL);r[9]=x;}
r[12]=r[6];inc(r[12]);
i_13=i_5;
if(ISINT(r[12])){i_12=(i64)r[12];goto L7;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L8;}
{r[4]=i_4;r[5]=i_5;r[13]=i_13;return leave(code+18,r,fs,K);}
L5:;if(ISINT(r[13])){i_13=(i64)r[13];goto L9;}
if(ISFLO(r[13])){f_13=unflo(r[13]);goto L10;}
{r[12]=i_12;return leave(code+18,r,fs,K);}
L6:;if(ISINT(r[13])){i_13=(i64)r[13];goto L11;}
if(ISFLO(r[13])){f_13=unflo(r[13]);goto L12;}
{r[12]=R.flo(f_12);return leave(code+18,r,fs,K);}
L7:;{i64 x=i_12>>3,y=i_13>>3;if(UN(!y||y==-1)){r[4]=i_4;r[5]=i_5;r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_11=({i64 m=x%y;(m&&(m<0)!=(y<0)?m+y:m)*8;});}
r[11]=i_11;{V m=r[2],k=r[11];r[4]=i_4;r[5]=i_5;at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){r[4]=i_4;r[5]=i_5;at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){r[4]=i_4;r[5]=i_5;return GONE;}r[8]=v;}else {{r[4]=i_4;r[5]=i_5;return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L13;}
if(UN(ISEXPR(r[9]))){r[4]=i_4;r[5]=i_5;return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L14;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L15;}
{r[4]=i_4;r[5]=i_5;return leave(code+24,r,fs,K);}
L8:;r[12]=R.flo(f_12);r[13]=i_13;r[4]=i_4;r[5]=i_5;at(code+18,r,fs,K);*R.top=r+16;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,2);
{V m=r[2],k=r[11];r[4]=i_4;r[5]=i_5;at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){r[4]=i_4;r[5]=i_5;at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){r[4]=i_4;r[5]=i_5;return GONE;}r[8]=v;}else {{r[4]=i_4;r[5]=i_5;return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L13;}
if(UN(ISEXPR(r[9]))){r[4]=i_4;r[5]=i_5;return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L14;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L15;}
{r[4]=i_4;r[5]=i_5;return leave(code+24,r,fs,K);}
L9:;{i64 x=i_12>>3,y=i_13>>3;if(UN(!y||y==-1)){r[12]=i_12;r[13]=i_13;return leave(code+18,r,fs,K);}i_11=({i64 m=x%y;(m&&(m<0)!=(y<0)?m+y:m)*8;});}
r[11]=i_11;{V m=r[2],k=r[11];at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L16;}
if(UN(ISEXPR(r[9]))){return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L17;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L18;}
{return leave(code+24,r,fs,K);}
L10:;r[12]=i_12;r[13]=R.flo(f_13);at(code+18,r,fs,K);*R.top=r+16;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,2);
{V m=r[2],k=r[11];at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L16;}
if(UN(ISEXPR(r[9]))){return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L17;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L18;}
{return leave(code+24,r,fs,K);}
L11:;r[12]=R.flo(f_12);r[13]=i_13;at(code+18,r,fs,K);*R.top=r+16;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,2);
{V m=r[2],k=r[11];at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L16;}
if(UN(ISEXPR(r[9]))){return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L17;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L18;}
{return leave(code+24,r,fs,K);}
L12:;r[12]=R.flo(f_12);r[13]=R.flo(f_13);at(code+18,r,fs,K);*R.top=r+16;*R.topf=fs;r[11]=R.ncall((void*)(K[0]-2),r+12,2);
{V m=r[2],k=r[11];at(code+19,r,fs,K);V x=R.getv(m,k,NIL);dec(k);r[10]=x;}
{V f=GLOB(413);Pr*p;if(LIKELY(ISFN(f)&&(p=FNP(f))->sig==2&&p->nat)){at(code+20,r,fs,K);fs->ip=code+21;fs->r=r;fs->p=K;if(p->ncap){inc(f);r[8]=f;}else r[8]=0;V v=p->nat==fn23?fn23(r+8,fs+1,p->k,0):p->nat(r+8,fs+1,p->k,0);if(UN(v==GONE)){return GONE;}r[8]=v;}else {{return leave(code+20,r,fs,K);}}}
r[9]=r[8];inc(r[9]);
if(FALSY(r[9])){goto L16;}
if(UN(ISEXPR(r[9]))){return leave(code+22,r,fs,K);}dec(r[9]);
dec(r[8]);
if(ISINT(r[6])){i_6=(i64)r[6];goto L17;}
if(ISFLO(r[6])){f_6=unflo(r[6]);goto L18;}
{return leave(code+24,r,fs,K);}
L13:;dec(r[1]);
dec(r[2]);


dec(r[6]);
{V v=r[8];return v;}
L14:;{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[4]=i_4;r[5]=i_5;r[6]=i_6;return leave(code+24,r,fs,K);}i_6=x;}
{goto L2;}
L15:;f_6=f_6+1.0;
{goto L19;}
L16:;dec(r[1]);
dec(r[2]);
dec(r[4]);
dec(r[5]);
dec(r[6]);
{V v=r[8];return v;}
L17:;{i64 x;if(UN(__builtin_add_overflow(i_6,8ll,&x))){r[6]=i_6;return leave(code+24,r,fs,K);}i_6=x;}
{goto L20;}
L18:;f_6=f_6+1.0;
{r[6]=R.flo(f_6);goto L1;}
L19:;
{V x=R.flo(f_6),y=((V)i_4);if(UN(ISEXPR(x)||ISEXPR(y))){dec(x);{r[4]=i_4;r[5]=i_5;r[6]=R.flo(f_6);return leave(code+5,r,fs,K);}}t=same(x,y);dec(x);}r[7]=BOOL(t);
r[8]=r[7];inc(r[8]);
if(FALSY(r[8])){goto L21;}
if(UN(ISEXPR(r[8]))){r[4]=i_4;r[5]=i_5;r[6]=R.flo(f_6);return leave(code+7,r,fs,K);}dec(r[8]);
dec(r[1]);
dec(r[2]);



{V v=r[7];return v;}
L20:;
{V x=((V)i_6),y=r[4];if(UN(ISEXPR(x)||ISEXPR(y))){{r[6]=i_6;return leave(code+5,r,fs,K);}}t=same(x,y);}r[7]=BOOL(t);
r[8]=r[7];inc(r[8]);
if(FALSY(r[8])){goto L22;}
if(UN(ISEXPR(r[8]))){r[6]=i_6;return leave(code+7,r,fs,K);}dec(r[8]);
dec(r[1]);
dec(r[2]);
dec(r[4]);
dec(r[5]);

{V v=r[7];return v;}
L21:;dec(r[7]);
r[6]=R.flo(f_6);{V m=r[1],k=r[6];r[4]=i_4;r[5]=i_5;at(code+15,r,fs,K);V x=R.getv(m,k,NIL);r[9]=x;}
r[12]=r[6];inc(r[12]);
i_13=i_5;
if(ISINT(r[12])){i_12=(i64)r[12];goto L7;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L8;}
{r[4]=i_4;r[5]=i_5;r[13]=i_13;return leave(code+18,r,fs,K);}
L22:;dec(r[7]);
r[6]=i_6;{V m=r[1],k=r[6];at(code+15,r,fs,K);V x=R.getv(m,k,NIL);r[9]=x;}
r[12]=r[6];inc(r[12]);
r[13]=r[5];inc(r[13]);
if(ISINT(r[12])){i_12=(i64)r[12];goto L5;}
if(ISFLO(r[12])){f_12=unflo(r[12]);goto L6;}
{return leave(code+18,r,fs,K);}
}
static V fn34(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;i64 i_5;double f_5;V u_5;(void)i_5;(void)f_5;(void)u_5;i64 i_6;double f_6;V u_6;(void)i_6;(void)f_6;(void)u_6;i64 i_7;double f_7;V u_7;(void)i_7;(void)f_7;(void)u_7;
if(UN(e==0&&(r+608>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+608>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{V v=K[1];inc(v);r[3]=v;}
{V v=GLOB(417);if(UN(v==HOLE)){return leave(code+3,r,fs,K);}inc(v);r[4]=v;}
{return leave(code+4,r,fs,K);}
}
static V fn35(V*r,Fr*fs,V*K,int e){const Ins*code=((Pr*)K[-1])->code;int t;(void)t;i64 i_0;double f_0;V u_0;(void)i_0;(void)f_0;(void)u_0;i64 i_1;double f_1;V u_1;(void)i_1;(void)f_1;(void)u_1;i64 i_2;double f_2;V u_2;(void)i_2;(void)f_2;(void)u_2;i64 i_3;double f_3;V u_3;(void)i_3;(void)f_3;(void)u_3;i64 i_4;double f_4;V u_4;(void)i_4;(void)f_4;(void)u_4;
if(UN(e==0&&(r+605>R.stk_end||fs+4>R.fr_end||*R.cstack-(char*)__builtin_frame_address(0)>4000000)))return leave(code+1,r,fs,K);
switch(e){case 0:if(UN(r+605>R.stk_end||fs+4>R.fr_end)){at(code+0,r,fs,K);R.err("stack overflow");}goto L0;default:__builtin_unreachable();}
L0:;
{V v=K[0];inc(v);r[2]=v;}
{return leave(code+2,r,fs,K);}
}
static const struct LnAotE es[]={{"\014\041\075\335\123\103\027\242\237\337\370\261\353\247\240\251\232\027\115\262\060\324\317\133\273\120\105\221\244\130\221\232",fn0},{"\026\311\277\046\036\024\145\333\050\310\267\271\075\102\270\151\245\136\131\240\273\230\343\153\244\002\207\301\364\213\120\066",fn1},{"\031\111\054\170\207\070\266\020\011\223\102\132\022\054\002\062\225\113\134\076\230\037\033\362\117\330\243\155\202\033\057\326",fn2},{"\036\326\214\221\263\220\176\055\367\326\033\121\300\032\167\263\341\177\216\242\117\256\117\252\266\027\253\262\004\231\322\333",fn3},{"\041\142\001\371\022\265\323\052\150\312\036\303\025\170\325\336\034\116\171\175\100\321\156\002\064\074\244\151\373\063\227\255",fn4},{"\045\213\110\063\254\070\073\011\134\305\222\200\346\323\174\266\021\165\026\323\104\205\023\324\277\301\354\230\255\231\055\343",fn5},{"\047\324\137\302\173\026\361\024\173\160\325\131\112\224\012\143\270\104\247\032\341\363\313\243\234\272\056\151\071\312\140\102",fn6},{"\052\312\052\257\062\330\032\210\052\357\166\311\312\140\074\372\221\201\264\143\103\010\152\102\313\160\330\177\117\026\044\157",fn7},{"\063\267\376\010\111\260\307\163\025\124\014\147\075\344\270\163\356\365\057\273\146\215\320\341\064\317\003\323\261\132\112\133",fn8},{"\063\305\350\011\045\236\203\333\317\233\014\224\023\064\161\002\331\373\040\253\047\010\052\033\341\312\006\074\153\245\261\367",fn9},{"\071\226\175\151\215\127\204\270\110\107\366\323\130\046\215\125\102\356\366\324\346\076\320\140\012\333\270\053\141\377\244\142",fn10},{"\072\165\257\121\227\347\104\375\153\010\054\337\167\063\056\115\313\321\074\147\274\062\003\264\213\262\002\040\243\351\112\060",fn11},{"\073\140\016\061\224\375\205\132\353\340\315\145\210\254\215\025\310\032\211\226\101\273\221\076\232\061\376\011\317\160\165\313",fn12},{"\074\102\207\365\330\052\266\054\101\107\351\320\103\152\036\312\000\102\235\252\060\120\161\100\114\257\376\104\010\353\064\323",fn13},{"\100\300\010\136\363\160\042\043\327\177\326\071\310\237\125\151\116\332\014\105\367\316\364\013\067\043\062\243\226\316\122\305",fn14},{"\117\071\377\067\272\376\346\162\230\065\242\035\122\307\172\003\162\270\012\346\023\076\113\300\021\354\312\007\107\322\301\255",fn15},{"\120\205\166\055\362\020\256\370\056\055\323\174\007\244\134\374\014\365\144\020\214\245\042\222\111\156\052\372\367\342\216\246",fn16},{"\123\274\130\135\053\037\216\360\322\126\311\136\215\046\323\314\132\120\266\316\350\272\043\315\327\247\020\076\071\244\325\036",fn17},{"\161\056\342\020\345\142\306\330\374\150\114\231\175\067\167\115\145\255\175\262\001\041\026\060\314\103\131\037\123\102\365\355",fn18},{"\163\372\075\125\070\056\144\267\330\167\254\362\113\002\133\105\327\104\354\313\042\106\131\243\056\013\043\017\077\124\364\043",fn19},{"\164\245\162\272\265\167\266\331\146\224\225\363\112\061\106\351\203\015\066\377\214\311\260\245\230\253\043\152\167\014\001\131",fn20},{"\171\113\320\237\126\361\253\066\053\364\156\331\070\255\221\373\002\054\077\205\270\072\263\117\067\201\165\123\312\157\066\252",fn21},{"\212\314\232\050\030\321\324\314\162\312\301\113\102\111\277\242\131\075\004\273\345\007\242\367\324\056\166\367\016\343\040\073",fn22},{"\213\012\311\102\215\220\060\350\035\307\137\174\054\054\314\034\372\315\273\163\062\002\044\306\267\036\347\101\351\253\034\266",fn23},{"\214\121\334\221\275\021\141\202\311\165\330\251\107\013\361\072\142\031\242\232\376\167\342\325\330\055\253\267\064\367\257\256",fn24},{"\224\201\326\346\353\037\155\300\120\210\370\366\223\050\145\332\013\151\364\204\261\324\020\071\017\132\244\301\053\031\162\125",fn25},{"\234\153\222\251\013\067\134\001\137\251\172\257\205\051\000\275\326\175\232\273\070\060\356\345\152\211\323\233\113\077\206\333",fn26},{"\240\006\214\171\144\320\115\005\017\264\230\107\331\156\306\374\114\127\003\042\013\242\063\141\250\376\254\234\227\062\273\101",fn27},{"\253\027\344\077\233\270\363\333\305\134\240\263\273\057\332\131\210\127\242\003\266\307\021\134\325\061\264\277\273\257\121\135",fn28},{"\253\266\102\223\220\206\017\334\103\365\240\120\271\235\275\060\341\341\157\167\200\045\047\135\067\352\044\163\213\372\334\301",fn29},{"\272\241\026\126\346\011\202\222\131\274\270\247\114\172\360\265\202\256\273\107\223\057\266\164\005\171\134\117\030\063\355\014",fn30},{"\301\152\061\330\345\373\251\250\103\320\212\172\014\224\305\012\212\166\037\132\255\112\043\154\151\322\310\177\134\244\031\243",fn31},{"\343\043\333\101\002\022\352\370\361\247\153\373\305\212\370\127\327\047\036\171\262\245\021\324\300\104\251\362\264\071\357\141",fn32},{"\344\213\073\072\067\223\234\374\234\112\140\114\372\323\171\225\221\310\230\251\175\220\200\056\001\032\245\172\270\303\056\344",fn33},{"\356\134\375\164\233\142\073\263\176\242\014\015\110\171\210\114\004\147\043\135\046\345\315\010\101\046\011\277\101\121\362\036",fn34},{"\360\066\177\211\065\274\332\031\362\313\174\207\076\022\130\132\235\212\101\043\107\154\027\234\152\147\260\033\335\356\344\263",fn35},{"",0}};
static const char src[]=";; Advent of Code 2026 - Day 4\n"
"\n"
"\n"
"(def data-string (str/split-lines (*slurp* \042../input/04.txt\042))) ;\n"
"(def test-string (str/split-lines \042rgbrgbrgbr\n"
"\077rv\n"
"o\077\077v\077\077\077y\n"
"\077\077bg\077v\077\077\n"
"\077\077b\077\077\077\077\077\n"
"\077\077\077\042)) \n"
"\n"
";; We're interested in finding the shortest repeating pattern of \n"
";; roygbv characters that will spawn the string.\n"
"\n"
";; It's going to be important for us to quit early so that we don't\n"
";; have to check all possible strings of the full length\n"
"\n"
";; Right now I'm thinking we should try to do a search, try all of the\n"
";; valid sort of combinations of codes.\n"
"\n"
";; first-result gives the first valid result\n"
";; (*choose* xs) does every value\n"
";; (*choose* []) gives up on a branch\n"
"\n"
"\n"
";; We're going to want the first result of a code that *works* for \n"
";; the given barcode\n"
"\n"
"  \n"
";; Stream helper\n"
"(defn ncodes [] (iterate (fn [level] (for [prev level c \042roygbv\042] (str prev c))) [\042\042]))\n"
"\n"
"(defn lcat [s]\n"
"  ((fn go [v i s]\n"
"     (cond (< i (count v)) [(nth v i) (memoize (fn [] (go v (inc i) s)))]\n"
"           (nil\077 s) nil\n"
"           :else (go (nth s 0) 0 (lrest s))))\n"
"   [] 0 s))\n"
"\n"
"(defn all-codes [] (lrest (lcat (ncodes))))\n"
"(defn lsome [f stream] (first (lfilter f stream)))\n"
"\n"
"\n"
"(mod 5 3)\n"
"\n"
"(defn matches [x y]\n"
"  (or (= x y) (= x \042\077\042)))\n"
"\n"
"(defn check [barcode insts]\n"
"  (let [n (count barcode)\n"
"        m (count insts)]\n"
"    ((fn iter [i]\n"
"        (or (= i n)\n"
"            (and (matches (get barcode i) (get insts (mod i m)))\n"
"                 (iter (inc i)))))\n"
"     0)))\n"
"          \n"
"\n"
"(test (check \042royroy\042 \042roy\042) true)\n"
"(test (check \042roy\042 \042r\042) false)\n"
"(test (check \042\077r\042 \042r\042) true)\n"
"(test (check \042\077ro\077\042 \042or\042) true)\n"
"\n"
"(defn find-insts [barcode]\n"
"  (lsome (partial check barcode) (all-codes)))\n"
"\n"
"(test (map find-insts test-string) [\042rgb\042 \042vr\042 \042oryvr\042 \042rvbg\042 \042b\042 \042r\042])\n"
"\n"
"(defn part-1 [barcodes]\n"
"  (->> barcodes\n"
"    (map find-insts)\n"
"    (map count)\n"
"    (reduce + 0)))\n"
"\n"
"(test (part-1 test-string) 16)\n"
"\n"
"(def ans-1 (part-1 data-string))\n"
"\n"
"\n"
"\n"
"\n"
"(*println* \042Answer 1:\042 ans-1)\n"
"\n"
"; (find-insts \042\077rv\042)\n"
"";
const struct LnImp{const char*p,*s;unsigned long n;}ln_imports[]={{0,0,0}};
const char*const ln_names[]={"+","-","*","<","%question","%in place","%in place done","fn","let","if","do","def","quote","%loop","%recur","&","quasiquote","unquote","unquote-splicing","defmacro","update","hash-map","%set!","%mark","%handle","%try","catch","finally","%defop","apply","%method-add!","%method-decl!","%methods","%derive!","%parent","%promote!","%promotion","%mlookup","%defined\077","%eval-with","%host","%host-get","%quiet-begin","%quiet-end","%implicits","%global-raw","conj","assoc","dissoc","hash-set","set\077","get","nth","count","contains\077","pop","slice","concat","%concat-list","list","vector","keys","vals","entries","str","pr-str","%line","<=",">",">=","=","/","quot","rem","mod","mulmod","powmod","sqrt","floor","ceil","round","int","double","pow","exp","log","sin","cos","tan","atan","asin","acos","sinh","cosh","tanh","atan2","not","compare","hash","gensym","symbol","keyword","name","type","raise","%copies","%live","%refs","%clock","peek","%sort","%split","subs","ord","apropos","str/sha256","str/md5","bit-set","bit-clear","parse-int","%sort-keys","vector\077","%vis","%vat","map\077","owned","%native\077","%here","%set-doc","str/upper-case","str/lower-case","str/trim","str/triml","str/trimr","str/index-of","str/last-index-of","str/includes\077","str/starts-with\077","str/ends-with\077","%str-replace","str/join","char","byte","format","%out-begin","%out-end","read-forms","read-string","%import","%judged","%doc-of","%macro-of","%qq","%try-form","freeze","thaw","min","max","bit-and","bit-or","bit-xor","bit-shift-left","bit-not","bit-test","%nth0","%drop","bit-shift-right","%shares","%peg","%peg-find","%later\077","%run-level","%mark-run","%in-place","%in-place-each","%run-state","%done-with","%done-in-place","tagged","tag","digest","native","%cload","untag","%later-form","%memo","%cfn","%chas","%cget","%crefs","%cput","eval","sequence","choice","!","any","some","\077","opt","between","at-least","at-most","repeat","if-not","look","to","thru","<-","capture","group","%","accumulate","replace","constant","$","position","line","column","number","drop","->","backref","backmatch","range","set","error","sub","split","write","now","read-file","write-file","append-file","exit","getenv","env","cwd","stat","lstat","list-dir","mkdir","rm","rename","read-line","read-stdin","write-err","sleep","tty\077","self-exe","random","sh","args","http-serve","chdir","clock","x","body","try","forms","defn","more","d","b","string","f","when","c","%v","vec","first","v","rest","last","empty\077","nil\077","identity","inc","dec","cond","cs","and","xs","not=","some\077","zero\077","pos\077","neg\077","even\077","odd\077","x#","or","partition","n","arity","message","step","into","m","i","o","fs","->>","as->","mapcat","some->","g#","a","reduce","init","coll","acc","%map2","%f","%a","%b","%w","%n","%i","%acc","%map-many","%cs","%vs","%c","map","%coll","%more","%x","filter","%p","%to","st","value","update-in","ks","g","k","%from","second","get-in","%none","assoc-in","remove","%r","every\077","%mapcat1","keep","%y","take","index-of","string\077","partition-all","take-nth","reverse","%before\077","r","%merge","ys","nx","ny","j","else","%msort","h","%sortable","sort","sort-by","y","group-by","sum","abs","true\077","false\077","==","%for","bs","e","a#","for","apply-map","%amp","p","%ismap","%subs","s","%pairs","%istag","%plist","syntax","%binds","_","%test","%once","ns","%hoist","sp","%repl","t","%clause","next","hs","es","ts","gs","inner","%head","%any","%match","ps","lits","pick","l","case","match","v#","no-match","%catch","%peg-do","peg-match","peg-find","peg-find-all","%peg-rep","all","peg-replace","peg-replace-all","%not-state","who","deref","fn\077","reset!","swap!","macroexpand-1","form","macroexpand","doc","*println*","%test-got","thunk","raises","%test-run","has","want","id","w","ok","test","got","expr","%test-at","import","path","opts","as","sha256","disj","union","ss","intersection","difference","subset\077","superset\077","comp","partial","pre","juxt","complement","constantly","every-pred","some-fn","fnil","str/replace","str/split","sep","str/split-lines","str/blank\077","str/capitalize","number\077","float","int\077","float\077","boolean\077","bool","keyword\077","symbol\077","not-empty","empty","mapv","filterv","butlast","ffirst","nthrest","take-while","drop-while","distinct","seen","dedupe","interleave","interpose","zipmap","vs","merge","ms","merge-with","select-keys","map-indexed","keep-indexed","%gcd","gcd","lcm","partition-by","cur","fx","flatten","max-key","min-key","reduce-kv","rand-int","*rand*","rand-nth","shuffle","parse-long","parse-double","%kw","isa\077","%kind","%fits\077","%below\077","%promoted","op","q","%resolve","ks0","best","%generic-fn","%mparams","defmethod","defpromote","from","derive","parent","invalid","%h-print","%h-println","%h-eprintln","%h-slurp","%h-rand","%h-spit","append","%host-names","*print*","*eprintln*","*slurp*","*spit*","*args*","prn","%fill","items","ind","pad","out","it","%pp","pprint","when-not","if-let","t#","when-let","dotimes","n#","doseq","i#","pairs","dflt","time","*clock*","r#","dbg","%bad","blame","contract","%fits","%chk","%items","bad","maybe","tuple","map-of","one-of","=>","ins","caller","function","ensure","%c-top","main","skip","fun","com","%c-words","%c-qual","%c-type","%c-decl","named","ws","arr","base","nm","stars","core","const","%c-kind","fl","vd","ch","iy","num","void","buf","nums","nums&","ints","ints&","ptr","%c-fun","params","%c-parse","text","%c-wrap","pure","rk","each","outs","ret","rs","%c-source","defc","flags","%fn-arities","arm","var","arms","va","slot","%argc","%rest","clause","rv","tail","disp","%ip-each","%run-done","done","ask","failed","run","L","with-out-str","hold","acc#","xs#","answer","%state-step","%hold","s2","%yield-step","yields","acc2","all-results","first-result","none","again","escape","%quiet","memoize","quiet","%memo-self","me","iterate","lrest","lmap","lfilter","ltake","frequencies","%gref","loop","recur","set!","%argv","data-string","test-string","ncodes","level","prev","lcat","go","all-codes","lsome","stream","matches","check","barcode","insts","iter","find-insts","part-1","barcodes","ans-1","x__0","p__1","p__2","a__3","%F","%I","%C","%e","%z","%y0","%C_","%k","%A","%B","x__4","e__5","a__6","p__7","a__8","p__9","a__10","p__11","a__12","p__13","a__14","p__15","a__16","p__17","e__18","%s0","%y1","%D",0};
const struct LnAot ln_aot={LN_ABI,36,es,&R,src,1935,0,0,0};

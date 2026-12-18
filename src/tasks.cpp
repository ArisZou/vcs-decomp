#include "common.h"
#include <math.h>

static inline f32 fast_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#define sqrtf fast_sqrtf

extern "C" {
    extern s32 D_00481960;
    extern s32 D_00481CD4;
    extern s32 D_004864C8;
    extern s32 D_00486518;
    extern s32 D_00486520;
    extern u8* D_00486838;
    extern s32 D_00486DDC;
    extern s32 D_00486DE0;
    extern s32 D_00486DE4;
    extern s32 D_00486DF0;
    extern s32 D_00486DF8;
    extern f32 D_00486E04;
    extern s32 D_00486E08;
    extern s32 D_00486E14;
    extern s32 D_00486E18;
    extern s32 D_00486E1C;
    extern s32 D_00486E20;
    extern f32 D_00486E24;
    extern s32 D_00486E28;
    extern f32 D_00486E2C;
    extern s32 D_00486E30;
    extern s32 D_00486E34;
    extern f32 D_00486E38;
    extern u32 D_00486E40[];
    extern s32 D_00486E4C;
    extern u8* D_00486E54;
    extern s32 D_00486E64;
    extern s32 D_00486E80;
    extern s32 D_00486E84;
    extern s32 D_00486E88;
    extern s32 D_00486E8C;
    extern s32 D_00486E90;
    extern s32 D_00486E94;
    extern s32 D_00486E98;
    extern s32 D_00486EA0;
    extern s32 D_004ACEF8;
    extern f32 D_00486EC8;
    extern f32 D_00486ECC;
    extern s32 D_00486F50;
    extern f32 D_00487484;
    extern s32 D_00487488;
    extern s32 D_0048748C;
    extern s32 D_0048748D;
    extern s32 D_0048748E;
    extern s32 D_0048748F;
    extern s32 D_00487490;
    extern s32 D_004874C8;
    extern s32 D_00487A48;
    extern s32* D_00487A94;
    extern s32* D_00487A98;
    extern s32* D_00487AA4;
    extern s32 D_00488280;
    extern s32 D_00488370;
    extern s32 D_0048916C;
    extern s32 D_0048917C;
    extern s32 D_004891A4;
    extern s32* D_00489ECC;
    extern s32 D_00489F24;
    extern s32 D_00489F80;
    extern s32 D_00489F84;
    extern s32 D_00489F88;
    extern s32 D_0048A040;
    extern s32 D_0048A2A0;
    extern s32 D_0048A62C;
    extern s32 D_0048A638;
    extern s32 D_0048A650;
    extern s32 D_0048A654;
    extern s32 D_0048A668;
    extern s32 D_0048A66C;
    extern s32 D_0048A670;
    extern s32 D_0048A9C0;
    extern s32 D_0048F048;
    extern s32 D_0048F370;
    extern s32 D_0048F374;
    extern s32 D_0048F3D0;
    extern s32 D_0048F4F8;
    extern s32 D_0048F4FC;
    extern s32 D_0048F820;
    extern s32 D_0048FB70;
    extern s32 D_0048FCB0;
    extern s32 D_00490158;
    extern s32 D_00490160;
    extern s32 D_00490180;
    extern u64 D_004ABFD0[];
    extern char D_004AC130[];
    extern char D_004AC148[];
    extern u32 D_004AD090[];
    extern u32 D_004AD0A0[];
    extern u32 D_004AD0D0[];
    extern u32 D_004AD0E0[];
    extern u32 D_004AD0E8[];
    extern u32 D_004AD0F8[];
    extern u32 D_004AD108[];
    extern u32 D_004AD118[];
    extern u32 D_004AD120[];
    extern u32 D_004AD138[];
    extern u32 D_004AD148[];
    extern u32 D_004AD160[];
    extern u32 D_004AD180[];
    extern u32 D_004AD188[];
    extern u32 D_004AD1C0[];
    extern u32 D_004AD1E0[];
    extern u32 D_004AD220[];
    extern u32 D_004AD1F8[];
    extern u32 D_004AD210[];
    extern u32 D_004AD240[];
    extern u32 D_004AD250[];
    extern u32 D_004AD260[];
    extern u32 D_004AD270[];
    extern u32 D_004AD280[];
    extern u32 D_004AD298[];
    extern u32 D_004AD300[];
    extern s32 D_004CD030;
    extern s32 D_004CD104;
    extern s32 D_004CD10C;
    extern f32 D_004CD110;
    extern s32 D_004CD118;
    extern s32 D_004CD11C;
    extern s32 D_004CD2DC;
    extern s32 D_004CD2E0;
    extern s32 D_004CD328;
    extern s16 D_004CD32C;
    extern s32 D_004CD330;
    extern s32 D_004CD338;
    extern s32 D_004CD33C;
    extern s32 D_004CD340;
    extern s32 D_004FE9A0;
    extern s32 D_004FF1B0;
    extern s32 D_004FF7D0;
    extern s32 D_004FF868;
    extern s32 D_004FF880;
    extern s32 D_004FF8A0;
    extern u32 D_005038A8[];
    extern u32 D_005058A8[];
    extern s32 D_00505B80;
    extern s32 D_00505BC0;
    extern s32 D_00505BC4;
    extern u32 D_00505C00[];
    extern s32 D_0050DEF8;
    extern s32 D_0050DEFC;
    extern s32 D_0050DF00;
    extern s32 D_0050DF04;
    extern s32 D_0050DF08;
    extern s32 D_0050DF10;
    extern s32 D_0050DF14;
    extern s32 D_0050DF1C;
    extern s32 D_0051C790;
    extern s32 D_0051E490;
    extern s32 D_0051E4B0;
    extern s32 D_006EDF34;
    extern u64* D_006EDFF4;
    extern s32 D_006EE230;
    extern s32 D_006F4540;
    extern s32 D_006F4D14;
    extern u32 D_00709650[];

#define D_00486EA4 (*(u32*)((u8*)&D_00486E98 + 0xc))
#define D_004AC010 ((u32*)((u8*)D_004ABFD0 + 0x40))
#define D_004CD334 (*(u32*)((u8*)&D_004CD330 + 0x4))
#define D_004FE9A4 (*(u32*)((u8*)&D_004FE9A0 + 0x4))
#define D_004FE9A8 (*(u32*)((u8*)&D_004FE9A0 + 0x8))
#define D_004FF1B4 (*(u32*)((u8*)&D_004FF1B0 + 0x4))
#define D_004FF1B8 (*(u32*)((u8*)&D_004FF1B0 + 0x8))
#define D_004FF884 (*(u32*)((u8*)&D_004FF880 + 0x4))
#define D_004FF88C (*(u32*)((u8*)&D_004FF880 + 0xc))
#define D_005038B0 (*(u32*)((u8*)&D_005038A8 + 0x8))
#define D_005058AC (*(u32*)((u8*)&D_005058A8 + 0x4))
#define D_005058B0 (*(u32*)((u8*)&D_005058A8 + 0x8))
#define D_005058B4 (*(u32*)((u8*)&D_005058A8 + 0xc))
#define D_005058BC (*(u32*)((u8*)&D_005058A8 + 0x14))
#define D_00505B6C (*(u32*)((u8*)&D_005058A8 + 0x2c4))
#define D_00505B84 (*(u32*)((u8*)&D_00505B80 + 0x4))
#define D_00505B88 (*(u32*)((u8*)&D_00505B80 + 0x8))
#define D_00505B8C (*(u32*)((u8*)&D_00505B80 + 0xc))
#define D_00505B90 (*(u32*)((u8*)&D_00505B80 + 0x10))
#define D_00505C04 (*(u32*)((u8*)&D_00505C00 + 0x4))
#define D_00505C10 (*(u32*)((u8*)&D_00505C00 + 0x10))
#define D_00505C20 (*(u32*)((u8*)&D_00505C00 + 0x20))
#define D_00505C24 (*(u32*)((u8*)&D_00505C00 + 0x24))
#define D_00505C28 (*(u32*)((u8*)&D_00505C00 + 0x28))
#define D_00505C30 (*(u32*)((u8*)&D_00505C00 + 0x30))
#define D_005079C4 (*(u32*)((u8*)&D_00505C00 + 0x1dc4))
#define D_0050DF0C (*(u32*)((u8*)&D_0050DF08 + 0x4))
#define D_0050DF18 (*(u32*)((u8*)&D_0050DF14 + 0x4))
#define D_0050DF20 (*(u32*)((u8*)&D_0050DF1C + 0x4))
#define D_0050DF24 (*(u32*)((u8*)&D_0050DF1C + 0x8))
#define D_0050DF28 (*(u32*)((u8*)&D_0050DF1C + 0xc))
#define D_006EDFEC (*(u32*)((u8*)&D_006EDF34 + 0xb8))
#define D_006EDFF8 (*(u32*)((u8*)&D_006EDFF4 + 0x4))
#define D_006EE000 (*(u32*)((u8*)&D_006EDFF4 + 0xc))
#define D_006F4520 (*(u32*)((u8*)&D_006EE230 + 0x62f0))
#define D_006F4C9C (*(u32*)((u8*)&D_006F4540 + 0x75c))
#define D_006F4FC4 (*(f32*)((u8*)&D_006F4D14 + 0x2b0))

    void FUN_00104af8(...);
    u64 FUN_00108640(...);
    void FUN_00108dc8(...);
    void FUN_00108f30(...);
    void FUN_001091d0(...);
    u64 FUN_00109770(...);
    void FUN_00109788(...);
    void FUN_00109928(...);
    u64 FUN_00109970(...);
    u64 FUN_00109a20(...);
    f32 FUN_00109b90(...);
    u64 FUN_00109be8(...);
    u64 FUN_00109c38(...);
    void FUN_00109e68(...);
    void FUN_00109e80(f32 a, ...);
    void FUN_00109f28(...);
    void FUN_0010a148(...);
    void FUN_0010a190(...);
    void FUN_0010a1e0(...);
    void FUN_0010a228(...);
    void FUN_0010a288(...);
    void FUN_0010a4b0(...);
    u64 FUN_00128780(...);
    void FUN_0012c898(...);
    u64 FUN_00130f40(...);
    u64 FUN_00131380(...);
    void FUN_00132318(...);
    u64 FUN_001566e0(...);
    void FUN_00167650(...);
    u64 FUN_001676c8(...);
    void FUN_00174a90(...);
    u64 FUN_00175198(...);
    void FUN_00175338(...);
    void FUN_00178648(...);
    void FUN_00178750(...);
    void FUN_00178770(...);
    void FUN_00179230(...);
    void FUN_00179268(...);
    void FUN_0017a818(f32 a, f32 b, f32 c, f32 d, void* e);
    void FUN_0017aca8(...);
    u64 FUN_0017b900(...);
    u64 FUN_0017c1a0(...);
    u64 FUN_0017c1d0(...);
    u64 FUN_0017c200(...);
    u64 FUN_0017c258(...);
    void FUN_00181ed8(...);
    void FUN_00187960(...);
    u64 FUN_0018bbe0(...);
    u64 FUN_0018ce80(...);
    u64 FUN_0018ddc0(...);
    void FUN_0018e380(...);
    void FUN_0018eb70(f32 a, u64 b = 0);
    void FUN_0018ec48(...);
    void FUN_0018ec98(...);
    void FUN_0018ece8(...);
    void FUN_0018ed00(...);
    u64 FUN_0018ee48(...);
    u64 FUN_0018f1c8(...);
    void FUN_0018f400(f32 a, u64 b);
    u64 FUN_0018f4a0(...);
    void FUN_0018f4a8(...);
    void FUN_0018f8f8(...);
    void FUN_0018fa50(...);
    u64 FUN_001908c0(...);
    u64 FUN_00196778(...);
    f32 FUN_001967f8(f32 a, f32 b, f32 c, void* d);
    void FUN_00199d68(...);
    f32 FUN_0019a318(u64 a, u64 b);
    u64 FUN_0019b0a0(...);
    void FUN_0019b118(...);
    u64 FUN_0019b320(...);
    u64 FUN_0019b478(...);
    void FUN_001a6310(...);
    void FUN_001a7d60(...);
    u64 FUN_001a9a20(...);
    u64 FUN_001a9a58(...);
    u64 FUN_001a9ef0(...);
    void FUN_001ab9e0(f32 a, f32 b, u64 c, u64 d = 0);
    void FUN_001cf610(...);
    void FUN_001cf848(...);
    u64 FUN_001cf9d0(...);
    u64 FUN_001cfa90(...);
    void FUN_001d0198(...);
    u64 FUN_001d8e20(...);
    u64 FUN_001ddb38(...);
    void FUN_001e10e8(...);
    void FUN_001ead88(...);
    void FUN_001ef918(...);
    u64 FUN_001effb0(...);
    void FUN_001f0d68(...);
    void FUN_001f0e48(...);
    void FUN_001f13d0(...);
    u64 FUN_001fd9e0(...);
    u64 FUN_001ffa80(...);
    void FUN_00201ef0(...);
    void FUN_00203a70(...);
    void FUN_00203a98(...);
    void FUN_00203ba0(...);
    void FUN_002047d0(...);
    void FUN_002097b8(...);
    u64 FUN_0020c310(...);
    u64 FUN_0020c320(...);
    void FUN_0020eb78(...);
    void FUN_0020ed50(...);
    void FUN_00211f70(...);
    void FUN_00214a90(...);
    u64 FUN_00215868(f32 a, ...);
    u64 FUN_00215928(...);
    u64 FUN_002159a8(...);
    u64 FUN_0023ac08(...);
    void FUN_0023ba70(...);
    void FUN_0023ce30(...);
    u64 FUN_0023d050(...);
    u64 FUN_0023d158(...);
    void FUN_0023d1f0(...);
    void FUN_0023d3a0(...);
    u64 FUN_0023d570(...);
    void FUN_0023e3c0(...);
    u64 FUN_0023e748(...);
    void FUN_002411d0(...);
    u64 FUN_002419f8(...);
    u64 FUN_00242da8(...);
    void FUN_002438a0(...);
    u64 FUN_0024a2d0(...);
    u64 FUN_0024a430(...);
    u64 FUN_0024e878(...);
    u64 FUN_0024e880(...);
    u64 FUN_00254b90(...);
    void FUN_00254f70(...);
    void FUN_00256588(f32 a, f32 b, f32 c, f32 d, s32 e, s32 f, u64 g);
    void FUN_0025cd98(...);
    void FUN_00263798(...);
    u64 FUN_00263948(...);
    u64 FUN_00265208(...);
    u64 FUN_002653f0(...);
    void FUN_00267308(...);
    u64 FUN_0026af18(...);
    u64 FUN_0026b180(...);
    u64 FUN_0026b428(...);
    void FUN_00272e78(...);
    u64 FUN_00277688(...);
    u64 FUN_00277d00(...);
    void FUN_0027c418(...);
    u64 FUN_0027d488(...);
    void FUN_0027dd10(f32 a, f32 b, s32 c, f32 d, s32 e, u32 f, u32 g, u32 h, u32 i, void* j, s32 k, s32 l);
    void FUN_002804c8(...);
    void FUN_002836b0(...);
    void FUN_00284390(...);
    void FUN_00285230(...);
    void FUN_00285258(...);
    u64 FUN_002852a8(...);
    void FUN_00287198(...);
    void FUN_002a9708(...);
    void FUN_002aac20(...);
    void FUN_002aacb8(...);
    void FUN_002af100(...);
    u64 FUN_002af108(...);
    u64 FUN_002af658(...);
    void FUN_002af660(...);
    u64 FUN_002b2908(...);
    void FUN_002bafd0(...);
    u64 FUN_002bb658(...);
    void FUN_002bbca0(...);
    u64 FUN_002bc1a8(...);
    u64 FUN_002bc1c8(...);
    void FUN_002bc220(...);
    u64 FUN_002bc730(...);
    void FUN_002bc9f8(...);
    void FUN_002bcc50(...);
    void FUN_002bcf88(...);
    void FUN_002bcfc0(...);
    void FUN_002bd0c8(...);
    u64 FUN_002bd148(...);
    void FUN_002bd1a8(...);
    void FUN_002bd1d8(...);
    u64 FUN_002bf1a8(...);
    void FUN_002bf1d8(f32 a = 0, f32 b = 0, f32 c = 0, f32 d = 0, void* e = 0);
    u64 FUN_002bf408(...);
    u64 FUN_002c0178(...);
    u64 FUN_002c01f8(...);
    u64 FUN_002c04c8(...);
    u64 FUN_002c0f98(...);
    u64 FUN_002cea70(...);
    u64 FUN_002cea98(...);
    u64 FUN_002ceb08(...);
    void FUN_002d7850(...);
    u64 FUN_002d7870(...);
    u64 FUN_002d78e0(...);
    u64 FUN_002d79f0(...);
    u64 FUN_002d7aa0(...);
    void FUN_002e5688(...);
    void FUN_002e5900(...);
    void FUN_002e5e88(...);
    void FUN_002e5f50(...);
    void FUN_002f1e98(...);
    void FUN_002f1f90(...);
    u64 FUN_002f2020(...);
    void FUN_002f2160(...);
    u32 FUN_002f3058(...);
    void FUN_002f4858(...);
    u64 FUN_002f4960(...);
    void FUN_002f4d30(...);
    f32 FUN_002f4de8(void);
    void FUN_002f9ce8(...);
    void FUN_002fa118(...);
    u64 FUN_002fa128(...);
    void FUN_002fa3b0(...);
    void FUN_002fa3d0(...);
    void FUN_002fa908(...);
    u64 FUN_002fbfa8(...);
    u64 FUN_002fc1f0(...);
    u64 FUN_002fc2e8(...);
    u64 FUN_002fcc80(...);
    void FUN_00307550(...);
    void FUN_0030a150(...);
    void FUN_0030a520(...);
    s32 FUN_0030c984(f32 a);
    void FUN_00317930(...);
    void FUN_00318f38(...);
    void FUN_0031c628(...);
    void FUN_0031ca80(...);
    u64 FUN_003287d8(...);
    void FUN_00328978(...);
    void FUN_0032cd20(...);
    u64 FUN_003321f0(...);
    u64 FUN_003325f0(...);
    void FUN_00346a00(...);
    u64 FUN_00346a80(...);
    u64 FUN_00346b80(...);
    void FUN_00347c28(...);
    void FUN_003562c0(...);
    u64 FUN_003563d0(...);
    void FUN_0035cd78(...);
    void FUN_0035cd98(...);
    void FUN_0035d0d0(...);
    void FUN_0035d308(...);
    void FUN_0035d560(...);
    void FUN_0036b7e0(...);
    void FUN_0036d480(...);
    void FUN_0036d4f8(...);
    void FUN_0036ebf8(...);
    void FUN_0036ef38(...);
    u64 FUN_003703a8(...);
    void FUN_00370480(...);
    u64 FUN_00370668(...);
    u64 FUN_00370b60(...);
    void FUN_00376ca0(...);
    void FUN_00376d90(...);
    u64 FUN_00377418(...);
    void FUN_0037b620(...);
    void FUN_0037bf10(...);
    void FUN_003814a0(...);
    u32 FUN_003816f8(f32 a, ...);
    u32 FUN_003899b0(f32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h, s32 i, u8 j, u32 k, void* l, s16 m, u8 n, u8 o, u8 p);
    void FUN_0038b248(...);
    void FUN_0038b850(...);
    u64 FUN_0038e9f8(...);
    u64 FUN_003905f0(...);
    u64 FUN_003906e0(...);
    void FUN_00396670(...);
    u64 FUN_003a57c8(...);
    u64 FUN_003a5830(...);
    void FUN_003a5a30(...);
    void FUN_003a5fd8(...);
    u64 FUN_003a6a80(...);
    u64 FUN_003aa3d8(...);
    void FUN_003aac80(...);
    u64 FUN_003ae820(...);
    void FUN_003aee80(...);
    u64 FUN_003b10c8(...);
    void FUN_003b2938(...);
    u64 FUN_003b2a20(...);
    u64 FUN_003b2b50(...);
    void FUN_003b2e90(...);
    void FUN_003b2ed0(...);
    void FUN_003b2f10(...);
    void FUN_003b2fa0(...);
    void FUN_003b3008(...);
    u32 FUN_003b31b0(...);
    u64 FUN_003b31e0(f32 a, u64 b);
    void FUN_003b3248(...);
    void FUN_003b32d0(...);
    void FUN_003b3728(...);
    u64 FUN_003b3788(...);
    void FUN_003b3808(...);
    u64 FUN_003b3848(...);
    void FUN_003b38f0(...);
    void FUN_003b3a10(...);
    void FUN_003b3bc8(...);
    void FUN_003b3c80(...);
    void FUN_003b3e08(...);
    void FUN_003b3e40(...);
    void FUN_003b3f08(...);
    void FUN_003b4058(...);
    void FUN_003b4298(...);
    u64 FUN_003b42b8(...);
    u64 FUN_003b43b0(...);
    u64 FUN_003b43f0(...);
    u64 FUN_003b5130(...);
    void FUN_003b53f8(...);
    void FUN_003b6910(...);
    void FUN_003b7860(...);
    u64 FUN_003b7c80(...);
    void FUN_003b8320(...);
    void FUN_003b83d8(...);
    u64 FUN_003b99d0(...);
    u64 FUN_003b99f8(...);
    u64 FUN_003b9ae0(...);
    u64 FUN_003b9b60(...);
    void FUN_003ba350(...);
    void FUN_003ba478(...);
    u64 FUN_003ba8d8(...);
    void FUN_003bb3d8(...);
    void FUN_003bb670(...);
    u64 FUN_003c6000(...);
    void FUN_003cba28(...);
    void FUN_003cba50(...);
    u64 FUN_003cba78(...);
    void FUN_003cbc88(...);
    void FUN_003cbe38(...);
    void FUN_003cc030(...);
    void FUN_003cd8a0(...);
    u64 FUN_003cf700(...);
    void FUN_003cf9d8(...);
    f32 FUN_003cfd48(...);
    u64 FUN_003dfb58(...);
    void FUN_003dfc50(...);
    void FUN_003dff20(...);
    void FUN_003dffd0(...);
    void FUN_003e0b10(...);
    void FUN_003e0c18(...);
    void FUN_003e52c8(...);
    u64 FUN_003e69f0(...);
    void FUN_003e8ab8(...);
    void FUN_003e8f50(...);
    u64 FUN_003e9418(...);
    u64 FUN_003e9520(...);
    u64 FUN_003f3968(...);
    void FUN_003f3c20(...);
    void FUN_003f3c30(...);
    void FUN_003f3d10(...);
    void FUN_003f4000(...);
    void FUN_003f4020(...);
    void FUN_003f4050(...);
    u64 FUN_003f4110(...);
    void FUN_003f41e0(...);
    u64 FUN_003f4308(...);
    void FUN_003fa960(...);
    void FUN_003fb130(...);
    u64 FUN_003fb1a8(...);
    u64 FUN_003fb340(...);
    u64 FUN_003fb3d8(...);
    u64 FUN_003fb3e0(...);
    u64 FUN_003fb3e8(...);
    u64 FUN_003fb3f0(...);
    u64 FUN_003fb3f8(...);
    u64 FUN_003fb400(...);
    u64 FUN_004019d0(...);
    u64 FUN_00407120(...);
    void FUN_004076b0(...);
    void FUN_00408028(...);
    u64 FUN_00408058(...);
    u64 FUN_0040d478(...);
    void FUN_0040d7d8(...);
    void FUN_0040d898(...);
    void FUN_0040d8b8(...);
    void FUN_0040e1d0(f32 a, f32 b, f32 c, f32 d, u8 e, void* f, void* g, u8 h, u32 i);
    u64 FUN_0040e600(...);
    u64 FUN_0042baa8(...);
    void FUN_0043b558(...);
    void FUN_004431d8(...);
    u64 FUN_00443bc8(...);
    f32 FUN_0044a0e0(f32 a);
    f32 FUN_0044a2d0(f32 a);
    f32 FUN_0044a3c0(f32 a);
    f32 FUN_0044a8e8(f32 a, f32 b);
    f32 FUN_0044aa28(f32 a);
    void FUN_0044e480(...);
    u64 FUN_0044ed60(...);
    u64 FUN_0045ce10(...);
    u64 FUN_0045cebc(...);
    u64 FUN_0045cfb8(...);
    u64 FUN_0045d14c(...);
    u64 FUN_0045d41c(...);
    void FUN_0045d568(...);
    u64 FUN_0045d680(...);
    void FUN_0045f378(...);
    u64 FUN_00461b00(...);
    u64 FUN_00462178(...);
    void FUN_00467e60(...);
    u64 FUN_00468318(...);
    void FUN_0046a530(...);
    u64 FUN_0046ab78(...);
    u64 FUN_0046ad58(...);
    u64 FUN_0046c7b8(...);
    u64 FUN_0046c880(...);
    u64 FUN_0046c9e8(...);
    u64 FUN_0046e278(...);
    void FUN_0046f8c0(...);
    u64 FUN_0046fc98(...);
    void FUN_0046fcf0(...);
    void FUN_0046fd28(...);
    void FUN_0046fe00(...);
    void FUN_00470cb0(...);
    void FUN_00470cf8(...);
    void FUN_00470d40(...);
    void FUN_00470e40(...);
    void FUN_00470fa8(...);
    u64 FUN_00471400(...);
    void FUN_00471458(...);
    void FUN_004714a0(...);
    u64 FUN_00471788(...);
    u64 FUN_004717d0(...);
    void FUN_004719a8(...);
    void FUN_00472688(f32 a, f32 b, f32 c, u64 d = 0);
    void FUN_00472cf8(...);
    void FUN_00473b68(...);
    void FUN_00473e30(...);
    u64 FUN_00474188(...);
    u64 FUN_004766a8(...);
    u64 FUN_00476770(...);
    u64 FUN_004769a0(...);
    u64 FUN_00476c40(...);
    u64 FUN_00476eb8(...);
    void FUN_00477300(...);
    void FUN_00477490(...);

    void FUN_002161f8(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_002163b8(u64 param_1 = 0);
    void FUN_00216560(u64 param_1 = 0);
    u32 FUN_00216690(u64 param_1 = 0);
    void FUN_00216768(u64 param_1 = 0);
    void FUN_002168e8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00216a10(s64 param_1 = 0);
    void FUN_00216b60(u64 param_1 = 0, f32 * param_2 = 0);
    void FUN_00217188(u64 param_1 = 0, f32 * param_2 = 0);
    void FUN_002175e8(u64 param_1 = 0, f32 * param_2 = 0);
    void FUN_00217950(u64 param_1 = 0);
    u32 FUN_00217a88(s32 param_1 = 0);
    void FUN_00217af8(u64 param_1 = 0, s64 param_2 = 0, s64 param_3 = 0);
    u64 FUN_00217e58(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00217f60(s32 param_1 = 0, s64 param_2 = 0, f32 * param_3 = 0);
    void FUN_002180f0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00218298(s32 param_1 = 0);
    void FUN_002183c0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00218400(f32 param_1 = 0, u64 param_2 = 0);
    void FUN_00218478(u64 param_1 = 0, s64 param_2 = 0);
    void FUN_00218500(s32 param_1 = 0, f32 * param_2 = 0);
    void FUN_002185d0(s32 param_1 = 0, s64 param_2 = 0);
    void FUN_00218640(s32 param_1 = 0, f32 * param_2 = 0);
    void FUN_002186b0(s32 param_1 = 0, s64 param_2 = 0);
    void FUN_002186e8(s32 param_1 = 0, s64 param_2 = 0);
    void FUN_00218738(s32 param_1 = 0, u32 * param_2 = 0);
    void FUN_00218750(s32 param_1 = 0);
    u32 FUN_00218758(s32 param_1 = 0);
    void FUN_00218788(s32 param_1 = 0, f32 * param_2 = 0);
    void FUN_00218818(s32 param_1 = 0, f32 * param_2 = 0);
    void FUN_002188e0(s32 param_1 = 0, u32 param_2 = 0);
    u32 FUN_002188e8(s32 param_1 = 0);
    u64 FUN_002188f0(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00218958(s32 param_1 = 0, u32 * param_2 = 0);
    u32 FUN_00218990(s32 param_1 = 0);
    u64 FUN_002189e0(u64 param_1 = 0, s32 param_2 = 0);
    u32 FUN_00218a48(s32 param_1 = 0);
    u64 FUN_00218a98(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00218af8(s32 param_1 = 0);
    u32 FUN_00218b38(s32 param_1 = 0);
    struct S8_218b40 { f32 x, y; S8_218b40() {} };
    S8_218b40 FUN_00218b40(s32 param_2);
    void FUN_00218b58(s32 param_1 = 0, s64 param_2 = 0);
    u32 FUN_00218ba8(s32 param_1 = 0);
    u64 FUN_00218bc8(u64 param_1 = 0, s32 param_2 = 0);
    u64 FUN_00218c20(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00218ce8(u64 param_1 = 0);
    u64 FUN_00218d48(s32 param_1 = 0);
    u64 FUN_00218db0(s32 param_1 = 0);
    void FUN_00218e18(s32 param_1 = 0);
    void FUN_00218e38(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00218e40(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_00218e48(s32 param_1 = 0, s32 param_2 = 0);
    u32 FUN_00218e90(s32 param_1 = 0, u8 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0);
    void FUN_00218f20(f32 param_1 = 0, s32 param_2 = 0);
    f32 FUN_00218f68(s32 param_1 = 0);
    u32 FUN_00218f98(s32 param_1 = 0);
    void FUN_00218ff0(s32 param_1 = 0);
    void FUN_00219018(f32 param_1 = 0, u64 param_2 = 0);
    void FUN_00219078(s32 param_1 = 0, u32 param_2 = 0);
    void FUN_002190c0(s32 param_1 = 0, u32 param_2 = 0);
    u32 FUN_002190c8(s32 param_1 = 0);
    void FUN_00219148(s32 param_1 = 0);
    s32 FUN_002191b0(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_002191d0(u64 param_1 = 0);
    void FUN_00219258(u64 param_1 = 0);
    u32 FUN_002192e0(s32 param_1 = 0);
    void FUN_00219340(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00219418(s32 param_1 = 0, s64 param_2 = 0);
    u32 FUN_00219438(s32 param_1 = 0);
    void FUN_00219440(s32 param_1 = 0, u32 * param_2 = 0);
    void FUN_00219590(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002195d8(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_00219688(s32 param_1 = 0, s64 param_2 = 0);
    void FUN_002196d8(u64 param_1 = 0);
    void FUN_002197b0(s64 param_1 = 0);
    void FUN_00219898(u64 param_1 = 0);
    u64 FUN_00219a38(s32 param_1 = 0);
    u8 FUN_00219a68(s64 param_1 = 0);
    u32 FUN_00219a78(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_00219c00(s32 param_1 = 0);
    void FUN_00219cb8(u64 _a0 = 0, u64 _a1 = 0);
    u8 FUN_00219cc0(s32 param_1 = 0);
    u64 FUN_00219d50(s32 param_1 = 0);
    u32 FUN_00219d80(s32 param_1 = 0);
    void FUN_00219dd8(u64 param_1 = 0);
    void FUN_00219f08(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_00219ff8(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021a000(s32 param_1 = 0);
    u32 FUN_0021a0d8(f32 param_1 = 0, s32 param_2 = 0);
    void FUN_0021a158(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_0021a178(s64 param_1 = 0, s64 param_2 = 0);
    void FUN_0021a1f0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021a210(u32 param_1 = 0, u32 param_2 = 0, u32 param_3 = 0, u64 param_4 = 0);
    void FUN_0021a2b0(u64 param_1 = 0, u32 * param_2 = 0);
    u64 FUN_0021a2d8(u64 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, s64 param_4 = 0);
    s32 FUN_0021a520(u64 param_1 = 0, u64 param_2 = 0);
    u64 FUN_0021a7a8(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    u32 FUN_0021a960(u64 param_1 = 0);
    u32 FUN_0021a9b8(u64 param_1 = 0);
    u32 FUN_0021a9e8(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021aa78(u64 param_1 = 0);
    void FUN_0021ab40(u32 param_1 = 0);
    u64 FUN_0021ab90(u64 param_1 = 0);
    u64 FUN_0021abe0(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021ac60(u64 param_1 = 0);
    u8 FUN_0021acf0(u64 param_1 = 0);
    u64 FUN_0021ad68(u64 param_1 = 0);
    u64 FUN_0021ae08(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021ae28(u64 param_1 = 0);
    u32 FUN_0021ae88(u64 param_1 = 0);
    u32 FUN_0021aec8(u64 param_1 = 0);
    void FUN_0021af40(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021af50(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021af58(u64 param_1 = 0);
    u64 FUN_0021afc8(s32 param_1 = 0);
    u64 FUN_0021aff8(u64 param_1 = 0);
    u64 FUN_0021b068(s32 param_1 = 0);
    u64 FUN_0021b130(s32 param_1 = 0);
    u64 FUN_0021b200(u64 param_1 = 0);
    u64 FUN_0021b258(u64 param_1 = 0);
    u64 FUN_0021b2f8(u64 param_1 = 0);
    u64 FUN_0021b3c0(u64 param_1 = 0);
    u64 FUN_0021b7a0(u64 param_1 = 0);
    u64 FUN_0021b7f8(u64 param_1 = 0);
    u64 FUN_0021b870(u64 param_1 = 0);
    u64 FUN_0021b918(u64 param_1 = 0);
    u64 FUN_0021b9b8(u64 param_1 = 0);
    u64 FUN_0021ba78(s32 param_1 = 0);
    u64 FUN_0021bad0(u64 param_1 = 0);
    u64 FUN_0021bb18(u64 param_1 = 0);
    u64 FUN_0021bc50(u64 param_1 = 0);
    u64 FUN_0021bf10(u64 param_1 = 0);
    u32 FUN_0021bf50(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_0021c048(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_0021c1f8(s32 param_1 = 0);
    void FUN_0021c238(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021c240(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021c248(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021c258(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021c260(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021c270(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021c300(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_0021c3a8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_0021c408(u64 param_1 = 0, u64 param_2 = 0);
    u64 FUN_0021c468(u64 param_1 = 0, u64 param_2 = 0);
    u64 FUN_0021c5e8(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021c928(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_0021c980(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021ca70(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021cad0(s32 param_1 = 0);
    void FUN_0021cb98(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021cd18(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021cd20(u8 param_1 = 0, u8 param_2 = 0, u8 param_3 = 0, u8 param_4 = 0, u8 param_5 = 0, u8 param_6 = 0, s16 param_7 = 0);
    u32 FUN_0021ce80(u16 param_1 = 0, u16 param_2 = 0, u16 param_3 = 0, u16 param_4 = 0, u16 param_5 = 0, u16 param_6 = 0, u16 param_7 = 0);
    void FUN_0021d048(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021d068(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021d350(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021d9e0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021dad8(s64 param_1 = 0);
    u32 FUN_0021dba8(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021dbb0(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021dbe0(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021dbf0(s64 param_1 = 0);
    void FUN_0021de00(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021deb0(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021df78(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021df88(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021dfb0(f32 param_1 = 0);
    void FUN_0021e160(u32 param_1 = 0);
    void FUN_0021e170(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0);
    void FUN_0021e590(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e720(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e728(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e948(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_0021e950(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021ed88(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021eef0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021efb0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021efb8(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021f348(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021f7d8(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021f900(u64 _a0 = 0, u64 _a1 = 0);
    u8 FUN_0021f950(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_0021fa20(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021fa38(s32 param_1 = 0, u32 param_2 = 0, u32 param_3 = 0, s64 param_4 = 0);
    void FUN_0021fae8(s64 param_1 = 0, s64 param_2 = 0);
    void FUN_0021fb18(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021fb38(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_002200c0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002201a0(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002206a0(s64 param_1 = 0, s64 param_2 = 0);
    void FUN_002206d0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_002206f0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00220710(s32 _a0 = 0, u64 _a1 = 0);
    void FUN_00220730(s32 _a0 = 0, s32 _a1 = 0, s32 _a2 = 0);
    void FUN_00220750(s32 _a0 = 0, u64 _a1 = 0);
    u32 FUN_00220778(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0);
    u32 FUN_00220840(s64 param_1 = 0, u32 * param_2 = 0);
    void FUN_00220890(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_002208d0(u64 param_1 = 0);
    void FUN_00220918(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00220970(u64 param_1 = 0);
    void FUN_002209b8(u64 _a0 = 0, u64 _a1 = 0);
    u8 FUN_002209e0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_002209f0(u64 param_1 = 0);
    void FUN_00220b88(u8 * param_1 = 0, char * param_2 = 0);
    s32 FUN_00220c68(u64 param_1 = 0);
    u64 FUN_00220dc0(s32 param_1 = 0);
    u64 FUN_00220df0(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0);
    u32 FUN_00220e88(s32 param_1 = 0);
    u32 FUN_00220ea8(s32 param_1 = 0);
    s32 FUN_00220ec8(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    u32 FUN_00220fa8(u64 param_1 = 0);
    s32 FUN_002210d0(s32 param_1 = 0);
    u64 FUN_002210f8(u64 param_1 = 0);
    s32 FUN_00221190(s32 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0, u32 param_4 = 0, s32 param_5 = 0, u32 param_6 = 0);
    void FUN_00221278(s32 param_1 = 0, s32 param_2 = 0);
    u32 FUN_002212e0(s32 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0);
    u32 FUN_00221368(u64 param_1 = 0, u64 param_2 = 0);
    u64 FUN_002213d0(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0, u64 param_6 = 0);
    void FUN_002214b8(u64 param_1 = 0, s64 param_2 = 0, s64 param_3 = 0);
    void FUN_00221540(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00221548(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002215a0(u32 param_1 = 0);
    void FUN_00221678(u32 param_1 = 0);
    void FUN_002217f0(u64 _a0 = 0, u64 _a1 = 0);
    u32 FUN_00221818(u32 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0, s64 param_4 = 0);
    u32 FUN_002218f0(u32 param_1 = 0);
    u32 FUN_00221968(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_002219d8(u64 param_1 = 0);
    void FUN_00221a08(s64 param_1 = 0, u64 param_2 = 0);
    s64 FUN_00221bb0(s64 param_1 = 0);
    void FUN_00221c50(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_00221c88(u8 * param_1 = 0);
    void FUN_00221ce8(u8 * param_1 = 0);
    void FUN_00221d18(u64 param_1 = 0, u64 param_2 = 0);
    u8 FUN_00221d68(u8 * param_1 = 0, s32 param_2 = 0);
    void FUN_00221d98(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00221de0(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s32 param_4 = 0);
    u32 FUN_00221ea0(u64 param_1 = 0);
    void FUN_00221ee8(u32 * param_1 = 0, u32 param_2 = 0, u32 param_3 = 0);
    void FUN_00221f00(s32 param_1 = 0, u32 * param_2 = 0, u64 param_3 = 0);
    void FUN_00221f40(u64 param_1 = 0, u64 param_2 = 0);
    s32 FUN_00221f80(s32 param_1 = 0, u32 param_2 = 0);
    void FUN_00222020(u64 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0);
    void FUN_002220a0(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_00222100(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_00222160(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_002221c0(s32 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002221f8(s32 * param_1 = 0, u32 param_2 = 0, s32 * param_3 = 0);
    s32 FUN_00222348(s32 * param_1 = 0, s32 param_2 = 0);
    void FUN_002223a0(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002223d8(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0);
    u64 FUN_002224d8(s32 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_00222538(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0);
    void FUN_002225e8(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00222670(s32 param_1 = 0, u32 * param_2 = 0, u32 param_3 = 0);
    void FUN_00222698(u64 param_1 = 0);
    void FUN_00222710(s32 param_1 = 0, s32 * param_2 = 0, u64 param_3 = 0);
    void FUN_00222838(s32 param_1 = 0, s32 * param_2 = 0);
    void FUN_002228e0(u64 param_1 = 0);
    u32 FUN_00222a70(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0);
    void FUN_00222b18(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222b80(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222bd8(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00222cd8(u64 param_1 = 0, s32 * param_2 = 0);
    void FUN_00222d58(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222e08(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00222e70(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223080(u64 param_1 = 0);
    void FUN_00223168(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0, u64 param_4 = 0);
    s32 FUN_00223228(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002232a0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223440(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002234f8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223660(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002237b8(s32 param_1 = 0);
    u32 FUN_002237e8(s32 param_1 = 0);
    s64 FUN_00223950(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00223ad0(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_00223af0(s32 param_1 = 0);
    void FUN_00223b40(u64 param_1 = 0);
    void FUN_00223b90(s32 param_1 = 0, u32 * param_2 = 0, s32 param_3 = 0);
    void FUN_00223c38(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00223da0(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_00223e00(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224010(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002240b8(u8 * param_1 = 0);
    void FUN_002240f8(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0);
    void FUN_00224220(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_00224350(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224478(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224560(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002245b0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002246d8(u64 param_1 = 0);
    void FUN_002247a0(u64 param_1 = 0);
    u8 FUN_00224840(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002248d8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224950(u64 param_1 = 0);
    void FUN_002249c8(u64 param_1 = 0);
    void FUN_00224ad0(u64 param_1 = 0);
    u32 FUN_00224b90(u64 param_1 = 0);
    void FUN_00224ce0(u64 param_1 = 0);
    void FUN_00224d80(s32 param_1 = 0, u32 param_2 = 0);
    s32 FUN_00224d90(s32 param_1 = 0, u64 param_2 = 0);
    s32 FUN_00224e48(s32 param_1 = 0, u64 param_2 = 0);
    s32 FUN_00224ea0(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0);
    s32 FUN_00224f48(s32 param_1 = 0, s32 param_2 = 0);
    u64 FUN_00224f60(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0);
    u64 FUN_00224f98(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0);
    u64 FUN_00224fd0(u64 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0);
    u64 FUN_002250a0(u64 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    u64 FUN_00225148(f32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, s16 param_5 = 0);
    void FUN_00225378(u64 param_1 = 0);
    void FUN_00225610(u64 param_1 = 0, s64 param_2 = 0);
    void FUN_00225888(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002258b8(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_00225910(s32 param_1 = 0, s32 param_2 = 0);
    u16 FUN_00225940(s32 param_1 = 0, s32 param_2 = 0);
    u32 FUN_00225978(u64 param_1 = 0, s32 param_2 = 0, s16 param_3 = 0);
    void FUN_002259a8(u64 param_1 = 0, s32 param_2 = 0, s32 * param_3 = 0, u32 param_4 = 0);
    f32 FUN_00225af0(s32 param_1 = 0);
    void FUN_00225b08(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00225b38(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00225b90(u64 _a0 = 0, u64 _a1 = 0);
    u32 * FUN_00225be8(s32 param_1 = 0);
    u32 FUN_00225c20(s32 param_1 = 0, u32 param_2 = 0, u32 * param_3 = 0, u32 param_4 = 0, s64 param_5 = 0);
    void FUN_00225e70(s32 param_1 = 0, u32 * param_2 = 0);
    u32 FUN_00225ed0(f32 param_1 = 0, s32 param_2 = 0, f32 * param_3 = 0);
    u64 FUN_00226000(u64 param_1 = 0);
    void FUN_00226060(u64 param_1 = 0);
    void FUN_00226360(u64 param_1 = 0);
    void FUN_00227008(u32 * param_1 = 0);
    void FUN_00227348(s32 param_1 = 0);
    u32 FUN_00227448(u64 param_1 = 0);
    void FUN_00227560(u32 * param_1 = 0);
    void FUN_002276a8(s32 param_1 = 0);
    void FUN_00227700(u32 * param_1 = 0);
    void FUN_00227770(s32 param_1 = 0);
    f32 FUN_002277d8(s32 param_1 = 0);
    f32 FUN_00227800(s32 param_1 = 0);
    u32 FUN_00227828(u32 * param_1 = 0, f32 * param_2 = 0, f32 * param_3 = 0);
    void FUN_00227e80(u32 * param_1 = 0);
    void FUN_00228328(s64 param_1 = 0, s64 param_2 = 0);
    void FUN_00228388(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_002283a8(u64 param_1 = 0);
    u16 FUN_002283c8(u32 param_1 = 0, u16 * param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    void FUN_002285a8(s32 param_1 = 0, u64 param_2 = 0);
    u64 FUN_00228648(u32 param_1 = 0, u64 param_2 = 0, u16 param_3 = 0, u32 * param_4 = 0, u32 * param_5 = 0, u32 param_6 = 0);
}

#ifdef NON_MATCHING
void FUN_002161f8(s32 param_1, u64 param_2)
{
  s16 sVar1;
  u32 uVar2;
  s64 lVar3;
  u64 uVar4;
  s32 iVar5;
  
  iVar5 = (s32)param_2;
  if ((*(u64 *)(iVar5 + 0x1d8) & 1) != 0) {
    lVar3 = FUN_0020c310(param_2);
    if (lVar3 == 0) {
      sVar1 = *(s16 *)(param_1 + 0x30);
    }
    else {
      FUN_001f0e48(param_2);
      uVar4 = FUN_0023ac08(param_2);
      FUN_001d0198(param_2,uVar4,0);
      sVar1 = *(s16 *)(param_1 + 0x30);
    }
    lVar3 = 0;
    if (sVar1 == 0xeb) {
      uVar2 = *(u32 *)(iVar5 + 0x50);
      uVar4 = 0xec;
    }
    else {
      if (sVar1 != 0xf2) {
        if ((sVar1 == 0xee) || (sVar1 == 0xf0)) {
          lVar3 = FUN_00215928(param_2,*(u32 *)(iVar5 + 0x50),0x3b,0xed);
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        else {
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        if ((sVar1 == 0xef) || (sVar1 == 0xf1)) {
          lVar3 = FUN_00215928(param_2,*(u32 *)(iVar5 + 0x50),0x3b,0xec);
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        else {
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        if ((sVar1 == 0xf5) || (sVar1 == 0xf7)) {
          lVar3 = FUN_00215928(param_2,*(u32 *)(iVar5 + 0x50),0x3b,0xf4);
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        else {
          sVar1 = *(s16 *)(param_1 + 0x30);
        }
        if ((sVar1 == 0xf6) || (sVar1 == 0xf8)) {
          lVar3 = FUN_00215928(param_2,*(u32 *)(iVar5 + 0x50),0x3b,0xf3);
        }
        if (lVar3 != 0) {
          *(u32 *)((s32)lVar3 + 0x2c) = 0;
        }
        *(u32 *)(param_1 + 0x24) = 0xc47a0000;
        return;
      }
      uVar2 = *(u32 *)(iVar5 + 0x50);
      uVar4 = 0xf3;
    }
    uVar4 = FUN_00215868(4.0f,param_2,uVar2,0x3b,uVar4);
    FUN_0018eb70(*(f32 *)(*(s32 *)((s32)uVar4 + 0x20) + 0x20) * 0.5f,uVar4);
    *(u32 *)((s32)uVar4 + 0x2c) = 0;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002161f8);
#endif
#ifdef NON_MATCHING
void FUN_002163b8(u64 param_1)
{
  bool bVar1;
  s32 iVar2;
  s32 iVar3;
  s64 lVar4;
  s32 iVar5;
  u64 uVar6;
  
  iVar5 = (s32)param_1;
  iVar3 = *(s32 *)(iVar5 + 0x480);
  if ((iVar3 != 0) && (*(s32 *)(iVar3 + 0x354) == 1)) {
    return;
  }
  uVar6 = *(u64 *)(iVar5 + 0x1d8) >> 3 & 1;
  if (iVar3 != 0) {
    if ((*(u64 *)(iVar3 + 0x260) & 0x1000000000000ULL) != 0) {
      uVar6 = 0;
    }
    lVar4 = FUN_003e9520(iVar3,param_1);
    if (lVar4 != 0) {
      uVar6 = 0;
    }
  }
  bVar1 = false;
  iVar2 = iVar5 + *(char *)(iVar5 + 0x789) * 0x1c + 0x574;
  iVar3 = *(s32 *)(iVar2 + 4);
  if (iVar2 != 0) {
    if ((((iVar3 != 0x18) && (iVar3 != 0x19)) && (iVar3 != 0x1a)) && (iVar3 != 0x1b)) {
      uVar6 = 0;
      goto LAB_00216460;
    }
    bVar1 = true;
  }
  if (!bVar1) {
    uVar6 = 0;
  }
LAB_00216460:
  FUN_001effb0(param_1);
  lVar4 = FUN_00218b38(param_1);
  if (lVar4 == 0) {
    uVar6 = 0;
  }
  if (uVar6 == 0) {
    if ((*(u64 *)(iVar5 + 0x1d8) & 1) != 0) {
      FUN_00217950(param_1);
    }
  }
  else {
    FUN_00218b38(param_1);
    FUN_00218b38(param_1);
    FUN_00218b38(param_1);
    if ((*(u64 *)(iVar5 + 0x1d8) & 1) == 0) {
      FUN_00216a10(param_1);
      iVar3 = *(s32 *)(iVar5 + 0x480);
    }
    else {
      iVar3 = *(s32 *)(iVar5 + 0x480);
    }
    if (*(s32 *)(iVar3 + 0x354) == 6) {
      iVar3 = FUN_00218b38(param_1);
      FUN_00217188(param_1,(f32*)(iVar3 + 0x30));
    }
    else if (*(s32 *)(iVar3 + 0x354) == 9) {
      iVar3 = FUN_00218b38(param_1);
      FUN_002175e8(param_1,(f32*)(iVar3 + 0x30));
    }
    else {
      iVar3 = FUN_00218b38(param_1);
      FUN_00216b60(param_1,(f32*)(iVar3 + 0x30));
    }
    lVar4 = FUN_0020c310(param_1);
    if (lVar4 == 0) {
      FUN_00216768(param_1);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002163b8);
#endif
#ifdef NON_MATCHING
void FUN_00216560(u64 param_1)
{
  u32 uVar1;
  s32 *piVar2;
  u64 *puVar3;
  s64 lVar4;
  u64 *puVar5;
  u64 *puVar6;
  u64 uVar7;
  u64 uVar8;
  u64 uVar9;
  s32 *piVar10;
  s32 aiStack_70 [2];
  u64 auStack_68 [4];
  u32 auStack_48 [10];
  
  piVar10 = aiStack_70;
  piVar2 = aiStack_70;
  puVar3 = D_004ABFD0;
  do {
    puVar6 = puVar3;
    puVar5 = (u64 *)piVar2;
    uVar7 = puVar6[1];
    uVar8 = puVar6[2];
    uVar9 = puVar6[3];
    *puVar5 = *puVar6;
    puVar5[1] = uVar7;
    puVar5[2] = uVar8;
    puVar5[3] = uVar9;
    piVar2 = (s32 *)(puVar5 + 4);
    puVar3 = puVar6 + 4;
  } while (puVar6 + 4 != (u64*)D_004AC010);
  uVar1 = *(u32 *)(puVar6 + 5);
  puVar5[4] = *(u64*)D_004AC010;
  *(u32 *)(puVar5 + 5) = uVar1;
  if (aiStack_70[0] != 0xad) {
    uVar1 = *(u32 *)((s32)param_1 + 0x50);
    while( true ) {
      lVar4 = FUN_002159a8(param_1,uVar1,*piVar10);
      if (lVar4 != 0) {
        FUN_0018ed00(lVar4);
      }
      piVar10 = piVar10 + 1;
      if (*piVar10 == 0xad) break;
      uVar1 = *(u32 *)((s32)param_1 + 0x50);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216560);
#endif
#ifdef NON_MATCHING
u32 FUN_00216690(u64 param_1)
{
  u32 uVar1;
  s64 lVar2;
  s32 iVar3;
  
  iVar3 = (s32)param_1;
  if (*(u32 *)(iVar3 + 0x6d4) == 0) {
    if (*(u32 *)(iVar3 + 0x6d0) == 0) {
      uVar1 = FUN_00408058();
      lVar2 = FUN_00443bc8(uVar1,2);
      if ((lVar2 << 1) >> 0x20 == 0) {
        *(u32 *)(iVar3 + 0x6d4) = 1;
      }
      else {
        *(u32 *)(iVar3 + 0x6d0) = 1;
      }
    }
    else {
      if (D_004CD104 <= *(u32 *)(iVar3 + 0x6d0)) {
        return 0;
      }
      uVar1 = FUN_00408058();
      lVar2 = FUN_00443bc8(uVar1,500);
      FUN_00203ba0(param_1,(s32)((u64)(lVar2 << 1) >> 0x20) + 500);
      *(u32 *)(iVar3 + 0x6d0) = 0;
    }
    uVar1 = 0;
  }
  else {
    if (*(u32 *)(iVar3 + 0x6d4) < D_004CD104) {
      FUN_00203a98(param_1,500);
      *(u32 *)(iVar3 + 0x6d4) = 0;
    }
    uVar1 = 1;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216690);
#endif
#ifdef NON_MATCHING
void FUN_00216768(u64 param_1)
{
  u32 uVar1;
  s32 iVar2;
  s32 iVar3;
  s64 lVar4;
  s64 lVar5;
  s64 lVar6;
  u64 uVar7;
  s32 iVar8;
  s32 iVar9;
  u32 uStack_40;
  u32 uStack_3c;
  u32 uStack_38;
  u32 uStack_34;
  
  iVar9 = (s32)param_1;
  lVar4 = FUN_002159a8(param_1,*(u32 *)(iVar9 + 0x50),0xeb);
  if (lVar4 == 0) {
    uVar1 = *(u32 *)(iVar9 + 0x50);
  }
  else {
    if ((*(u32 *)((s32)lVar4 + 8) & 1) != 0) {
      return;
    }
    uVar1 = *(u32 *)(iVar9 + 0x50);
  }
  lVar4 = FUN_002159a8(param_1,uVar1,0xf2);
  if ((lVar4 == 0) || ((*(u32 *)((s32)lVar4 + 8) & 1) == 0)) {
    lVar4 = FUN_00216690(param_1);
    lVar5 = FUN_00407120(*(u32 *)(*(char *)(iVar9 + 0x789) * 0x1c + iVar9 + 0x578));
    if (lVar5 != 0) {
      lVar6 = FUN_00218b38(param_1);
      iVar8 = (s32)lVar5;
      if (lVar6 != 0) {
        uStack_40 = *(u32 *)(iVar8 + 0x30);
        uStack_3c = *(u32 *)(iVar8 + 0x34);
        uStack_38 = *(u32 *)(iVar8 + 0x38);
        uStack_34 = *(u32 *)(iVar8 + 0x3c);
        uVar7 = FUN_0019b478(*(u32 *)(iVar9 + 0x50));
        iVar2 = FUN_0024e880(uVar7,*(u32 *)(*(s32 *)(iVar9 + 0x2d4) + 0x14));
        iVar3 = FUN_0024e878(uVar7);
        iVar8 = *(s32 *)(iVar9 + 0x5c);
        uVar7 = FUN_00218b38(param_1);
        (*(u64 (*)(...))*(u32*)(iVar8 + 0x7c))(param_1,uVar7);
        if (lVar4 != 0) {
          FUN_00175338(&uStack_40,&uStack_40,1,iVar3 + iVar2 * 0x40);
          FUN_002c0f98(iVar9 + *(char *)(iVar9 + 0x789) * 0x1c + 0x574,param_1,&uStack_40);
        }
        (**(u64 (**)(...))(*(s32 *)(iVar9 + 0x5c) + 0x7c))(param_1,0);
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216768);
#endif
#ifdef NON_MATCHING
void FUN_002168e8(u64 param_1, u64 param_2)
{
  s32 iVar1;
  s32 iVar2;
  s64 lVar3;
  s64 lVar4;
  u64 uVar5;
  s32 iVar6;
  f32 uStack_50;
  f32 uStack_4c;
  f32 uStack_48;
  u32 uStack_44;
  
  lVar3 = FUN_00216690();
  iVar6 = (s32)param_1;
  lVar4 = FUN_00407120(*(u32 *)(*(char *)(iVar6 + 0x789) * 0x1c + iVar6 + 0x578));
  if (lVar4 != 0) {
    iVar1 = (s32)lVar4;
    uStack_50 = *(u32 *)(iVar1 + 0x30);
    uStack_4c = *(u32 *)(iVar1 + 0x34);
    uStack_48 = *(u32 *)(iVar1 + 0x38);
    uStack_44 = *(u32 *)(iVar1 + 0x3c);
    uVar5 = FUN_0019b478(*(u32 *)(iVar6 + 0x50));
    iVar1 = FUN_0024e880(uVar5,*(u32 *)(*(s32 *)(iVar6 + 0x2d4) + 0x14));
    iVar2 = FUN_0024e878(uVar5);
    (**(u64 (**)(...))(*(s32 *)(iVar6 + 0x5c) + 0x7c))(param_1,param_2);
    if (lVar3 != 0) {
      FUN_00175338(&uStack_50,&uStack_50,1,iVar2 + iVar1 * 0x40);
      FUN_002c0f98(iVar6 + *(char *)(iVar6 + 0x789) * 0x1c + 0x574,param_1,&uStack_50);
    }
    (**(u64 (**)(...))(*(s32 *)(iVar6 + 0x5c) + 0x7c))(param_1,0);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002168e8);
#endif
#ifdef NON_MATCHING
void FUN_00216a10(s64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  u64 uVar3;
  u64 uVar4;
  s32 iVar5;
  
  FUN_00219418(param_1,0);
  iVar5 = (s32)param_1;
  iVar1 = *(s32 *)(*(s32 *)(iVar5 + 0x480) + 0x354);
  if (iVar1 == 6) goto LAB_00216b08;
  if (iVar1 == 9) {
    FUN_00178770(*(u32 *)(iVar5 + 0x50),0);
    lVar2 = FUN_00215928(param_1,*(u32 *)(iVar5 + 0x50),0x3b,0xf9);
    if (lVar2 != 0) {
      *(u32 *)((s32)lVar2 + 8) = *(u32 *)((s32)lVar2 + 8) & 0xfffffffe;
    }
    goto LAB_00216b08;
  }
  lVar2 = FUN_003f3968(*(s32 *)(iVar5 + 0x480),1);
  if (lVar2 == param_1) {
    uVar4 = *(u64 *)(iVar5 + 0x1d0);
LAB_00216aa4:
    *(u64 *)(iVar5 + 0x1d0) = uVar4 | 0x8000000000000000ULL;
    uVar3 = FUN_00215928(param_1,*(u32 *)(iVar5 + 0x50),0x3b,0xf2);
  }
  else {
    lVar2 = FUN_003f3968(*(u32 *)(iVar5 + 0x480),3);
    uVar4 = *(u64 *)(iVar5 + 0x1d0);
    if (lVar2 == param_1) goto LAB_00216aa4;
    *(u64 *)(iVar5 + 0x1d0) = uVar4 & 0x7fffffffffffffffULL;
    uVar3 = FUN_00215928(param_1,*(u32 *)(iVar5 + 0x50),0x3b,0xeb);
  }
  FUN_0018ece8(uVar3,0x2161f8,param_1);
LAB_00216b08:
  uVar4 = *(u64 *)(iVar5 + 0x1d8);
  *(u64 *)(iVar5 + 0x1d8) = uVar4 | 1;
  if (*(s64 *)(iVar5 + 0x1d0) < 0) {
    uVar4 = uVar4 | 3;
  }
  else {
    uVar4 = uVar4 & 0xfffffffffffffffdULL | 1;
  }
  *(u64 *)(iVar5 + 0x1d8) = uVar4;
  *(u32 *)(iVar5 + 0x6d4) = 0;
  *(u32 *)(iVar5 + 0x6d0) = 0;
  *(u64 *)(iVar5 + 0x1d8) = *(u64 *)(iVar5 + 0x1d8) | 4;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216a10);
#endif
#ifdef NON_MATCHING
void FUN_00216b60(u64 param_1, f32 * param_2)
{
  f32 *pfVar1;
  u32 uVar2;
  s64 lVar3;
  s64 lVar4;
  u64 uVar5;
  u64 uVar6;
  s32 iVar7;
  u64 uVar8;
  u64 uVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fStack_d0;
  f32 fStack_cc;
  f32 fStack_c8;
  
  fVar13 = *param_2;
  fVar11 = param_2[1];
  fVar10 = param_2[2];
  iVar7 = (s32)param_1;
  lVar3 = FUN_002159a8(param_1,*(u32 *)(iVar7 + 0x50),0xeb);
  if ((lVar3 != 0) && ((*(u32 *)((s32)lVar3 + 8) & 1) != 0)) {
    return;
  }
  pfVar1 = *(f32 **)(iVar7 + 0x480);
  fStack_d0 = *pfVar1 * fVar13 + pfVar1[1] * fVar11 + pfVar1[2] * fVar10 +
              -(*pfVar1 * pfVar1[0xc] + 0.0f + pfVar1[1] * pfVar1[0xd] + pfVar1[2] * pfVar1[0xe]);
  fStack_cc = pfVar1[4] * fVar13 + pfVar1[5] * fVar11 + pfVar1[6] * fVar10 +
              -(pfVar1[4] * pfVar1[0xc] + 0.0f + pfVar1[5] * pfVar1[0xd] + pfVar1[6] * pfVar1[0xe]);
  fStack_c8 = pfVar1[8] * fVar13 + pfVar1[9] * fVar11 + pfVar1[10] * fVar10 +
              -(pfVar1[8] * pfVar1[0xc] + 0.0f + pfVar1[9] * pfVar1[0xd] + pfVar1[10] * pfVar1[0xe]);
  fVar10 = fStack_d0 * fStack_d0 + fStack_cc * fStack_cc + fStack_c8 * fStack_c8;
  if (fVar10 <= 0.0f) {
    fStack_d0 = 1.0f;
  }
  else {
    fVar10 = 1.0f / sqrtf(fVar10);
    fStack_c8 = fStack_c8 * fVar10;
    fStack_d0 = fStack_d0 * fVar10;
    fStack_cc = fStack_cc * fVar10;
  }
  fVar10 = fStack_d0 * 0.0f + fStack_cc * 1.0f + fStack_c8 * 0.0f;
  uVar9 = (u64)(fStack_d0 < 0.0f);
  uVar8 = (u64)(0.0f <= fVar10);
  lVar3 = 2;
  if (*(s64 *)(iVar7 + 0x1d0) < 0) {
    if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
      if (uVar9 == 1) {
        lVar3 = 0xf6;
        if (uVar8 != 0) {
          lVar3 = 0xf8;
        }
      }
      else {
LAB_00216fd0:
        if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
          uVar2 = *(u32 *)(iVar7 + 0x50);
          uVar6 = 0xf4;
        }
        else {
          uVar2 = *(u32 *)(iVar7 + 0x50);
          uVar6 = 0xf3;
        }
        lVar4 = FUN_002159a8(param_1,uVar2,uVar6);
        if (lVar4 != 0) {
          fVar11 = -1.2f;
          fVar13 = 1.2f;
          if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
            fVar11 = -1.4f;
            fVar13 = 1.1f;
          }
          fVar12 = fVar11;
          if (fVar11 <= fVar10) {
            fVar12 = (f32)((s32)fVar10 * (u32)(fVar10 < fVar13) |
                            (s32)fVar13 * (u32)(fVar10 >= fVar13));
          }
          FUN_0018eb70(*(f32 *)(*(s32 *)((s32)lVar4 + 0x20) + 0x20) *
                       (1.0f - (fVar12 - fVar11) / (fVar13 - fVar11)));
        }
      }
    }
    else {
      if (uVar9 != 0) goto LAB_00216fd0;
      lVar3 = 0xf5;
      if (uVar8 != 0) {
        lVar3 = 0xf7;
      }
    }
  }
  else if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
    if (uVar9 != 1) goto LAB_00216ed0;
    lVar3 = 0xee;
    if (uVar8 != 0) {
      lVar3 = 0xf0;
    }
  }
  else if (uVar9 == 0) {
    lVar3 = 0xef;
    if (uVar8 != 0) {
      lVar3 = 0xf1;
    }
  }
  else {
LAB_00216ed0:
    if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
      uVar2 = *(u32 *)(iVar7 + 0x50);
      uVar6 = 0xec;
    }
    else {
      uVar2 = *(u32 *)(iVar7 + 0x50);
      uVar6 = 0xed;
    }
    lVar4 = FUN_002159a8(param_1,uVar2,uVar6);
    if (lVar4 != 0) {
      fVar11 = -1.2f;
      fVar13 = 1.2f;
      if ((*(u64 *)(iVar7 + 0x1d8) & 2) == 0) {
        fVar11 = -1.4f;
        fVar13 = 1.1f;
      }
      fVar12 = fVar11;
      if (fVar11 <= fVar10) {
        fVar12 = (f32)((s32)fVar10 * (u32)(fVar10 < fVar13) |
                        (s32)fVar13 * (u32)(fVar10 >= fVar13));
      }
      FUN_0018eb70(*(f32 *)(*(s32 *)((s32)lVar4 + 0x20) + 0x20) *
                   (1.0f - (fVar12 - fVar11) / (fVar13 - fVar11)));
    }
  }
  if (lVar3 != 2) {
    lVar4 = FUN_002159a8(param_1,*(u32 *)(iVar7 + 0x50),lVar3);
    if (lVar4 != 0) {
      uVar5 = *(u64 *)(iVar7 + 0x1d8);
      goto LAB_00217110;
    }
    *(u32 *)(iVar7 + 0x35c) = *(u32 *)(iVar7 + 0x35c) & 0xfffffffb;
    FUN_001f0e48(param_1);
    FUN_001f13d0(param_1);
    FUN_00178770(*(u32 *)(iVar7 + 0x50),0);
    uVar6 = FUN_00215928(param_1,*(u32 *)(iVar7 + 0x50),0x3b,lVar3);
    *(u32 *)((s32)uVar6 + 0x2c) = 0x3f19999a;
    FUN_0018ece8(uVar6,0x2161f8,param_1);
  }
  uVar5 = *(u64 *)(iVar7 + 0x1d8);
LAB_00217110:
  *(u64 *)(iVar7 + 0x1d8) = uVar5 & 0xfffffffffffffff9ULL | uVar9 << 1 | uVar8 << 2;
  *(u64 *)(iVar7 + 0x1c8) = *(u64 *)(iVar7 + 0x1c8) & 0xfffffffffffffeffULL;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216b60);
#endif
#ifdef NON_MATCHING
void FUN_00217188(u64 param_1, f32 * param_2)
{
  f32 *pfVar1;
  s32 iVar2;
  s64 lVar3;
  u64 uVar4;
  u64 uVar5;
  s32 iVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fStack_b0;
  f32 fStack_ac;
  f32 fStack_a8;
  
  fVar9 = *param_2;
  fVar7 = param_2[1];
  fVar8 = param_2[2];
  iVar6 = (s32)param_1;
  pfVar1 = *(f32 **)(iVar6 + 0x480);
  fStack_b0 = *pfVar1 * fVar9 + pfVar1[1] * fVar7 + pfVar1[2] * fVar8 +
              -(*pfVar1 * pfVar1[0xc] + 0.0f + pfVar1[1] * pfVar1[0xd] + pfVar1[2] * pfVar1[0xe]);
  fStack_ac = pfVar1[4] * fVar9 + pfVar1[5] * fVar7 + pfVar1[6] * fVar8 +
              -(pfVar1[4] * pfVar1[0xc] + 0.0f + pfVar1[5] * pfVar1[0xd] + pfVar1[6] * pfVar1[0xe]);
  fStack_a8 = pfVar1[8] * fVar9 + pfVar1[9] * fVar7 + pfVar1[10] * fVar8 +
              -(pfVar1[8] * pfVar1[0xc] + 0.0f + pfVar1[9] * pfVar1[0xd] + pfVar1[10] * pfVar1[0xe]);
  fVar7 = fStack_b0 * fStack_b0 + fStack_ac * fStack_ac + fStack_a8 * fStack_a8;
  if (fVar7 <= 0.0f) {
    fStack_b0 = 1.0f;
  }
  else {
    fVar7 = 1.0f / sqrtf(fVar7);
    fStack_a8 = fStack_a8 * fVar7;
    fStack_b0 = fStack_b0 * fVar7;
    fStack_ac = fStack_ac * fVar7;
  }
  if (fStack_b0 * 0.0f + fStack_ac * 1.0f + fStack_a8 * 0.0f < 0.5f) {
    if (fStack_b0 < 0.0f) {
      lVar3 = FUN_002159a8(param_1,*(u32 *)(iVar6 + 0x50),0xc9);
      if (lVar3 == 0) {
        iVar2 = *(s32 *)(iVar6 + 0x480);
      }
      else {
        if (0.0f <= *(f32 *)((s32)lVar3 + 0x24)) {
          uVar5 = *(u64 *)(iVar6 + 0x1c8);
          goto LAB_002175a4;
        }
        iVar2 = *(s32 *)(iVar6 + 0x480);
      }
      uVar4 = (**(u64 (**)(...))(*(s32 *)(iVar2 + 0x5c) + 0xc0))();
      FUN_00215868(8.0f,param_1,*(u32 *)(iVar6 + 0x50),uVar4,0xc9);
      uVar5 = *(u64 *)(iVar6 + 0x1c8);
    }
    else {
      lVar3 = FUN_002159a8(param_1,*(u32 *)(iVar6 + 0x50),0xca);
      if (lVar3 == 0) {
        iVar2 = *(s32 *)(iVar6 + 0x480);
      }
      else {
        if (0.0f <= *(f32 *)((s32)lVar3 + 0x24)) {
          uVar5 = *(u64 *)(iVar6 + 0x1c8);
          goto LAB_002175a4;
        }
        iVar2 = *(s32 *)(iVar6 + 0x480);
      }
      uVar4 = (**(u64 (**)(...))(*(s32 *)(iVar2 + 0x5c) + 0xc0))();
      FUN_00215868(8.0f,param_1,*(u32 *)(iVar6 + 0x50),uVar4,0xca);
      uVar5 = *(u64 *)(iVar6 + 0x1c8);
    }
  }
  else {
    lVar3 = FUN_002159a8(param_1,*(u32 *)(iVar6 + 0x50),0xcb);
    if (lVar3 == 0) {
      iVar2 = *(s32 *)(iVar6 + 0x480);
    }
    else {
      if (0.0f <= *(f32 *)((s32)lVar3 + 0x24)) {
        uVar5 = *(u64 *)(iVar6 + 0x1c8);
        goto LAB_002175a4;
      }
      iVar2 = *(s32 *)(iVar6 + 0x480);
    }
    uVar4 = (**(u64 (**)(...))(*(s32 *)(iVar2 + 0x5c) + 0xc0))();
    FUN_00215868(8.0f,param_1,*(u32 *)(iVar6 + 0x50),uVar4,0xcb);
    uVar5 = *(u64 *)(iVar6 + 0x1c8);
  }
LAB_002175a4:
  *(u64 *)(iVar6 + 0x1c8) = uVar5 | 0x100;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217188);
#endif
#ifdef NON_MATCHING
void FUN_002175e8(u64 param_1, f32 * param_2)
{
  f32 *pfVar1;
  s64 lVar2;
  f32 fVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fStack_b0;
  f32 fStack_ac;
  f32 fStack_a8;
  
  fVar5 = *param_2;
  fVar3 = param_2[1];
  fVar4 = param_2[2];
  pfVar1 = *(f32 **)((s32)param_1 + 0x480);
  fStack_b0 = *pfVar1 * fVar5 + pfVar1[1] * fVar3 + pfVar1[2] * fVar4 +
              -(*pfVar1 * pfVar1[0xc] + 0.0f + pfVar1[1] * pfVar1[0xd] + pfVar1[2] * pfVar1[0xe]);
  fStack_ac = pfVar1[4] * fVar5 + pfVar1[5] * fVar3 + pfVar1[6] * fVar4 +
              -(pfVar1[4] * pfVar1[0xc] + 0.0f + pfVar1[5] * pfVar1[0xd] + pfVar1[6] * pfVar1[0xe]);
  fStack_a8 = pfVar1[8] * fVar5 + pfVar1[9] * fVar3 + pfVar1[10] * fVar4 +
              -(pfVar1[8] * pfVar1[0xc] + 0.0f + pfVar1[9] * pfVar1[0xd] + pfVar1[10] * pfVar1[0xe]);
  fVar3 = fStack_b0 * fStack_b0 + fStack_ac * fStack_ac + fStack_a8 * fStack_a8;
  if (fVar3 <= 0.0f) {
    fStack_b0 = 1.0f;
  }
  else {
    fVar3 = 1.0f / sqrtf(fVar3);
    fStack_a8 = fStack_a8 * fVar3;
    fStack_b0 = fStack_b0 * fVar3;
    fStack_ac = fStack_ac * fVar3;
  }
  fVar3 = 1.0f;
  lVar2 = FUN_002159a8(param_1,*(u32 *)((s32)param_1 + 0x50),0xf9);
  if (((lVar2 != 0) && ((*(u32 *)((s32)lVar2 + 8) & 1) == 0)) &&
     (fStack_b0 * 0.0f + fStack_ac * 1.0f + fStack_a8 * 0.0f <= 0.0f)) {
    FUN_0018eb70((fStack_b0 + fVar3) * 0.5f * *(f32 *)(*(s32 *)((s32)lVar2 + 0x20) + 0x20));
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002175e8);
#endif
#ifdef NON_MATCHING
void FUN_00217950(u64 param_1)
{
  s32 iVar1;
  u32 uVar2;
  s64 lVar3;
  s64 lVar4;
  s64 lVar5;
  u64 uVar6;
  u64 uVar7;
  s32 iVar8;
  
  iVar8 = (s32)param_1;
  iVar1 = *(s32 *)(*(s32 *)(iVar8 + 0x480) + 0x354);
  if (iVar1 != 9) {
    if (iVar1 == 6) {
      lVar3 = FUN_002159a8(param_1,*(u32 *)(iVar8 + 0x50),0xcb);
      lVar4 = FUN_002159a8(param_1,*(u32 *)(iVar8 + 0x50),0xc9);
      lVar5 = FUN_002159a8(param_1,*(u32 *)(iVar8 + 0x50),0xca);
      if (lVar3 != 0) {
        *(u32 *)((s32)lVar3 + 0x24) = 0xc47a0000;
      }
      if (lVar4 != 0) {
        *(u32 *)((s32)lVar4 + 0x24) = 0xc47a0000;
      }
      if (lVar5 == 0) {
        iVar1 = *(s32 *)(iVar8 + 0x480);
      }
      else {
        *(u32 *)((s32)lVar5 + 0x24) = 0xc47a0000;
        iVar1 = *(s32 *)(iVar8 + 0x480);
      }
      uVar2 = *(u32 *)(iVar8 + 0x50);
      uVar6 = (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x5c) + 0xc0))();
      FUN_00215868(1.0f,param_1,uVar2,uVar6,0xcc);
      uVar7 = *(u64 *)(iVar8 + 0x1d8);
      goto LAB_00217a54;
    }
    FUN_00215868(4.0f,param_1,*(u32 *)(iVar8 + 0x50),0,99);
  }
  uVar7 = *(u64 *)(iVar8 + 0x1d8);
LAB_00217a54:
  *(u64 *)(iVar8 + 0x1d8) = uVar7 & 0xfffffffffffffffeULL;
  *(u64 *)(iVar8 + 0x1c8) = *(u64 *)(iVar8 + 0x1c8) & 0xfffffffffffffeffULL;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217950);
#endif
#ifdef NON_MATCHING
u32 FUN_00217a88(s32 param_1)
{
  u32 uVar1;
  u64 uVar2;
  s64 lVar3;
  
  if (*(s32 *)(param_1 + 0x480) == 0) {
    uVar2 = *(u64 *)(param_1 + 0x1d8);
  }
  else {
    if ((*(u64 *)(*(s32 *)(param_1 + 0x480) + 0x260) & 0x1000000000000ULL) != 0) {
      return 0;
    }
    uVar2 = *(u64 *)(param_1 + 0x1d8);
  }
  if ((uVar2 & 8) == 0) {
    uVar1 = 0;
  }
  else if (*(s32 *)(param_1 + 0x480) == 0) {
    uVar1 = 0;
  }
  else {
    lVar3 = FUN_003e9418();
    uVar1 = 1;
    if (lVar3 == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217a88);
#endif
#ifdef NON_MATCHING
void FUN_00217af8(u64 param_1, s64 param_2, s64 param_3)
{
  s32 iVar1;
  u64 uVar2;
  s64 lVar3;
  f32 *pfVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fStack_50;
  f32 fStack_4c;
  
  pfVar4 = (f32 *)param_1;
  if ((*(u64 *)(pfVar4 + 0x76) & 0x100000000ULL) == 0) {
    FUN_00178750(((u32*)pfVar4)[0x14]);
    if (D_0048F048 == 0) {
      FUN_0046fe00();
    }
    uVar2 = FUN_00224fd0(D_0048F048,((u32*)pfVar4)[0x14],0x59,0x19e);
    FUN_00219418(param_1,uVar2);
    *(u64 *)(pfVar4 + 0x76) = *(u64 *)(pfVar4 + 0x76) | 0x100000000ULL;
  }
  if (param_3 == 0) {
    lVar3 = FUN_00219438(param_1);
    if ((lVar3 != 0) && (iVar1 = FUN_00219438(param_1), *(s16 *)(iVar1 + 0x30) == 0x19d)) {
      iVar1 = FUN_00219438(param_1);
      *(u32 *)(iVar1 + 0x24) = 0xc47a0000;
      if (D_0048F048 == 0) {
        FUN_0046fe00(0);
      }
      uVar2 = FUN_00225148(1.0f,D_0048F048,((u32*)pfVar4)[0x14],0x59,0x19e);
      FUN_00219418(param_1,uVar2);
    }
  }
  else {
    iVar1 = (s32)param_2;
    if (param_2 != 0) {
      fStack_50 = *(f32 *)(iVar1 + 0x30) - pfVar4[0xc];
      fStack_4c = *(f32 *)(iVar1 + 0x34) - pfVar4[0xd];
      fVar9 = *(f32 *)(iVar1 + 0x38) - pfVar4[0xe];
      fVar9 = fStack_50 * fStack_50 + fStack_4c * fStack_4c + fVar9 * fVar9;
      if (fVar9 <= 0.0f) {
        fStack_50 = 1.0f;
      }
      else {
        fVar9 = 1.0f / sqrtf(fVar9);
        fStack_50 = fStack_50 * fVar9;
        fStack_4c = fStack_4c * fVar9;
      }
      lVar3 = FUN_00219438(param_1);
      if ((lVar3 != 0) && (iVar1 = FUN_00219438(param_1), *(s16 *)(iVar1 + 0x30) == 0x19e)) {
        iVar1 = FUN_00219438(param_1);
        *(u32 *)(iVar1 + 0x24) = 0xc47a0000;
      }
      if (D_0048F048 == 0) {
        FUN_0046fe00();
      }
      fVar9 = 1.0f;
      uVar2 = FUN_00225148(1.0f,D_0048F048,((u32*)pfVar4)[0x14],0x59,0x19d);
      FUN_00219418(param_1,uVar2);
      lVar3 = FUN_00219438(param_1);
      if (lVar3 != 0) {
        fVar5 = *pfVar4;
        fVar8 = pfVar4[1];
        fVar6 = pfVar4[2];
        iVar1 = FUN_00219438(param_1);
        fVar7 = *(f32 *)(*(s32 *)(iVar1 + 0x20) + 0x20);
        iVar1 = FUN_00219438(param_1);
        fVar10 = *(f32 *)(iVar1 + 0x28);
        uVar2 = FUN_00219438(param_1);
        FUN_0018eb70(fVar10 + ((fStack_50 * fVar5 + fStack_4c * fVar8 + fVar6 * 0.0f + fVar9) * 0.5f *
                               fVar7 - fVar10) * 0.1f,uVar2);
        iVar1 = FUN_00219438(param_1);
        *(u32 *)(iVar1 + 8) = *(u32 *)(iVar1 + 8) & 0xfffffffe;
      }
      if (0.0f < fStack_50 * pfVar4[4] + fStack_4c * pfVar4[5] + pfVar4[6] * 0.0f) {
        FUN_002168e8(param_1,param_2);
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217af8);
#endif
#ifdef NON_MATCHING
u64 FUN_00217e58(u64 param_1, s32 param_2)
{
  f32 *pfVar1;
  f32 *pfVar2;
  f32 fVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fVar14;
  f32 fVar15;
  
  pfVar2 = (f32 *)param_1;
  pfVar1 = *(f32 **)(param_2 + 0x1c0);
  if (pfVar1 == (f32 *)0x0) {
    *pfVar2 = *(f32 *)(param_2 + 0x1b0);
    pfVar2[1] = *(f32 *)(param_2 + 0x1b4);
    pfVar2[2] = *(f32 *)(param_2 + 0x1b8);
    pfVar2[3] = *(f32 *)(param_2 + 0x1bc);
  }
  else {
    fVar14 = *(f32 *)(param_2 + 0x1b0);
    fVar11 = *(f32 *)(param_2 + 0x1b4);
    fVar7 = pfVar1[1];
    fVar8 = pfVar1[5];
    fVar5 = *(f32 *)(param_2 + 0x1b8);
    fVar3 = pfVar1[9];
    fVar12 = *(f32 *)(param_2 + 0x1b4);
    fVar6 = pfVar1[2];
    fVar9 = pfVar1[6];
    fVar15 = *(f32 *)(param_2 + 0x1b8);
    fVar4 = pfVar1[10];
    fVar10 = pfVar1[0xe];
    fVar13 = pfVar1[0xd];
    *pfVar2 = *pfVar1 * fVar14 + pfVar1[4] * *(f32 *)(param_2 + 0x1b4) +
              pfVar1[8] * *(f32 *)(param_2 + 0x1b8) + pfVar1[0xc];
    pfVar2[2] = fVar6 * fVar14 + fVar9 * fVar12 + fVar4 * fVar15 + fVar10;
    pfVar2[1] = fVar7 * fVar14 + fVar8 * fVar11 + fVar3 * fVar5 + fVar13;
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217e58);
#endif
#ifdef NON_MATCHING
void FUN_00217f60(s32 param_1, s64 param_2, f32 * param_3)
{
  s32 iVar1;
  f32 *pfVar2;
  f32 fVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  u32 uStack_34;
  u32 uStack_24;
  
  if (*(s32 *)(param_1 + 0x1c0) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x1c0),param_1 + 0x1c0);
  }
  *(s32 *)(param_1 + 0x1c0) = (s32)param_2;
  if (param_2 == 0) {
    *(f32 *)(param_1 + 0x1b0) = *param_3;
    *(f32 *)(param_1 + 0x1b4) = param_3[1];
    *(f32 *)(param_1 + 0x1b8) = param_3[2];
    *(f32 *)(param_1 + 0x1bc) = param_3[3];
    *(u32 *)(param_1 + 0x1c0) = 0;
  }
  else {
    FUN_0036d480(param_2,param_1 + 0x1c0);
    iVar1 = *(s32 *)(param_1 + 0x1c0);
    fVar3 = param_3[2] - *(f32 *)(iVar1 + 0x38);
    fVar6 = param_3[1] - *(f32 *)(iVar1 + 0x34);
    *(f32 *)(param_1 + 0x1b0) = *param_3 - *(f32 *)(iVar1 + 0x30);
    *(f32 *)(param_1 + 0x1b4) = fVar6;
    *(f32 *)(param_1 + 0x1b8) = fVar3;
    *(u32 *)(param_1 + 0x1bc) = uStack_34;
    pfVar2 = *(f32 **)(param_1 + 0x1c0);
    fVar11 = *(f32 *)(param_1 + 0x1b0);
    fVar10 = pfVar2[4];
    fVar8 = pfVar2[5];
    fVar4 = pfVar2[6];
    fVar5 = pfVar2[8];
    fVar7 = pfVar2[9];
    fVar12 = *(f32 *)(param_1 + 0x1b4);
    fVar9 = pfVar2[10];
    *(f32 *)(param_1 + 0x1b0) = *pfVar2 * fVar11 + pfVar2[1] * fVar6 + pfVar2[2] * fVar3;
    *(f32 *)(param_1 + 0x1b4) =
         fVar10 * fVar11 + fVar8 * *(f32 *)(param_1 + 0x1b4) + fVar4 * *(f32 *)(param_1 + 0x1b8)
    ;
    *(f32 *)(param_1 + 0x1b8) =
         fVar5 * fVar11 + fVar7 * fVar12 + fVar9 * *(f32 *)(param_1 + 0x1b8);
    *(u32 *)(param_1 + 0x1bc) = uStack_24;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217f60);
#endif
#ifdef NON_MATCHING
void FUN_002180f0(u64 param_1, u64 param_2)
{
  f32 *pfVar1;
  s32 iVar2;
  f32 fVar3;
  f32 fStack_50;
  f32 fStack_4c;
  f32 fStack_48;
  f32 fStack_40;
  f32 fStack_3c;
  f32 fStack_38;
  f32 fStack_30;
  f32 fStack_2c;
  f32 fStack_28;
  u32 uStack_24;
  f32 fStack_20;
  f32 fStack_1c;
  f32 fStack_18;
  
  iVar2 = (s32)param_1;
  pfVar1 = *(f32 **)(iVar2 + 0x1c0);
  if (pfVar1 == (f32 *)0x0) {
    fStack_50 = *(f32 *)(iVar2 + 0x1b0);
    fStack_4c = *(f32 *)(iVar2 + 0x1b4);
    fStack_48 = *(f32 *)(iVar2 + 0x1b8);
  }
  else {
    fVar3 = *(f32 *)(iVar2 + 0x1b0);
    fStack_40 = *pfVar1 * fVar3 + pfVar1[4] * *(f32 *)(iVar2 + 0x1b4) +
                pfVar1[8] * *(f32 *)(iVar2 + 0x1b8);
    fStack_3c = pfVar1[1] * fVar3 + pfVar1[5] * *(f32 *)(iVar2 + 0x1b4) +
                pfVar1[9] * *(f32 *)(iVar2 + 0x1b8);
    fStack_38 = pfVar1[2] * fVar3 + pfVar1[6] * *(f32 *)(iVar2 + 0x1b4) +
                pfVar1[10] * *(f32 *)(iVar2 + 0x1b8);
    fStack_50 = fStack_40 + pfVar1[0xc];
    fStack_4c = fStack_3c + pfVar1[0xd];
    fStack_48 = fStack_38 + pfVar1[0xe];
    fStack_30 = fStack_40;
    fStack_2c = fStack_3c;
    fStack_28 = fStack_38;
  }
  FUN_001d8e20(param_1,&fStack_40,param_2);
  fStack_20 = fStack_40 - fStack_50;
  fStack_1c = fStack_3c - fStack_4c;
  fStack_18 = fStack_38 - fStack_48;
  fStack_30 = *(f32 *)(iVar2 + 0x30) - fStack_20;
  fStack_2c = *(f32 *)(iVar2 + 0x34) - fStack_1c;
  uStack_24 = *(u32 *)(iVar2 + 0x3c);
  fStack_28 = *(f32 *)(iVar2 + 0x38) - fStack_18;
  FUN_00472688(fStack_30,fStack_2c,fStack_28,param_1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002180f0);
#endif
#ifdef NON_MATCHING
void FUN_00218298(s32 param_1)
{
  f32 *pfVar1;
  f32 fVar2;
  f32 fStack_40;
  f32 fStack_3c;
  f32 fStack_38;
  
  pfVar1 = *(f32 **)(param_1 + 0x1c0);
  if (pfVar1 == (f32 *)0x0) {
    fStack_40 = *(f32 *)(param_1 + 0x1b0);
    fStack_3c = *(f32 *)(param_1 + 0x1b4);
    fStack_38 = *(f32 *)(param_1 + 0x1b8);
  }
  else {
    fVar2 = *(f32 *)(param_1 + 0x1b0);
    fStack_40 = *pfVar1 * fVar2 + pfVar1[4] * *(f32 *)(param_1 + 0x1b4) +
                pfVar1[8] * *(f32 *)(param_1 + 0x1b8) + pfVar1[0xc];
    fStack_3c = pfVar1[1] * fVar2 + pfVar1[5] * *(f32 *)(param_1 + 0x1b4) +
                pfVar1[9] * *(f32 *)(param_1 + 0x1b8) + pfVar1[0xd];
    fStack_38 = pfVar1[2] * fVar2 + pfVar1[6] * *(f32 *)(param_1 + 0x1b4) +
                pfVar1[10] * *(f32 *)(param_1 + 0x1b8) + pfVar1[0xe];
  }
  FUN_00472688(fStack_40,fStack_3c,fStack_38);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218298);
#endif
#ifdef NON_MATCHING
void FUN_002183c0(u64 param_1, u64 param_2)
{
  u8 auStack_20 [16];
  
  FUN_001d8e20(param_1,auStack_20,param_2);
  FUN_00217f60(param_1,*(u32 *)((s32)param_1 + 0x1c0),(f32*)auStack_20);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002183c0);
#endif
#ifdef NON_MATCHING
void FUN_00218400(f32 param_1, u64 param_2)
{
  f32 fVar1;
  u8 auStack_80 [96];
  
  *(f32 *)((s32)param_2 + 0x810) = param_1;
  if (D_0048A638 != 0) {
    FUN_003cf700(auStack_80,param_2);
    fVar1 = (f32)FUN_003cfd48(auStack_80);
    *(char *)((s32)param_2 + 0x37b) = (char)(s32)((param_1 / fVar1) * 4.0f);
    FUN_003cf9d8(auStack_80,2);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218400);
#endif
#ifdef NON_MATCHING
void FUN_00218478(u64 param_1, s64 param_2)
{
  s32 iVar1;
  
  iVar1 = (s32)param_1;
  if (*(s32 *)(iVar1 + 0x450) != 0) {
    FUN_0036d4f8(*(s32 *)(iVar1 + 0x450),iVar1 + 0x450);
  }
  *(s32 *)(iVar1 + 0x450) = (s32)param_2;
  if (param_2 != 0) {
    FUN_002047d0(param_1,(s32)param_2 + 0x30);
    if (*(s32 *)(iVar1 + 0x450) != 0) {
      FUN_0036d480(*(s32 *)(iVar1 + 0x450),iVar1 + 0x450);
    }
  }
  if ((D_0048A638 != 0) && (param_2 == 0)) {
    FUN_0017aca8(iVar1 + 0x360);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218478);
#endif
#ifdef NON_MATCHING
void FUN_00218500(s32 param_1, f32 * param_2)
{
  u8 auStack_40 [16];
  u8 auStack_30 [16];
  
  *(f32 *)(param_1 + 0x440) = *param_2;
  *(f32 *)(param_1 + 0x444) = param_2[1];
  *(f32 *)(param_1 + 0x448) = param_2[2];
  *(f32 *)(param_1 + 0x44c) = param_2[3];
  FUN_002047d0();
  if (D_0048A638 != 0) {
    if ((*param_2 == 0.0f) && (param_2[1] == 0.0f)) {
      FUN_0017aca8(param_1 + 0x360);
    }
    else if ((*(u32 *)(param_1 + 900) & 0x1e) != 0) {
      FUN_0017b900(auStack_40,param_1 + 0x360);
      FUN_0017c258(auStack_30,param_1 + 0x360);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218500);
#endif
#ifdef NON_MATCHING
void FUN_002185d0(s32 param_1, s64 param_2)
{
  if (*(s32 *)(param_1 + 0x45c) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x45c),param_1 + 0x45c);
  }
  *(s32 *)(param_1 + 0x45c) = (s32)param_2;
  if (param_2 != 0) {
    FUN_0036d480(param_2,param_1 + 0x45c);
  }
  if ((D_0048A638 != 0) && (param_2 == 0)) {
    FUN_0017aca8(param_1 + 0x360);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002185d0);
#endif
void FUN_00218640(s32 param_1, f32 * param_2)
{
  *(f32 *)(param_1 + 0x454) = *param_2;
  *(f32 *)(param_1 + 0x458) = param_2[1];
  if (((D_0048A638 != 0) && (*param_2 == 0.0f)) && (param_2[1] == 0.0f)) {
    FUN_0017aca8(param_1 + 0x360);
  }
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002186b0(s32 param_1, s64 param_2)
{
  *(s32 *)(param_1 + 0x408) = (s32)param_2;
  if ((D_0048A638 != 0) && (param_2 == 0)) {
    FUN_0017aca8(param_1 + 0x360);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002186b0);
#endif
#ifdef NON_MATCHING
void FUN_002186e8(s32 param_1, s64 param_2)
{
  if (*(s32 *)(param_1 + 0x468) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x468),param_1 + 0x468);
  }
  *(s32 *)(param_1 + 0x468) = (s32)param_2;
  if (param_2 != 0) {
    FUN_0036d480(param_2,param_1 + 0x468);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002186e8);
#endif
void FUN_00218738(s32 param_1, u32 * param_2)
{
  *(f32 *)(param_1 + 0x460) = *(f32 *)param_2;
  *(f32 *)(param_1 + 0x464) = *((f32 *)param_2 + 1);
  return;
}
__asm__(".balign 8\n");
void FUN_00218750(s32 param_1)
{
  *(u32 *)(param_1 + 0x408) = 0;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_00218758(s32 param_1)
{
  if (D_0048A638 == 0) {
    return (u32)(*(s32 *)(param_1 + 0x408) != 0);
  }
  return *(s32 *)(param_1 + 900) >> 0x15 & 1U ^ 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218758);
#endif
#ifdef NON_MATCHING
void FUN_00218788(s32 param_1, f32 * param_2)
{
  s16 *psVar1;
  f32 fStack_20;
  f32 fStack_1c;
  
  if (D_0048A638 == 0) {
    psVar1 = *(s16 **)(param_1 + 0x408);
    *param_2 = (f32)(s32)*psVar1 * 0.125f;
    param_2[1] = (f32)(s32)psVar1[1] * 0.125f;
  }
  else {
    FUN_0017b900(&fStack_20,param_1 + 0x360);
    *param_2 = fStack_20;
    param_2[1] = fStack_1c;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218788);
#endif
#ifdef NON_MATCHING
void FUN_00218818(s32 param_1, f32 * param_2)
{
  s16 *psVar1;
  f32 fVar2;
  f32 fStack_20;
  f32 fStack_1c;
  f32 fStack_18;
  f32 fStack_14;
  
  if (D_0048A638 == 0) {
    psVar1 = *(s16 **)(param_1 + 0x408);
    *param_2 = (f32)(s32)*psVar1 * 0.125f;
    param_2[1] = (f32)(s32)psVar1[1] * 0.125f;
    fVar2 = (f32)(s32)(char)psVar1[2];
    if ((char)psVar1[2] < '\0') {
      param_2[2] = fVar2 - 100.0f;
    }
    else {
      param_2[2] = fVar2;
    }
  }
  else {
    FUN_0017b900(&fStack_20,param_1 + 0x360);
    *param_2 = fStack_20;
    param_2[3] = fStack_14;
    param_2[1] = fStack_1c;
    param_2[2] = fStack_18;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218818);
#endif
void FUN_002188e0(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0x46c) = param_2;
  return;
}
u32 FUN_002188e8(s32 param_1)
{
  return *(u32 *)(param_1 + 0x46c);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_002188f0(u64 param_1, s32 param_2)
{
  u32 *puVar1;
  
  if (D_0048A638 == 0) {
    puVar1 = (u32 *)param_1;
    *puVar1 = *(u32 *)(param_2 + 0x410);
    puVar1[1] = *(u32 *)(param_2 + 0x414);
    puVar1[2] = *(u32 *)(param_2 + 0x418);
    puVar1[3] = *(u32 *)(param_2 + 0x41c);
  }
  else {
    FUN_0017b900(param_1,param_2 + 0x360);
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002188f0);
#endif
#ifdef NON_MATCHING
void FUN_00218958(s32 param_1, u32 * param_2)
{
  if (D_0048A638 == 0) {
    *(u32 *)(param_1 + 0x410) = *param_2;
    *(u32 *)(param_1 + 0x414) = param_2[1];
    *(u32 *)(param_1 + 0x418) = param_2[2];
    *(u32 *)(param_1 + 0x41c) = param_2[3];
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218958);
#endif
#ifdef NON_MATCHING
u32 FUN_00218990(s32 param_1)
{
  u32 uVar1;
  
  if (D_0048A638 == 0) {
    uVar1 = *(u32 *)(param_1 + 0x450);
  }
  else {
    uVar1 = 0;
    if ((*(u32 *)(param_1 + 900) >> 1 & 0xf) != 0) {
      uVar1 = FUN_0017c200();
    }
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218990);
#endif
#ifdef NON_MATCHING
u64 FUN_002189e0(u64 param_1, s32 param_2)
{
  u32 *puVar1;
  
  if (D_0048A638 == 0) {
    puVar1 = (u32 *)param_1;
    *puVar1 = *(u32 *)(param_2 + 0x440);
    puVar1[1] = *(u32 *)(param_2 + 0x444);
    puVar1[2] = *(u32 *)(param_2 + 0x448);
    puVar1[3] = *(u32 *)(param_2 + 0x44c);
  }
  else {
    FUN_0017c258(param_1,param_2 + 0x360);
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002189e0);
#endif
#ifdef NON_MATCHING
u32 FUN_00218a48(s32 param_1)
{
  u32 uVar1;
  
  if (D_0048A638 == 0) {
    uVar1 = *(u32 *)(param_1 + 0x45c);
  }
  else {
    uVar1 = 0;
    if ((*(u32 *)(param_1 + 900) >> 1 & 0xf) != 0) {
      uVar1 = FUN_0017c200();
    }
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218a48);
#endif
#ifdef NON_MATCHING
u64 FUN_00218a98(u64 param_1, s32 param_2)
{
  u64 *puVar1;
  u32 uStack_20;
  u32 uStack_1c;
  
  puVar1 = (u64 *)param_1;
  if (D_0048A638 == 0) {
    *puVar1 = *(u64 *)(param_2 + 0x454);
  }
  else {
    FUN_0017c258(&uStack_20,param_2 + 0x360);
    *(u32 *)puVar1 = uStack_20;
    *(u32 *)((s32)puVar1 + 4) = uStack_1c;
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218a98);
#endif
#ifdef NON_MATCHING
void FUN_00218af8(s32 param_1)
{
  s32 iVar1;
  
  if (D_0048A638 == 0) {
    iVar1 = *(s32 *)(param_1 + 0x450);
    *(u32 *)(param_1 + 0x440) = *(u32 *)(iVar1 + 0x30);
    *(u32 *)(param_1 + 0x444) = *(u32 *)(iVar1 + 0x34);
    *(u32 *)(param_1 + 0x448) = *(u32 *)(iVar1 + 0x38);
    *(u32 *)(param_1 + 0x44c) = *(u32 *)(iVar1 + 0x3c);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218af8);
#endif
u32 FUN_00218b38(s32 param_1)
{
  return *(u32 *)(param_1 + 0x468);
}
__asm__(".balign 8\n");
S8_218b40 FUN_00218b40(s32 param_2)
{
  return *(S8_218b40 *)(param_2 + 0x460);
}
#ifdef NON_MATCHING
void FUN_00218b58(s32 param_1, s64 param_2)
{
  if (*(s32 *)(param_1 + 0x3ac) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x3ac),param_1 + 0x3ac);
  }
  *(s32 *)(param_1 + 0x3ac) = (s32)param_2;
  if (param_2 != 0) {
    FUN_0036d480(param_2,param_1 + 0x3ac);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218b58);
#endif
#ifdef NON_MATCHING
u32 FUN_00218ba8(s32 param_1)
{
  if (D_0048A638 == 0) {
    return *(u32 *)(param_1 + 0x3ac);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ba8);
#endif
#ifdef NON_MATCHING
u64 FUN_00218bc8(u64 param_1, s32 param_2)
{
  if (D_0048A638 == 0) {
    FUN_0026b428(param_1,*(u32 *)(param_2 + 0x408),*(u64 *)(param_2 + 0x48) >> 0x36 & 0xff)
    ;
  }
  else {
    FUN_0017b900(param_1,param_2 + 0x360);
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218bc8);
#endif
#ifdef NON_MATCHING
u64 FUN_00218c20(u64 param_1, s32 param_2)
{
  s16 sVar1;
  s16 *psVar2;
  f32 *pfVar3;
  f32 fStack_20;
  f32 fStack_1c;
  
  pfVar3 = (f32 *)param_1;
  if (D_0048A638 == 0) {
    psVar2 = *(s16 **)(param_2 + *(s16 *)(param_2 + 0x38a) * 4 + 0x38c);
    sVar1 = psVar2[1];
    *pfVar3 = (f32)(s32)*psVar2 * 0.125f;
    pfVar3[1] = (f32)(s32)sVar1 * 0.125f;
  }
  else {
    FUN_0017b900(&fStack_20,param_2 + 0x360);
    *pfVar3 = fStack_20;
    pfVar3[1] = fStack_1c;
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218c20);
#endif
#ifdef NON_MATCHING
void FUN_00218ce8(u64 param_1)
{
  u32 uStack_30;
  u32 uStack_2c;
  u32 uStack_20;
  u32 uStack_1c;
  u32 uStack_18;
  
  if (D_0048A638 == 0) {
    FUN_00218c20((u64)&uStack_30,param_1);
    uStack_18 = *(u32 *)((s32)param_1 + 0x38);
    uStack_20 = uStack_30;
    uStack_1c = uStack_2c;
    FUN_00218500(param_1,(f32*)&uStack_20);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ce8);
#endif
#ifdef NON_MATCHING
u64 FUN_00218d48(s32 param_1)
{
  u64 uVar1;
  s64 lVar2;
  
  if (D_0048A638 == 0) {
    uVar1 = 0;
    if ((*(s32 *)(param_1 + 0x404) != 0) && (*(s32 *)(param_1 + 0x408) != 0)) {
      if ((*(s32 *)(param_1 + 0x404) != *(s32 *)(param_1 + 0x408)) &&
         (lVar2 = FUN_0026b180(D_00487490), lVar2 != 0)) {
        return 1;
      }
      uVar1 = 0;
    }
  }
  else {
    uVar1 = FUN_0017c1d0(param_1 + 0x360);
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218d48);
#endif
#ifdef NON_MATCHING
u64 FUN_00218db0(s32 param_1)
{
  u64 uVar1;
  s64 lVar2;
  
  if (D_0048A638 == 0) {
    uVar1 = 0;
    if ((*(s32 *)(param_1 + 0x404) != 0) && (*(s32 *)(param_1 + 0x408) != 0)) {
      if ((*(s32 *)(param_1 + 0x404) != *(s32 *)(param_1 + 0x408)) &&
         (lVar2 = FUN_0026af18(D_00487490), lVar2 != 0)) {
        return 1;
      }
      uVar1 = 0;
    }
  }
  else {
    uVar1 = FUN_0017c1a0(param_1 + 0x360);
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218db0);
#endif
void FUN_00218e18(s32 param_1)
{
  if (D_0048A638 == 0) {
    *(u32 *)(param_1 + 0x404) = *(u32 *)(param_1 + 0x408);
  }
  return;
}
void FUN_00218e38(u64 _a0, u64 _a1)
{
  return;
}
void FUN_00218e40(u64 _a0, u64 _a1)
{
  return;
}
u32 FUN_00218e48(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  if (D_0048A638 != 0) {
    return 0;
  }
  iVar1 = *(s32 *)(param_1 + 0x408);
  if (((iVar1 == 0) || (iVar1 == param_2)) || (iVar1 == *(s32 *)(param_1 + 0x404))) {
    return 1;
  }
  return 0;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_00218e90(s32 param_1, u8 param_2, u64 param_3, u64 param_4)
{
  u32 uStack_20;
  u32 uStack_1c;
  u32 uStack_18;
  u32 uStack_14;
  
  if (D_0048A638 == 0) {
    uStack_20 = *(u32 *)(param_1 + 0x30);
    uStack_14 = *(u32 *)(param_1 + 0x3c);
    uStack_1c = *(u32 *)(param_1 + 0x34);
    uStack_18 = *(u32 *)(param_1 + 0x38);
    FUN_00267308(D_00487490,1,&uStack_20,param_1 + 0x404,param_1 + 0x408,param_2,param_3,param_4);
    if (*(s32 *)(param_1 + 0x408) == 0) {
      return 0;
    }
  }
  else {
    *(u8 *)param_3 = 0;
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218e90);
#endif
#ifdef NON_MATCHING
void FUN_00218f20(f32 param_1, s32 param_2)
{
  if (D_0048A638 == 0) {
    *(f32 *)(param_2 + 0x430) = param_1;
    return;
  }
  *(char *)(param_2 + 0x378) = (char)(s32)param_1;
  *(char *)(param_2 + 0x379) = (char)(s32)(param_1 + 2.0f);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f20);
#endif
#ifdef NON_MATCHING
f32 FUN_00218f68(s32 param_1)
{
  if (D_0048A638 == 0) {
    return *(f32 *)(param_1 + 0x430);
  }
  return (f32)*(u8 *)(param_1 + 0x378);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f68);
#endif
#ifdef NON_MATCHING
u32 FUN_00218f98(s32 param_1)
{
  u32 uVar1;
  
  if (D_0048A638 != 0) {
    return *(s32 *)(param_1 + 900) >> 0x15 & 1;
  }
  uVar1 = 0;
  if (((*(s16 *)(param_1 + 0x388) == 0) ||
      (*(s16 *)(param_1 + 0x388) <= *(s16 *)(param_1 + 0x38a))) ||
     (*(s32 *)(param_1 + *(s16 *)(param_1 + 0x38a) * 4 + 0x38c) == 0)) {
    uVar1 = 1;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f98);
#endif
#ifdef NON_MATCHING
void FUN_00218ff0(s32 param_1)
{
  if (D_0048A638 != 0) {
    *(u32 *)(param_1 + 900) = *(u32 *)(param_1 + 900) | 0x400000;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ff0);
#endif
#ifdef NON_MATCHING
void FUN_00219018(f32 param_1, u64 param_2)
{
  u8 auStack_30 [8];
  f32 fStack_28;
  
  if (D_0048A638 == 0) {
    FUN_00218bc8((u64)auStack_30,param_2);
    fStack_28 = fStack_28 + param_1;
    FUN_00218500(param_2,(f32*)auStack_30);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219018);
#endif
#ifdef NON_MATCHING
void FUN_00219078(s32 param_1, u32 param_2)
{
  if (D_0048A638 != 0) {
    FUN_00218478();
  }
  *(u32 *)(param_1 + 0x8a0) = param_2;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219078);
#endif
void FUN_002190c0(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0x8c8) = param_2;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_002190c8(s32 param_1)
{
  s32 iVar1;
  u64 uVar2;
  
  if (*(s32 *)(param_1 + 0x8c4) == 0x11) {
    uVar2 = (**(u64 (**)(...))(*(s32 *)(param_1 + 0x5c) + 0x70))();
    iVar1 = (**(u64 (**)(...))(*(s32 *)((s32)uVar2 + 0x28) + 8))(uVar2);
    if ((*(u64 *)(*(s32 *)(D_00481960 + 8) + iVar1 * 0x40 + 0x28) >> 0x22 & 1) != 0) {
      return 0;
    }
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002190c8);
#endif
#ifdef NON_MATCHING
void FUN_00219148(s32 param_1)
{
  u32 uVar1;
  s64 lVar2;
  
  uVar1 = FUN_00408058();
  lVar2 = FUN_00443bc8(uVar1,2);
  if (((lVar2 << 1) >> 0x20) == 0) *(u64 *)(param_1 + 0x1c8) |= 0x4000000000ULL; else *(u64 *)(param_1 + 0x1c8) &= ~0x4000000000ULL;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219148);
#endif
s32 FUN_002191b0(u64 param_1, s32 param_2)
{
  s32 iVar1;
  
  if (7 < param_2) {
    return 0;
  }
  iVar1 = 7;
  if (-1 < param_2) {
    iVar1 = param_2;
  }
  return iVar1;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002191d0(u64 param_1)
{
  u32 uVar1;
  u64 uVar2;
  s32 iVar3;
  s32 iVar4;
  
  iVar4 = (s32)param_1;
  uVar1 = (u32)(*(u64 *)(iVar4 + 0x1c8) >> 0x20);
  if ((*(u64 *)(iVar4 + 0x1c8) & 0x4000000000ULL) == 0) {
    iVar3 = (uVar1 >> 2 & 7) - 1;
  }
  else {
    iVar3 = (uVar1 >> 2 & 7) + 1;
  }
  uVar2 = FUN_002191b0(param_1,iVar3);
  *(u64 *)(iVar4 + 0x1c8) = *(u64 *)(iVar4 + 0x1c8) & 0xffffffe3ffffffffULL | (uVar2 & 7) << 0x22;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002191d0);
#endif
#ifdef NON_MATCHING
void FUN_00219258(u64 param_1)
{
  u32 uVar1;
  u64 uVar2;
  s32 iVar3;
  s32 iVar4;
  
  iVar4 = (s32)param_1;
  uVar1 = (u32)(*(u64 *)(iVar4 + 0x1c8) >> 0x20);
  if ((*(u64 *)(iVar4 + 0x1c8) & 0x4000000000ULL) == 0) {
    iVar3 = (uVar1 >> 2 & 7) + 1;
  }
  else {
    iVar3 = (uVar1 >> 2 & 7) - 1;
  }
  uVar2 = FUN_002191b0(param_1,iVar3);
  *(u64 *)(iVar4 + 0x1c8) = *(u64 *)(iVar4 + 0x1c8) & 0xffffffe3ffffffffULL | (uVar2 & 7) << 0x22;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219258);
#endif
#ifdef NON_MATCHING
u32 FUN_002192e0(s32 param_1)
{
  s32 iVar1;
  u32 uVar2;
  
  iVar1 = *(s32 *)(param_1 + 0x8c4);
  if (iVar1 != 0x3a) {
    if (iVar1 == 0x41) {
      return 1;
    }
    if (iVar1 == 0x2d) {
      uVar2 = 0;
      if (((*(u64 *)(param_1 + 0x1d0) & 0x1000) != 0) &&
         (uVar2 = 1, (*(u64 *)(param_1 + 0x1c8) & 0x400000000000ULL) != 0)) {
        uVar2 = 0;
      }
      return uVar2;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002192e0);
#endif
#ifdef NON_MATCHING
void FUN_00219340(u64 param_1, s32 param_2)
{
  s32 iVar1;
  u64 uVar2;
  s32 iVar3;
  
  iVar3 = (s32)param_1;
  iVar1 = *(s32 *)(iVar3 + 0x8c4);
  if (param_2 != iVar1) {
    if (iVar1 == 0xb) {
      if (*(s32 *)(iVar3 + 0x470) != 0) {
        FUN_0036d4f8(*(s32 *)(iVar3 + 0x470),iVar3 + 0x470);
        *(u32 *)(iVar3 + 0x470) = 0;
      }
      FUN_002097b8(param_1);
    }
    else if (iVar1 == 0x2c) {
      FUN_00211f70();
    }
    if (param_2 == 0x32) {
      FUN_002190c0(param_1,0x32);
    }
    if (param_2 == 0x11) {
      uVar2 = (**(u64 (**)(...))(*(s32 *)(iVar3 + 0x5c) + 0x70))(param_1);
      (**(u64 (**)(...))(*(s32 *)((s32)uVar2 + 0x28) + 0x14))(uVar2,param_1);
      *(u32 *)(iVar3 + 0x8c4) = 0x11;
    }
    else {
      *(s32 *)(iVar3 + 0x8c4) = param_2;
    }
    (**(u64 (**)(...))(*(s32 *)(iVar3 + 0x5c) + 0x80))(param_1,0);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219340);
#endif
#ifdef NON_MATCHING
void FUN_00219418(s32 param_1, s64 param_2)
{
  s32 iVar1;
  
  iVar1 = (s32)param_2;
  *(s32 *)(param_1 + 0x30c) = iVar1;
  if (param_2 != 0) {
    *(s32 *)(param_1 + 0x314) = (s32)*(s16 *)(iVar1 + 0x32);
    *(s32 *)(param_1 + 0x310) = (s32)*(s16 *)(iVar1 + 0x30);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219418);
#endif
u32 FUN_00219438(s32 param_1)
{
  return *(u32 *)(param_1 + 0x30c);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_00219440(s32 param_1, u32 * param_2)
{
  u64 uVar1;
  u64 uVar2;
  u64 uVar3;
  
  if (*(s32 *)(param_1 + 0x870) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x870),param_1 + 0x870);
  }
  *(u32 *)(param_1 + 0x860) = *param_2;
  *(u32 *)(param_1 + 0x864) = param_2[1];
  *(u32 *)(param_1 + 0x868) = param_2[2];
  *(u32 *)(param_1 + 0x86c) = param_2[3];
  *(u32 *)(param_1 + 0x870) = param_2[4];
  *(u32 *)(param_1 + 0x874) = param_2[5];
  *(u32 *)(param_1 + 0x878) = param_2[6];
  *(u32 *)(param_1 + 0x87c) = param_2[7];
  *(u32 *)(param_1 + 0x880) = param_2[8];
  *(u32 *)(param_1 + 0x884) = param_2[9];
  *(u32 *)(param_1 + 0x888) = param_2[10];
  *(u32 *)(param_1 + 0x88c) = param_2[0xb];
  *(u32 *)(param_1 + 0x890) = param_2[0xc];
  uVar3 = *(u64 *)(param_1 + 0x890);
  uVar1 = ((u64)(u32)param_2[0xd] & 1) << 0x20;
  *(u64 *)(param_1 + 0x890) = uVar3 & 0xfffffffeffffffffULL | uVar1;
  uVar2 = (*(u64 *)(param_2 + 0xc) >> 0x21 & 1) << 0x21;
  *(u64 *)(param_1 + 0x890) = uVar3 & 0xfffffffcffffffffULL | uVar1 | uVar2;
  *(u64 *)(param_1 + 0x890) =
       uVar3 & 0xfffffff8ffffffffULL | uVar1 | uVar2 | (*(u64 *)(param_2 + 0xc) >> 0x22 & 1) << 0x22;
  if (*(s32 *)(param_1 + 0x870) != 0) {
    FUN_0036d480(*(s32 *)(param_1 + 0x870),param_1 + 0x870);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219440);
#endif
#ifdef NON_MATCHING
void FUN_00219590(s32 param_1, s32 param_2)
{
  if (param_2 != *(s32 *)(param_1 + 0x8f4)) {
    if (param_2 == 2) {
      D_004CD328 = D_004CD328 + 1;
    }
    else {
      if (*(s32 *)(param_1 + 0x8f4) != 2) {
        *(s32 *)(param_1 + 0x8f4) = param_2;
        return;
      }
      D_004CD328 = D_004CD328 + -1;
    }
    *(s32 *)(param_1 + 0x8f4) = param_2;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219590);
#endif
#ifdef NON_MATCHING
void FUN_002195d8(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(param_1 + 0x480);
  if (param_2 != iVar1) {
    if ((iVar1 != 0) && (param_2 != 0)) {
      if (*(s32 *)(iVar1 + 900) == param_1) {
        FUN_003e8f50();
        iVar1 = *(s32 *)(param_1 + 0x480);
      }
      else {
        FUN_003e8ab8(iVar1,param_1);
        iVar1 = *(s32 *)(param_1 + 0x480);
      }
      if (iVar1 == 0) {
        *(u32 *)(param_1 + 0x480) = 0;
      }
      else {
        FUN_0036d4f8(iVar1,param_1 + 0x480);
        *(u32 *)(param_1 + 0x480) = 0;
      }
      iVar1 = *(s32 *)(param_1 + 0x480);
    }
    if (iVar1 != 0) {
      FUN_0036d4f8(iVar1,param_1 + 0x480);
    }
    *(s32 *)(param_1 + 0x480) = param_2;
    if (param_2 != 0) {
      FUN_0036d480(param_2,param_1 + 0x480);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002195d8);
#endif
#ifdef NON_MATCHING
void FUN_00219688(s32 param_1, s64 param_2)
{
  if (*(s32 *)(param_1 + 0x484) != 0) {
    FUN_0036d4f8(*(s32 *)(param_1 + 0x484),param_1 + 0x484);
  }
  *(s32 *)(param_1 + 0x484) = (s32)param_2;
  if (param_2 != 0) {
    FUN_0036d480(param_2,param_1 + 0x484);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219688);
#endif
#ifdef NON_MATCHING
void FUN_002196d8(u64 param_1)
{
  bool bVar1;
  s32 iVar2;
  u64 uVar3;
  s32 iVar4;
  
  iVar4 = (s32)param_1;
  bVar1 = false;
  if ((*(s32 *)(iVar4 + 0x8c4) == 9) || (*(s32 *)(iVar4 + 0x8c4) == 8)) {
    bVar1 = true;
  }
  if (!bVar1) {
    uVar3 = (**(u64 (**)(...))(*(s32 *)(iVar4 + 0x5c) + 0x70))(param_1);
    iVar2 = (**(u64 (**)(...))(*(s32 *)((s32)uVar3 + 0x28) + 8))(uVar3);
    if (((*(u64 *)(*(s32 *)(D_00481960 + 8) + iVar2 * 0x40 + 0x28) >> 0x22 & 1) == 0) &&
       (*(s32 *)(iVar4 + 0x8c4) == 0x11)) {
      uVar3 = (**(u64 (**)(...))(*(s32 *)(iVar4 + 0x5c) + 0x70))(param_1);
      (**(u64 (**)(...))(*(s32 *)((s32)uVar3 + 0x28) + 0x18))(uVar3,param_1,0,1);
      FUN_00201ef0(param_1);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002196d8);
#endif
#ifdef NON_MATCHING
void FUN_002197b0(s64 param_1)
{
  bool bVar1;
  s32 iVar2;
  s32 iVar3;
  s64 lVar4;
  
  iVar3 = (s32)param_1;
  iVar2 = (**(u64 (**)(...))(*(s32 *)(iVar3 + 0x5c) + 0x70))();
  if ((*(s32 *)(iVar2 + 0xc) != 0) &&
     (iVar2 = (**(u64 (**)(...))(*(s32 *)(iVar3 + 0x5c) + 0x70))(param_1),
     (*(u64 *)(*(s32 *)(iVar2 + 0xc) + 0x48) & 0xe) == 6)) {
    bVar1 = false;
    iVar2 = (**(u64 (**)(...))(*(s32 *)(iVar3 + 0x5c) + 0x70))(param_1);
    iVar2 = *(s32 *)(iVar2 + 0xc);
    iVar3 = *(s32 *)(iVar2 + 0x8c4);
    if ((iVar3 == 0x3a) || (iVar3 == 0x39)) {
      bVar1 = true;
    }
    lVar4 = FUN_0024a430();
    if (((lVar4 == param_1) || (iVar3 = FUN_0024a430(), iVar3 == iVar2)) && (!bVar1)) {
      FUN_00174a90(param_1,0x89);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002197b0);
#endif
#ifdef NON_MATCHING
void FUN_00219898(u64 param_1)
{
  s32 iVar1;
  s32 iVar2;
  s64 lVar3;
  s64 lVar4;
  s32 iVar5;
  u32 uVar6;
  u32 uVar7;
  s32 aiStack_30 [4];
  
  iVar5 = (s32)param_1;
  if ((*(s32 *)(iVar5 + 0x8c4) == 0x11) ||
     (iVar1 = (**(u64 (**)(...))(*(s32 *)(iVar5 + 0x5c) + 0x70))(), *(s32 *)(iVar1 + 0xc) != 0)) {
    aiStack_30[0] = 0;
    lVar3 = FUN_003c6000(param_1,aiStack_30);
    if ((aiStack_30[0] == 0) || (aiStack_30[0] == *(s32 *)(iVar5 + 0x480))) {
      uVar6 = *(u32 *)(iVar5 + 0x30);
    }
    else if (*(s32 *)(iVar5 + 0x8c4) == 0x37) {
      uVar6 = *(u32 *)(iVar5 + 0x30);
    }
    else {
      lVar4 = FUN_00219d50(param_1);
      if (lVar4 == 0) {
        if (lVar3 < 3) {
          iVar1 = (**(u64 (**)(...))(*(s32 *)(iVar5 + 0x5c) + 0x70))(param_1);
          iVar2 = iVar5 + 2000;
          if ((*(u32 *)(iVar1 + 8) >> 10 & 1) == 0) {
            iVar2 = iVar5 + 0x7c0;
            uVar7 = *(u32 *)(iVar5 + 0x7c8);
            uVar6 = *(u32 *)(iVar5 + 0x7c0);
          }
          else {
            uVar7 = *(u32 *)(iVar5 + 0x7d8);
            uVar6 = *(u32 *)(iVar5 + 2000);
          }
        }
        else {
          iVar1 = (**(u64 (**)(...))(*(s32 *)(iVar5 + 0x5c) + 0x70))(param_1);
          iVar2 = iVar5 + 2000;
          if ((*(u32 *)(iVar1 + 8) >> 10 & 1) == 0) {
            *(u32 *)(iVar5 + 0x7c0) = *(u32 *)(iVar5 + 0x30);
            *(u32 *)(iVar5 + 0x7c4) = *(u32 *)(iVar5 + 0x34);
            *(u32 *)(iVar5 + 0x7c8) = *(u32 *)(iVar5 + 0x38);
            *(u32 *)(iVar5 + 0x7cc) = *(u32 *)(iVar5 + 0x3c);
            return;
          }
          uVar7 = *(u32 *)(iVar5 + 0x7d8);
          uVar6 = *(u32 *)(iVar5 + 2000);
        }
        FUN_00472688(uVar6,*(u32 *)(iVar2 + 4),uVar7);
        return;
      }
      uVar6 = *(u32 *)(iVar5 + 0x30);
    }
  }
  else {
    uVar6 = *(u32 *)(iVar5 + 0x30);
  }
  *(u32 *)(iVar5 + 0x7c0) = uVar6;
  *(u32 *)(iVar5 + 0x7c4) = *(u32 *)(iVar5 + 0x34);
  *(u32 *)(iVar5 + 0x7c8) = *(u32 *)(iVar5 + 0x38);
  *(u32 *)(iVar5 + 0x7cc) = *(u32 *)(iVar5 + 0x3c);
  *(u32 *)(iVar5 + 2000) = *(u32 *)(iVar5 + 0x30);
  *(u32 *)(iVar5 + 0x7d4) = *(u32 *)(iVar5 + 0x34);
  *(u32 *)(iVar5 + 0x7d8) = *(u32 *)(iVar5 + 0x38);
  *(u32 *)(iVar5 + 0x7dc) = *(u32 *)(iVar5 + 0x3c);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219898);
#endif
#ifdef NON_MATCHING
u64 FUN_00219a38(s32 param_1)
{
  u64 uVar1;
  
  uVar1 = 0;
  if (*(s32 *)(param_1 + 0x858) == 0) {
    uVar1 = FUN_003563d0();
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219a38);
#endif
u8 FUN_00219a68(s64 param_1)
{
  return param_1 == 10;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_00219a78(s32 param_1, s32 param_2)
{
  char cVar1;
  s32 iVar2;
  u32 uVar3;
  s64 lVar4;
  s32 *piVar5;
  s32 iVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  
  if (*(s32 *)(param_1 + 0x550) != 6) {
    if (*(s32 *)(param_1 + 0x8f4) == 2) {
      if ((*(u64 *)(param_1 + 0x1d8) & 0x2000000000ULL) != 0) {
        return 1;
      }
      cVar1 = *(char *)(param_1 + 0x789);
    }
    else {
      cVar1 = *(char *)(param_1 + 0x789);
    }
    lVar4 = FUN_002cea70(param_1 + cVar1 * 0x1c + 0x574);
    if (lVar4 != 1) {
      return 1;
    }
    lVar4 = FUN_0020c310(param_2);
    if (lVar4 == 0) {
      return 1;
    }
    iVar6 = 0;
    if (*(s16 *)(param_2 + 0x77a) != 0) {
      piVar5 = (s32 *)(param_2 + 0x6f8);
      do {
        iVar2 = *piVar5;
        if ((iVar2 == 0) ||
           (fVar7 = *(f32 *)(iVar2 + 0x30) - *(f32 *)(param_2 + 0x30),
           fVar9 = *(f32 *)(iVar2 + 0x34) - *(f32 *)(param_2 + 0x34),
           fVar8 = *(f32 *)(iVar2 + 0x38) - *(f32 *)(param_2 + 0x38),
           900.0f <= fVar7 * fVar7 + fVar9 * fVar9 + fVar8 * fVar8)) {
LAB_00219bc0:
          uVar3 = (u32)*(u16 *)(param_2 + 0x77a);
        }
        else if (iVar2 + *(char *)(iVar2 + 0x789) * 0x1c + 0x574 == 0) {
          uVar3 = (u32)*(u16 *)(param_2 + 0x77a);
        }
        else {
          lVar4 = FUN_002ceb08();
          if (lVar4 != 0) {
            if (*(s32 *)(iVar2 + 0x820) == param_2) {
              return 0;
            }
            goto LAB_00219bc0;
          }
          uVar3 = (u32)*(u16 *)(param_2 + 0x77a);
        }
        iVar6 = iVar6 + 1;
        piVar5 = piVar5 + 1;
      } while (iVar6 < (s32)uVar3);
    }
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219a78);
#endif
#ifdef NON_MATCHING
void FUN_00219c00(s32 param_1)
{
  s16 sVar1;
  s32 *piVar2;
  s32 iVar3;
  u32 *puVar4;
  
  piVar2 = *(s32 **)(*(s32 *)(param_1 + 0x50) + 0x18);
  puVar4 = (u32 *)*piVar2;
  if (puVar4 != (u32 *)0x0) {
    do {
      if (D_0048F048 == 0) {
        FUN_0046fe00();
        sVar1 = *(s16 *)((s32)puVar4 + 0x32);
      }
      else {
        sVar1 = *(s16 *)((s32)puVar4 + 0x32);
      }
      iVar3 = *(s32 *)(*(s32 *)(*(s32 *)(D_0048F048 + 0xc) + 0x1014c) + sVar1 * 0x14);
      if ((iVar3 == 0) || (*(s32 *)(iVar3 + 0x14) == 0)) {
        FUN_0018ed00(puVar4);
        puVar4 = (u32 *)*piVar2;
      }
      else {
        puVar4 = (u32 *)*puVar4;
      }
    } while (puVar4 != (u32 *)0x0);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219c00);
#endif
void FUN_00219cb8(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u8 FUN_00219cc0(s32 param_1)
{
  bool bVar1;
  s64 lVar2;
  
  switch(*(u32 *)(param_1 + 0x8c4)) {
  case 0x10:
  case 0x16:
    bVar1 = false;
    if (*(s32 *)(param_1 + 0x480) != 0) {
      lVar2 = FUN_003e9418();
      bVar1 = lVar2 != 0;
    }
    break;
  default:
    bVar1 = false;
    break;
  case 0x32:
  case 0x33:
  case 0x37:
  case 0x39:
  case 0x3a:
  case 0x3c:
  case 0x3f:
  case 0x45:
    bVar1 = true;
    break;
  case 0x41:
    bVar1 = *(s32 *)(param_1 + 0x8a4) != 0x10 && *(s32 *)(param_1 + 0x8a4) != 0x26;
  }
  return bVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219cc0);
#endif
#ifdef NON_MATCHING
u64 FUN_00219d50(s32 param_1)
{
  u64 uVar1;
  
  uVar1 = 0;
  if (*(s32 *)(param_1 + 0x480) != 0) {
    uVar1 = FUN_00219cc0();
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219d50);
#endif
#ifdef NON_MATCHING
u32 FUN_00219d80(s32 param_1)
{
  s32 iVar1;
  
  if ((((D_00489F80 == 0) && (iVar1 = *(s32 *)(param_1 + 0x550), iVar1 != 7)) && (iVar1 != 8)) &&
     (((iVar1 != 9 && (iVar1 != 0xc)) && ((iVar1 != 0xd && (iVar1 != 0xf)))))) {
    return 0;
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219d80);
#endif
#ifdef NON_MATCHING
void FUN_00219dd8(u64 param_1)
{
  s32 iVar1;
  s32 iVar2;
  u64 uVar3;
  s32 iVar4;
  
  iVar4 = (s32)param_1;
  uVar3 = FUN_0019b478(*(u32 *)(iVar4 + 0x50));
  iVar1 = FUN_0024e880(uVar3,*(u32 *)(*(s32 *)(iVar4 + 0x2c0) + 0x14));
  iVar2 = FUN_0024e878(uVar3);
  iVar2 = iVar2 + iVar1 * 0x40;
  FUN_00472688(*(u32 *)(iVar2 + 0x30),*(u32 *)(iVar2 + 0x34),
               *(u32 *)(iVar4 + 0x38),param_1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219dd8);
#endif
#ifdef NON_MATCHING
void FUN_00219f08(s32 param_1, u64 param_2)
{
  u32 uVar1;
  s32 iVar2;
  u8 auStack_30 [16];
  
  iVar2 = *(s32 *)(param_1 + 0x480);
  if (iVar2 != 0) {
    if (*(s32 *)(iVar2 + 900) == param_1) {
      FUN_003e8f50();
      FUN_002fcc80(auStack_30,*(u32 *)(param_1 + 0x480),10);
    }
    else {
      FUN_003e8ab8(iVar2,param_1);
      iVar2 = FUN_003f3968(*(u32 *)(param_1 + 0x480),0);
      if (iVar2 == param_1) {
        FUN_002fcc80(auStack_30,*(u32 *)(param_1 + 0x480),8);
        uVar1 = *(u32 *)(param_1 + 0x480);
      }
      else {
        uVar1 = *(u32 *)(param_1 + 0x480);
      }
      iVar2 = FUN_003f3968(uVar1,1);
      if (iVar2 == param_1) {
        FUN_002fcc80(auStack_30,*(u32 *)(param_1 + 0x480),0xb);
        uVar1 = *(u32 *)(param_1 + 0x480);
      }
      else {
        uVar1 = *(u32 *)(param_1 + 0x480);
      }
      iVar2 = FUN_003f3968(uVar1,2);
      if (iVar2 == param_1) {
        FUN_002fcc80(auStack_30,*(u32 *)(param_1 + 0x480),9);
      }
    }
    FUN_00219340(param_1,param_2);
    FUN_002195d8(param_1,0);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219f08);
#endif
void FUN_00219ff8(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_0021a000(s32 param_1)
{
  s32 iVar1;
  u32 uVar2;
  s64 lVar3;
  
  iVar1 = *(s32 *)(param_1 + *(char *)(param_1 + 0x789) * 0x1c + 0x578);
  uVar2 = 0x1f;
  if (iVar1 != 0x20) {
    if (((((iVar1 == 0x13) || (iVar1 == 0x14)) || (iVar1 == 0x18)) ||
        ((((iVar1 == 0x19 || (iVar1 == 0x1a)) ||
          ((iVar1 == 0x1b || ((iVar1 == 3 || (iVar1 == 10)))))) || (iVar1 == 6)))) || (iVar1 == 9))
    {
      uVar2 = 0x20;
    }
    else if (((iVar1 == 0xb) || (iVar1 == 0x21)) || (iVar1 == 0x23)) {
      uVar2 = 0x24;
    }
    else {
      lVar3 = FUN_002cea98();
      uVar2 = 0x1e;
      if (lVar3 != 0) {
        uVar2 = 0x21;
      }
    }
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a000);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021A0D0);
#endif
#ifdef NON_MATCHING
u32 FUN_0021a0d8(f32 param_1, s32 param_2)
{
  s32 iVar1;
  u32 uVar2;
  s64 lVar3;
  
  lVar3 = FUN_00219d50();
  uVar2 = 1;
  if (lVar3 != 0) {
    if (*(s32 *)(param_2 + 0x480) == 0) {
      uVar2 = 1;
    }
    else {
      iVar1 = *(s32 *)(*(s32 *)(param_2 + 0x480) + 0x354);
      if (((iVar1 == 5) || (uVar2 = 1, iVar1 == 4)) &&
         (uVar2 = 0, *(f32 *)(param_2 + 0x38) - param_1 <= 3.0f)) {
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a0d8);
#endif
#ifdef NON_MATCHING
void FUN_0021a158(s32 param_1, u64 param_2)
{
  FUN_0021a0d8(*(u32 *)(param_1 + 0x38),param_2);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a158);
#endif
#ifdef NON_MATCHING
void FUN_0021a178(s64 param_1, s64 param_2)
{
  bool bVar1;
  s32 iVar2;
  
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    D_004FE9A0 = 0;
    D_004FE9A8 = 0xbf000000;
    D_004FE9A4 = 0;
    iVar2 = 0x1e;
    do {
      bVar1 = iVar2 != -1;
      iVar2 = iVar2 + -1;
    } while (bVar1);
    D_004FF1B8 = 0xbf800000;
    D_004FF1B0 = 0xbf800000;
    D_004FF1B4 = 0xbf800000;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a178);
#endif
void FUN_0021a1f0(u64 _a0, u64 _a1)
{
  FUN_0021a178(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021a210(u32 param_1, u32 param_2, u32 param_3, u64 param_4)
{
  FUN_0010a288();
  FUN_00109e80(param_1,param_4);
  FUN_0010a4b0(param_4,0xfffffffffffffffeULL,1);
  FUN_00109e80(param_2,param_4);
  FUN_0010a4b0(param_4,0xfffffffffffffffeULL,2);
  FUN_00109e80(param_3,param_4);
  FUN_0010a4b0(param_4,0xfffffffffffffffeULL,3);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a210);
#endif
#ifdef NON_MATCHING
void FUN_0021a2b0(u64 param_1, u32 * param_2)
{
  FUN_0021a210(*param_2,param_2[1],param_2[2]);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a2b0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021a2d8(u64 param_1, u64 param_2, s32 param_3, s64 param_4)
{
  s32 iVar1;
  u32 *puVar2;
  u32 uVar3;
  s64 lVar4;
  s64 lVar5;
  s32 iVar6;
  char *pcVar7;
  u32 *puVar8;
  f32 uStack_50;
  f32 uStack_4c;
  f32 uStack_48;
  u32 uStack_44;
  u8 auStack_40 [16];
  
  if (param_3 < 0) {
    iVar1 = FUN_00109770(param_2);
    param_3 = param_3 + 1 + iVar1;
  }
  lVar4 = FUN_00109970(param_2,param_3);
  puVar8 = (u32 *)param_1;
  if (lVar4 == 5) {
    FUN_0010a228(param_2,param_3,1);
    FUN_0010a228(param_2,param_3,2);
    FUN_0010a228(param_2,param_3,3);
    lVar4 = FUN_00109a20(param_2,0xfffffffffffffffdULL);
    if ((lVar4 == 0) || (lVar4 = FUN_00109a20(param_2,0xfffffffffffffffeULL), lVar4 == 0)) {
      if (param_4 == 0) {
        pcVar7 = D_004AC148;
      }
      else {
        pcVar7 = D_004AC130;
      }
      FUN_00199d68(param_2,param_3,pcVar7);
    }
    uStack_50 = FUN_00109b90(param_2,0xfffffffffffffffdULL);
    uStack_4c = FUN_00109b90(param_2,0xfffffffffffffffeULL);
    lVar4 = FUN_00109a20(param_2,0xffffffffffffffffULL);
    if (lVar4 == 0) {
      uStack_48 = 0xc2c80000;
    }
    else {
      uStack_48 = FUN_00109b90(param_2,0xffffffffffffffffULL);
    }
    FUN_00109788(param_2,0xfffffffffffffffcULL);
    *(f32*)&puVar8[0] = uStack_50;
    *(f32*)&puVar8[1] = uStack_4c;
    *(f32*)&puVar8[2] = uStack_48;
    puVar8[3] = uStack_44;
  }
  else {
    lVar4 = 0;
    if (param_4 != 0) {
      lVar4 = FUN_0042baa8(param_2,param_3);
    }
    iVar1 = (s32)lVar4;
    if (lVar4 == 0) {
      FUN_00199d68(param_2,param_3,0x4ac130);
      iVar6 = *(s32*)0x84;
    }
    else {
      iVar6 = *(s32 *)(iVar1 + 0x84);
    }
    lVar5 = (*(u64 (*)(...))*(u32*)(iVar6 + 0xc))(lVar4,0x472ce8);
    if (lVar5 == 0) {
      if (*(s32 *)(iVar1 + 0x78) == 0) {
        uStack_50 = *(u32 *)(iVar1 + 10);
        uVar3 = FUN_0038e9f8(lVar4,&uStack_50,auStack_40);
        *(u32 *)(iVar1 + 0x78) = uVar3;
        *(u8 *)(iVar1 + 4) = auStack_40[0];
        iVar1 = *(s32 *)(iVar1 + 0x78);
      }
      else {
        iVar1 = *(s32 *)(iVar1 + 0x78);
      }
      *puVar8 = *(u32 *)(iVar1 + 0x40);
      puVar8[1] = *(u32 *)(iVar1 + 0x44);
      puVar8[2] = *(u32 *)(iVar1 + 0x48);
      puVar8[3] = *(u32 *)(iVar1 + 0x4c);
    }
    else {
      puVar2 = (u32 *)FUN_00128780(lVar4);
      *puVar8 = *puVar2;
      puVar8[1] = puVar2[1];
      puVar8[2] = puVar2[2];
      puVar8[3] = puVar2[3];
    }
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a2d8);
#endif
#ifdef NON_MATCHING
s32 FUN_0021a520(u64 param_1, u64 param_2)
{
  s32 iVar1;
  s32 iVar2;
  s32 iVar3;
  s64 lVar4;
  u64 uVar5;
  s32 iVar6;
  f32 fVar7;
  u32 uVar8;
  
  lVar4 = FUN_00109a20();
  if (lVar4 == 0) {
    uVar5 = FUN_00109770(param_1);
    lVar4 = FUN_00109970(param_1,param_2);
    if (lVar4 != 5) {
      FUN_00109f28(param_1,0x4ac150);
      FUN_0010a190(param_1,0xffffffffffffd8efULL);
      FUN_00109928(param_1,param_2);
      FUN_0010a1e0(param_1,0xfffffffffffffffeULL);
      param_2 = FUN_00109770(param_1);
    }
    FUN_0010a228(param_1,param_2,1);
    fVar7 = (f32)FUN_00109b90(param_1,0xffffffffffffffffULL);
    uVar8 = 0;
    if (0.0f <= fVar7) {
      uVar8 = (s32)fVar7 * (u32)(fVar7 < 255.0f) | (u32)(fVar7 >= 255.0f) * 0x437f0000;
    }
    iVar6 = FUN_0030c984(uVar8);
    FUN_0010a228(param_1,param_2,2);
    fVar7 = (f32)FUN_00109b90(param_1,0xffffffffffffffffULL);
    if (fVar7 < 0.0f) {
      uVar8 = 0;
    }
    else {
      uVar8 = (s32)fVar7 * (u32)(fVar7 < 255.0f) | (u32)(fVar7 >= 255.0f) * 0x437f0000;
    }
    iVar1 = FUN_0030c984(uVar8);
    FUN_0010a228(param_1,param_2,3);
    fVar7 = (f32)FUN_00109b90(param_1,0xffffffffffffffffULL);
    if (fVar7 < 0.0f) {
      uVar8 = 0;
    }
    else {
      uVar8 = (s32)fVar7 * (u32)(fVar7 < 255.0f) | (u32)(fVar7 >= 255.0f) * 0x437f0000;
    }
    iVar2 = FUN_0030c984(uVar8);
    FUN_0010a228(param_1,param_2,4);
    lVar4 = FUN_00109a20(param_1,0xffffffffffffffffULL);
    if (lVar4 == 0) {
      iVar3 = 0xff;
    }
    else {
      fVar7 = (f32)FUN_00109b90(param_1,0xffffffffffffffffULL);
      if (fVar7 < 0.0f) {
        uVar8 = 0;
      }
      else {
        uVar8 = (s32)fVar7 * (u32)(fVar7 < 255.0f) | (u32)(fVar7 >= 255.0f) * 0x437f0000;
      }
      iVar3 = FUN_0030c984(uVar8);
    }
    FUN_00109788(param_1,uVar5);
    iVar6 = iVar3 + iVar2 * 0x100 + iVar1 * 0x10000 + iVar6 * 0x1000000;
  }
  else {
    fVar7 = (f32)FUN_0019a318(param_1,param_2);
    iVar6 = (s32)fVar7;
  }
  return iVar6;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a520);
#endif
#ifdef NON_MATCHING
u64 FUN_0021a7a8(u64 param_1, u64 param_2, u64 param_3)
{
  s64 lVar1;
  u32 *puVar2;
  f32 uStack_30;
  f32 uStack_2c;
  f32 uStack_28;
  u32 uStack_24;
  
  lVar1 = FUN_00109970(param_2,param_3);
  if (lVar1 == 5) {
    FUN_0010a228(param_2,param_3,1);
    uStack_30 = FUN_0019a318(param_2,0xffffffffffffffffULL);
    FUN_0010a228(param_2,param_3,2);
    lVar1 = FUN_00109a20(param_2,0xffffffffffffffffULL);
    uStack_2c = uStack_30;
    if (lVar1 != 0) {
      uStack_2c = FUN_00109b90(param_2,0xffffffffffffffffULL);
    }
    FUN_0010a228(param_2,param_3,3);
    lVar1 = FUN_00109a20(param_2,0xffffffffffffffffULL);
    uStack_28 = uStack_30;
    if (lVar1 != 0) {
      uStack_28 = FUN_00109b90(param_2,0xffffffffffffffffULL);
    }
    FUN_00109788(param_2,0xfffffffffffffffcULL);
  }
  else {
    uStack_30 = FUN_0019a318(param_2,param_3);
    uStack_2c = uStack_30;
    uStack_28 = uStack_30;
  }
  puVar2 = (u32 *)param_1;
  *(f32*)puVar2 = uStack_30;
  *(f32*)&puVar2[1] = uStack_2c;
  *(f32*)&puVar2[2] = uStack_28;
  puVar2[3] = uStack_24;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a7a8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021A8C8);
#endif
#ifdef NON_MATCHING
u32 FUN_0021a960(u64 param_1)
{
  f32 fVar1;
  
  fVar1 = (f32)FUN_00109b90(param_1,1);
  FUN_00109e80((f32)*(s32 *)(&D_006EDFEC + (s32)fVar1 * 4),param_1);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a960);
#endif
u32 FUN_0021a9b8(u64 param_1)
{
  FUN_0010a148(param_1,*(s32 *)((u8 *)D_006EDFF4 + 4) == 0);
  return 1;
}
#ifdef NON_MATCHING
u32 FUN_0021a9e8(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 uVar2;
  
  iVar1 = D_006EDFF4[1];
  if (iVar1 == 0) {
    FUN_00109e68();
  }
  else {
    uVar2 = *(u32 *)(iVar1 * 4 + *D_006EDFF4 + -4);
    if (iVar1 != 0) {
      D_006EDFF4[1] = iVar1 + -1;
    }
    FUN_00109e80((f32)uVar2);
  }
  return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a9e8);
#endif
#ifdef NON_MATCHING
u32 FUN_0021aa78(u64 param_1)
{
  u64 uVar1;
  u64 uVar2;
  u32 uVar3;
  u32 uVar4;
  f32 fVar5;
  
  f32 fTmp1 = FUN_00109b90(param_1,1);
  uVar1 = FUN_0030c984(fTmp1);
  f32 fTmp2 = FUN_00109b90(param_1,2);
  uVar2 = FUN_0030c984(fTmp2);
  uVar1 = uVar1 & uVar2;
  fVar5 = (f32)FUN_00109b90(param_1,3);
  uVar3 = (u32)(s32)fVar5;
  if ((s32)uVar3 < 1) {
    if ((s32)uVar3 < 0) {
      uVar1 = (u64)(s32)((u32)uVar1 >> (-uVar3 & 0x1f));
    }
  }
  else {
    uVar1 = (u64)(s32)((u32)uVar1 << (uVar3 & 0x1f));
  }
  if ((s64)uVar1 < 0) {
    fVar5 = (f32)(s32)(uVar1 & 0xffffffff);
  }
  else {
    fVar5 = (f32)(s32)uVar1;
  }
  FUN_00109e80(fVar5,param_1);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aa78);
#endif
#ifdef NON_MATCHING
void FUN_0021ab40(u32 param_1)
{
  u16 uStack_30;
  u8 uStack_2e;
  u32 uStack_2c;
  u8 auStack_20 [2];
  u16 uStack_1e;
  
  uStack_2e = D_006EE230;
  uStack_30 = 8;
  uStack_1e = 0;
  uStack_2c = param_1;
  FUN_00328978(&uStack_30,*(u16 *)(D_006EDF34 + 0x3c),auStack_20,1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ab40);
#endif
#ifdef NON_MATCHING
u64 FUN_0021ab90(u64 param_1)
{
  s64 lVar1;
  f32 fVar2;
  
  lVar1 = FUN_00109a20(param_1,0xffffffffffffffffULL);
  if (lVar1 != 0) {
    fVar2 = (f32)FUN_00109b90(param_1,0xffffffffffffffffULL);
    FUN_0021ab40((s32)fVar2);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ab90);
#endif
#ifdef NON_MATCHING
u64 FUN_0021abe0(u64 _a0, u64 _a1)
{
  s32 iStack_20;
  s32 iStack_1c;
  
  iStack_1c = (s32)((u64)*D_006EDFF4 >> 0x20);
  iStack_20 = (s32)*D_006EDFF4;
  if (iStack_1c != 0) {
    if (iStack_1c != 0) {
      iStack_1c = iStack_1c + -1;
    }
    for (; iStack_1c != 0; iStack_1c = iStack_1c + -1) {
    }
  }
  if (iStack_20 != 0) {
    FUN_002bd1d8();
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021abe0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021ac60(u64 param_1)
{
  s64 lVar1;
  f32 fVar2;
  f32 fVar3;
  
  lVar1 = FUN_00109a20(param_1,1);
  if ((lVar1 != 0) && (lVar1 = FUN_00109a20(param_1,2), lVar1 != 0)) {
    fVar2 = (f32)FUN_00109b90(param_1,1);
    fVar3 = (f32)FUN_00109b90(param_1,2);
    *(s32 *)(&D_006EDFF8 + (s32)fVar2 * 4) = (s32)fVar3;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ac60);
#endif
#ifdef NON_MATCHING
u8 FUN_0021acf0(u64 param_1)
{
  s64 lVar1;
  f32 fVar2;
  
  lVar1 = FUN_00109a20(param_1,1);
  if (lVar1 != 0) {
    fVar2 = (f32)FUN_00109b90(param_1,1);
    FUN_00109e80((f32)*(s32 *)(&D_006EDFF8 + (s32)fVar2 * 4),param_1);
  }
  return lVar1 != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021acf0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021ad68(u64 param_1)
{
  s64 lVar1;
  f32 fVar2;
  
  lVar1 = FUN_00109a20(param_1,1);
  if ((lVar1 != 0) && (lVar1 = FUN_00109970(param_1,2), lVar1 == 1)) {
    fVar2 = (f32)FUN_00109b90(param_1,1);
    lVar1 = FUN_00109be8(param_1,2);
    *(u32 *)(&D_006EE000 + (s32)fVar2 * 4) = (u32)(lVar1 != 0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ad68);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021AE00);
#endif
u64 FUN_0021ae08(u64 _a0, u64 _a1)
{
  FUN_003cbe38();
  return 0;
}
u32 FUN_0021ae28(u64 param_1)
{
  u8 auStack_30 [32];
  
  FUN_0021a2d8((u64)auStack_30,param_1,1,1);
  FUN_00109b90(param_1,2);
  FUN_00109b90(param_1,3);
  FUN_0010a148(param_1,0);
  return 1;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_0021ae88(u64 param_1)
{
  if (D_00486E08 == 0) {
    FUN_0010a148(param_1,1);
  }
  else {
    FUN_0010a148(param_1,0);
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ae88);
#endif
#ifdef NON_MATCHING
u32 FUN_0021aec8(u64 param_1)
{
  s32 iVar1;
  
  iVar1 = FUN_004769a0();
  FUN_00109e80((f32)*(u32 *)(iVar1 + 4),param_1);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aec8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021AF30);
#endif
void FUN_0021af40(u64 _a0, u64 _a1)
{
  D_004CD32C = 0;
  return;
}
void FUN_0021af50(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021af58(u64 param_1)
{
  FUN_00254b90(param_1,(s32)param_1 + 0x10,6,0x50def8);
  FUN_00256588(D_0050DEF8,D_0050DEFC,D_0050DF00,D_0050DF04,D_0050DF08,D_0050DF0C,
               param_1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021af58);
#endif
#ifdef NON_MATCHING
u64 FUN_0021afc8(s32 param_1)
{
  FUN_00254b90(param_1,param_1 + 0x10,4,(u64)&D_0050DEF8);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021afc8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021aff8(u64 param_1)
{
  FUN_00254b90(param_1,(s32)param_1 + 0x10,2,0x50def8);
  if (D_0048F4F8 == 0) {
    FUN_00471458(0);
  }
  FUN_0023d570(D_0048F4F8,D_0050DEF8,D_0050DEFC);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aff8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b068(s32 param_1)
{
  u16 uVar1;
  s64 lVar2;
  bool bVar3;
  bool bVar4;
  
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  lVar2 = FUN_0023d050(D_0048F4F8);
  if (*(char *)(param_1 + 0x20c) == '\0') {
    bVar4 = lVar2 != 0;
  }
  else {
    bVar4 = lVar2 != 1;
  }
  uVar1 = *(u16 *)(param_1 + 0x206);
  if (uVar1 == 0) {
    *(bool *)(param_1 + 0x209) = bVar4;
  }
  else {
    *(u16 *)(param_1 + 0x206) = uVar1 - 1;
    if (uVar1 < 9) {
      bVar3 = false;
      if (*(char *)(param_1 + 0x209) != '\0') {
        bVar3 = bVar4;
      }
      *(bool *)(param_1 + 0x209) = bVar3;
    }
    else {
      bVar3 = true;
      if (*(char *)(param_1 + 0x209) == '\0') {
        bVar3 = bVar4;
      }
      *(bool *)(param_1 + 0x209) = bVar3;
      if (*(u16 *)(param_1 + 0x206) < 0x15) {
        *(u16 *)(param_1 + 0x206) = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b068);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b130(s32 param_1)
{
  u16 uVar1;
  s64 lVar2;
  bool bVar3;
  bool bVar4;
  
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  lVar2 = FUN_002419f8(D_0048F4F8);
  if (*(char *)(param_1 + 0x20c) == '\0') {
    bVar4 = lVar2 != 0;
  }
  else {
    bVar4 = lVar2 != 1;
  }
  uVar1 = *(u16 *)(param_1 + 0x206);
  if (uVar1 == 0) {
    *(bool *)(param_1 + 0x209) = bVar4;
  }
  else {
    *(u16 *)(param_1 + 0x206) = uVar1 - 1;
    if (uVar1 < 9) {
      bVar3 = false;
      if (*(char *)(param_1 + 0x209) != '\0') {
        bVar3 = bVar4;
      }
      *(bool *)(param_1 + 0x209) = bVar3;
    }
    else {
      bVar3 = true;
      if (*(char *)(param_1 + 0x209) == '\0') {
        bVar3 = bVar4;
      }
      *(bool *)(param_1 + 0x209) = bVar3;
      if (*(u16 *)(param_1 + 0x206) < 0x15) {
        *(u16 *)(param_1 + 0x206) = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b130);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021B1F8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b200(u64 param_1)
{
  FUN_00254b90(param_1,(s32)param_1 + 0x10,2,0x50def8);
  D_004CD330 = D_0050DEF8;
  D_004CD334 = D_0050DEFC;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b200);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b258(u64 param_1)
{
  u16 uVar1;
  bool bVar2;
  s32 iVar3;
  
  iVar3 = (s32)param_1;
  FUN_00254b90(param_1,iVar3 + 0x10,1,0x50def8);
  uVar1 = *(u16 *)(iVar3 + 0x206);
  bVar2 = *(char *)(iVar3 + 0x20c) != '\0';
  if (uVar1 == 0) {
    *(bool *)(iVar3 + 0x209) = bVar2;
  }
  else {
    *(u16 *)(iVar3 + 0x206) = uVar1 - 1;
    if (uVar1 < 9) {
      *(bool *)(iVar3 + 0x209) = *(char *)(iVar3 + 0x209) != '\0' && bVar2;
    }
    else {
      *(bool *)(iVar3 + 0x209) = *(char *)(iVar3 + 0x209) != '\0' || bVar2;
      if (*(u16 *)(iVar3 + 0x206) < 0x15) {
        *(u16 *)(iVar3 + 0x206) = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b258);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b2f8(u64 param_1)
{
  u16 uVar1;
  bool bVar2;
  bool bVar3;
  s32 iVar4;
  
  iVar4 = (s32)param_1;
  FUN_00254b90(param_1,iVar4 + 0x10,1,0x50def8);
  bVar2 = D_004CD118 == D_0050DEF8;
  if (*(char *)(iVar4 + 0x20c) != '\0') {
    bVar2 = !bVar2;
  }
  uVar1 = *(u16 *)(iVar4 + 0x206);
  if (uVar1 == 0) {
    *(bool *)(iVar4 + 0x209) = bVar2;
  }
  else {
    *(u16 *)(iVar4 + 0x206) = uVar1 - 1;
    if (uVar1 < 9) {
      bVar3 = false;
      if (*(char *)(iVar4 + 0x209) != '\0') {
        bVar3 = bVar2;
      }
      *(bool *)(iVar4 + 0x209) = bVar3;
    }
    else {
      bVar3 = true;
      if (*(char *)(iVar4 + 0x209) == '\0') {
        bVar3 = bVar2;
      }
      *(bool *)(iVar4 + 0x209) = bVar3;
      if (*(u16 *)(iVar4 + 0x206) < 0x15) {
        *(u16 *)(iVar4 + 0x206) = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b2f8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b3c0(u64 param_1)
{
  s32 iVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  f32 fVar6;
  s32 iVar7;
  s32 iVar8;
  s32 iVar9;
  s32 iVar10;
  s64 lVar11;
  s32 iVar12;
  u32 uVar13;
  u32 uVar14;
  f32 fVar15;
  f32 fStack_110;
  f32 fStack_10c;
  f32 fStack_108;
  u32 uStack_104;
  f32 fStack_100;
  f32 fStack_fc;
  f32 fStack_f8;
  u32 uStack_f4;
  f32 fStack_f0;
  f32 fStack_ec;
  f32 fStack_e8;
  u32 uStack_e4;
  f32 fStack_e0;
  f32 fStack_dc;
  f32 fStack_d8;
  u32 uStack_d4;
  f32 fStack_d0;
  f32 fStack_cc;
  f32 fStack_c8;
  u32 uStack_c4;
  f32 fStack_90;
  f32 fStack_8c;
  f32 fStack_88;
  u32 uStack_84;
  u32 uStack_80;
  u32 uStack_7c;
  u32 uStack_78;
  u8 auStack_70 [16];
  
  iVar12 = (s32)param_1;
  FUN_00254b90(param_1,iVar12 + 0x10,0xd,0x50def8);
  fVar6 = D_0050DF24;
  uVar4 = D_0050DF18;
  uVar3 = D_0050DF14;
  uVar2 = D_0050DF10;
  fStack_110 = D_0050DEF8;
  fStack_10c = D_0050DEFC;
  fStack_108 = D_0050DF00;
  fStack_f0 = D_0050DF04 - D_0050DEF8;
  fStack_ec = D_0050DF08 - D_0050DEFC;
  fStack_e8 = D_0050DF0C - D_0050DF00;
  uStack_f4 = uStack_e4;
  fVar15 = fStack_f0 * fStack_f0 + fStack_ec * fStack_ec + fStack_e8 * fStack_e8;
  if (fVar15 <= 0.0f) {
    fStack_100 = 1.0f;
    fStack_fc = fStack_ec;
    fStack_f8 = fStack_e8;
  }
  else {
    fVar15 = 1.0f / sqrtf(fVar15);
    fStack_100 = fStack_f0 * fVar15;
    fStack_fc = fStack_ec * fVar15;
    fStack_f8 = fStack_e8 * fVar15;
  }
  iVar1 = *(s32 *)(iVar12 + 0x10);
  uVar14 = D_0050DF28 & 1;
  uVar13 = (s32)D_0050DF28 >> 1;
  iVar7 = FUN_0030c984(D_0050DF04);
  uVar5 = D_0050DF1C;
  fVar15 = D_0050DF20;
  iVar8 = FUN_0030c984(D_0050DF08);
  iVar9 = FUN_0030c984(D_0050DF0C);
  iVar10 = FUN_0030c984(fVar6);
  iVar10 = iVar12 + iVar1 + iVar7 + iVar8 + iVar9 + iVar10;
  fStack_ec = fStack_10c + fStack_fc * 130.0f;
  fStack_e8 = fStack_108 + fStack_f8 * 130.0f;
  fStack_f0 = fStack_110 + fStack_100 * 130.0f;
  fStack_e0 = fStack_110;
  fStack_dc = fStack_10c;
  fStack_d8 = fStack_108;
  uStack_d4 = uStack_104;
  if (((uVar13 & 1) == 0) &&
     (lVar11 = FUN_001908c0(&fStack_110,&fStack_f0,&fStack_d0,auStack_70,1,0,0,0), lVar11 != 0)) {
    fStack_e0 = fStack_d0;
    fStack_dc = fStack_cc;
    fStack_d8 = fStack_c8 + fVar6 + fVar6;
    uStack_d4 = uStack_c4;
    if (fStack_108 < fStack_d8) {
      fStack_d8 = fStack_108;
    }
    FUN_003899b0(fVar6 + fVar6,0,0,-fVar6 + -fVar6,12.0f,1.0f,80.0f,0,iVar10,2,
                 D_0048917C,&fStack_e0,(s16)uVar5,uVar2 & 0xff,uVar3 & 0xff,uVar4 & 0xff);
  }
  fStack_90 = fStack_e0;
  fStack_8c = fStack_dc;
  fStack_88 = fStack_d8;
  uStack_84 = uStack_d4;
  uStack_80 = 0;
  uStack_7c = 0;
  uStack_78 = 0xbf800000;
  FUN_0040e1d0(fVar6 + fVar6,(f32)(s32)uVar2,(f32)(s32)uVar3,(f32)(s32)uVar4,1,&fStack_90,
               &uStack_80,1,1);
  if (uVar14 == 0) {
    FUN_0027dd10(fVar15 * 3.0f,50.0f,0,1.5f,iVar10,uVar2 & 0xff,uVar3 & 0xff,uVar4 & 0xff,
                 uVar5 & 0xff,&fStack_110,0,0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b3c0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b7a0(u64 param_1)
{
  s32 iVar1;
  
  iVar1 = (s32)param_1 + 0x10;
  FUN_00254b90(param_1,iVar1,1,0x50def8);
  FUN_00254f70(param_1,iVar1,1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b7a0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b7f8(u64 param_1)
{
  u32 uVar1;
  u32 uVar2;
  
  FUN_00254b90(param_1,(s32)param_1 + 0x10,2,0x50def8);
  uVar2 = D_0050DEFC;
  uVar1 = D_0050DEF8;
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  FUN_0023d3a0(D_0048F4F8,uVar1,uVar2);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b7f8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b870(u64 param_1)
{
  u32 uVar1;
  u64 uVar2;
  s32 iVar3;
  
  iVar3 = (s32)param_1 + 0x10;
  FUN_00254b90(param_1,iVar3,1,0x50def8);
  uVar1 = D_0050DEF8;
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  uVar2 = FUN_0023d158(D_0048F4F8,uVar1);
  if (-1 < (s64)uVar2) {
    uVar2 = uVar2 | 0x1000000;
  }
  D_0050DEF8 = (u32)uVar2;
  FUN_00254f70(param_1,iVar3,1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b870);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b918(u64 param_1)
{
  u32 uVar1;
  s32 iVar2;
  u8 auStack_50 [16];
  u32 auStack_40 [4];
  
  iVar2 = (s32)param_1 + 0x10;
  FUN_00254b90(param_1,iVar2,1,0x50def8);
  uVar1 = D_0050DEF8;
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  FUN_0023d1f0(D_0048F4F8,uVar1,auStack_50,auStack_40);
  D_0050DEF8 = auStack_40[0];
  FUN_00254f70(param_1,iVar2,1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b918);
#endif
#ifdef NON_MATCHING
u64 FUN_0021b9b8(u64 param_1)
{
  u32 uVar1;
  s32 iVar2;
  u32 uStack_60;
  u32 uStack_5c;
  u32 uStack_58;
  u8 auStack_50 [16];
  
  iVar2 = (s32)param_1 + 0x10;
  FUN_00254b90(param_1,iVar2,1,0x50def8);
  uVar1 = D_0050DEF8;
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  FUN_0023d1f0(D_0048F4F8,uVar1,&uStack_60,auStack_50);
  D_0050DEF8 = uStack_60;
  D_0050DEFC = uStack_5c;
  D_0050DF00 = uStack_58;
  FUN_00254f70(param_1,iVar2,3);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b9b8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021ba78(s32 param_1)
{
  FUN_00254b90(param_1,param_1 + 0x10,1,0x50def8);
  if (D_0050DEF8 == 0) {
    D_00486520 = 0xbf800000;
  }
  else {
    D_00486520 = 0;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ba78);
#endif
#ifdef NON_MATCHING
u64 FUN_0021bad0(u64 param_1)
{
  FUN_00254b90(param_1,(s32)param_1 + 0x10,1,0x50def8);
  D_0048A9C0 = (u32)(D_0050DEF8 != 0);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bad0);
#endif
#ifdef NON_MATCHING
u64 FUN_0021bb18(u64 param_1)
{
  s32 iVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  f32 fVar5;
  s32 iVar6;
  s32 iVar7;
  s32 iVar8;
  s32 iVar9;
  u32 uStack_60;
  u32 uStack_5c;
  u32 uStack_58;
  
  iVar9 = (s32)param_1;
  FUN_00254b90(param_1,iVar9 + 0x10,8,0x50def8);
  fVar5 = D_0050DF14;
  uStack_60 = D_0050DEF8;
  uStack_58 = D_0050DF00;
  uStack_5c = D_0050DEFC;
  iVar1 = *(s32 *)(iVar9 + 0x10);
  iVar6 = FUN_0030c984(D_0050DEF8);
  uVar4 = D_0050DF10;
  iVar7 = FUN_0030c984(uStack_5c);
  uVar3 = D_0050DF08;
  uVar2 = D_0050DF04;
  iVar8 = FUN_0030c984(uStack_58);
  FUN_003899b0(fVar5 + fVar5,0,0,-fVar5 + -fVar5,12.0f,1.0f,200.0f,0,
               iVar9 + iVar1 + iVar6 + iVar7 + iVar8,1,D_004891A4,&uStack_60,(s16)uVar4,
               uVar2 & 0xff,uVar3 & 0xff,D_0050DF0C & 0xff);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bb18);
#endif
#ifdef NON_MATCHING
u64 FUN_0021bc50(u64 param_1)
{
  s32 iVar1;
  u32 uVar2;
  f32 fVar3;
  s32 iVar4;
  s32 iVar5;
  s32 iVar6;
  s32 iVar7;
  s64 lVar8;
  s32 iVar9;
  f32 fVar10;
  f32 fStack_d0;
  f32 fStack_cc;
  f32 fStack_c8;
  u32 uStack_c4;
  f32 fStack_c0;
  f32 fStack_bc;
  f32 fStack_b8;
  u32 uStack_b4;
  f32 fStack_b0;
  f32 fStack_ac;
  f32 fStack_a8;
  u32 uStack_a4;
  f32 fStack_a0;
  f32 fStack_9c;
  f32 fStack_98;
  u32 uStack_94;
  f32 fStack_90;
  u32 uStack_8c;
  f32 fStack_88;
  u32 uStack_84;
  u8 auStack_50 [16];
  
  iVar9 = (s32)param_1;
  FUN_00254b90(param_1,iVar9 + 0x10,9,0x50def8);
  fVar3 = D_0050DF14;
  fStack_d0 = D_0050DEF8;
  fStack_cc = D_0050DEFC;
  fStack_c8 = D_0050DF00;
  fStack_b0 = D_0050DF04 - D_0050DEF8;
  fStack_ac = D_0050DF08 - D_0050DEFC;
  fStack_a8 = D_0050DF0C - D_0050DF00;
  uStack_b4 = uStack_a4;
  fVar10 = fStack_b0 * fStack_b0 + fStack_ac * fStack_ac + fStack_a8 * fStack_a8;
  if (fVar10 <= 0.0f) {
    fStack_c0 = 1.0f;
    fStack_bc = fStack_ac;
    fStack_b8 = fStack_a8;
  }
  else {
    fVar10 = 1.0f / sqrtf(fVar10);
    fStack_c0 = fStack_b0 * fVar10;
    fStack_bc = fStack_ac * fVar10;
    fStack_b8 = fStack_a8 * fVar10;
  }
  iVar1 = *(s32 *)(iVar9 + 0x10);
  iVar4 = FUN_0030c984(D_0050DF04);
  uVar2 = D_0050DF10;
  iVar5 = FUN_0030c984(D_0050DF08);
  iVar6 = FUN_0030c984(D_0050DF0C);
  iVar7 = FUN_0030c984(fVar3);
  fStack_ac = fStack_cc + fStack_bc * 130.0f;
  fStack_a8 = fStack_c8 + fStack_b8 * 130.0f;
  fStack_b0 = fStack_d0 + fStack_c0 * 130.0f;
  fStack_a0 = fStack_d0;
  fStack_9c = fStack_cc;
  fStack_98 = fStack_c8;
  uStack_94 = uStack_c4;
  lVar8 = FUN_001908c0(&fStack_d0,&fStack_b0,&fStack_90,auStack_50,1,0,0,0);
  if (lVar8 != 0) {
    fStack_a0 = fStack_90;
    fStack_9c = (f32)uStack_8c;
    fStack_98 = fStack_88 + fVar3 + fVar3;
    uStack_94 = uStack_84;
    if (fStack_c8 < fStack_98) {
      fStack_98 = fStack_c8;
    }
    FUN_003899b0(fVar3 + fVar3,0,0,-fVar3 + -fVar3,12.0f,1.0f,120.0f,0,
                 iVar9 + iVar1 + iVar4 + iVar5 + iVar6 + iVar7,1,D_0048916C,&fStack_a0,
                 (s16)uVar2,0,0,0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bc50);
#endif
#ifdef NON_MATCHING
u64 FUN_0021bf10(u64 param_1)
{
  FUN_00254b90(param_1,(s32)param_1 + 0x10,1,0x50def8);
  D_004CD2DC = (u8)D_0050DEF8;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bf10);
#endif
#ifdef NON_MATCHING
u32 FUN_0021bf50(u64 param_1, s32 param_2)
{
  s32 iVar1;
  s32 iVar2;
  u64 uVar3;
  bool bVar4;
  s32 iVar5;
  s32 iStack_90;
  s32 aiStack_70 [4];
  s32 iStack_60;
  s32 iStack_50;
  u32 uStack_4c;
  s32 iStack_40;
  u32 uStack_3c;
  s32 aiStack_30 [4];
  s32 iStack_20;
  
  iVar5 = (s32)param_1;
  iStack_90 = *(s32 *)(iVar5 + 4);
  iVar2 = *(s32 *)(iStack_90 + 4);
  if (iVar2 == 0) {
    iVar2 = *(s32 *)(iVar5 + 4);
  }
  else {
    iVar1 = *(s32 *)(iVar2 + 0x10);
    while( true ) {
      if (iVar1 < param_2) {
        iVar2 = *(s32 *)(iVar2 + 0xc);
      }
      else {
        iStack_90 = iVar2;
        iVar2 = *(s32 *)(iVar2 + 8);
      }
      if (iVar2 == 0) break;
      iVar1 = *(s32 *)(iVar2 + 0x10);
    }
    iVar2 = *(s32 *)(iVar5 + 4);
  }
  bVar4 = false;
  if ((iStack_90 == iVar2) || ((s64)**(s16 **)(iStack_90 + 0x14) != (s64)param_2)) {
    bVar4 = true;
  }
  if (bVar4) {
    iStack_60 = iStack_90;
    iStack_20 = param_2;
    uVar3 = FUN_002bd148(0x54);
    uStack_4c = FUN_003aa3d8(uVar3,iStack_20);
    aiStack_30[0] = iStack_60;
    iStack_50 = iStack_20;
    iStack_40 = iStack_20;
    uStack_3c = uStack_4c;
    FUN_00476c40(aiStack_70,param_1,aiStack_30,&iStack_50);
    iStack_90 = aiStack_70[0];
    (**(u64 (**)(...))(*(s32 *)(*(s32 *)(aiStack_70[0] + 0x14) + 0x50) + 0x18))();
  }
  return *(u32 *)(iStack_90 + 0x14);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bf50);
#endif
#ifdef NON_MATCHING
void FUN_0021c048(u64 param_1, s32 param_2)
{
  s32 iVar1;
  s32 iVar2;
  s32 iVar3;
  s64 lVar4;
  s32 iVar5;
  s32 iVar6;
  s32 iVar7;
  
  iVar7 = (s32)param_1;
  iVar6 = *(s32 *)(iVar7 + 4);
  iVar5 = *(s32 *)(iVar6 + 4);
  if (iVar5 != 0) {
    iVar1 = *(s32 *)(iVar5 + 0x10);
    while( true ) {
      if (iVar1 < param_2) {
        iVar5 = *(s32 *)(iVar5 + 0xc);
      }
      else {
        iVar6 = iVar5;
        iVar5 = *(s32 *)(iVar5 + 8);
      }
      if (iVar5 == 0) break;
      iVar1 = *(s32 *)(iVar5 + 0x10);
    }
  }
  iVar5 = *(s32 *)(iVar7 + 4);
  iVar1 = *(s32 *)(iVar5 + 4);
  iVar3 = iVar6;
  if (iVar1 != 0) {
    iVar2 = *(s32 *)(iVar1 + 0x10);
    while( true ) {
      if (param_2 < iVar2) {
        iVar5 = iVar1;
        iVar1 = *(s32 *)(iVar1 + 8);
      }
      else {
        iVar1 = *(s32 *)(iVar1 + 0xc);
      }
      if (iVar1 == 0) break;
      iVar2 = *(s32 *)(iVar1 + 0x10);
    }
  }
  for (; iVar3 != iVar5; iVar3 = FUN_004766a8(iVar3)) {
  }
  if (iVar6 == *(s32 *)(*(s32 *)(iVar7 + 4) + 8) && iVar5 == *(s32 *)(iVar7 + 4)) {
    if (*(s32 *)(iVar7 + 8) != 0) {
      FUN_0046fd28(param_1,*(u32 *)(*(s32 *)(iVar7 + 4) + 4));
      *(s32 *)(*(s32 *)(iVar7 + 4) + 8) = *(s32 *)(iVar7 + 4);
      *(u32 *)(*(s32 *)(iVar7 + 4) + 4) = 0;
      *(s32 *)(*(s32 *)(iVar7 + 4) + 0xc) = *(s32 *)(iVar7 + 4);
      *(u32 *)(iVar7 + 8) = 0;
    }
  }
  else {
    while (iVar6 != iVar5) {
      iVar3 = FUN_004766a8(iVar6);
      iVar1 = *(s32 *)(iVar7 + 4);
      lVar4 = FUN_00476eb8(iVar6,iVar1 + 4,iVar1 + 8,iVar1 + 0xc);
      if (lVar4 != 0) {
        FUN_0046fcf0(lVar4,0x18);
      }
      *(s32 *)(iVar7 + 8) = *(s32 *)(iVar7 + 8) + -1;
      iVar6 = iVar3;
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c048);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021C1E0);
#endif
#ifdef NON_MATCHING
void FUN_0021c1f8(s32 param_1)
{
  u64 uVar1;
  u32 uVar2;
  
  uVar1 = FUN_002bd148(0x14);
  uVar2 = FUN_004019d0(uVar1);
  *(u32 *)(param_1 + 0x18) = uVar2;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c1f8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021C230);
#endif
void FUN_0021c238(u64 _a0, u64 _a1)
{
  return;
}
void FUN_0021c240(u64 _a0, u64 _a1)
{
  return;
}
void FUN_0021c248(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".word 0\n.word 0\n");
void FUN_0021c258(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021c260(u64 _a0, u64 _a1)
{
  D_0048A62C = 1;
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c260);
#endif
#ifdef NON_MATCHING
void FUN_0021c270(u64 _a0, u64 _a1)
{
  s32 iVar1;
  s64 lVar2;
  
  FUN_003cba50(0);
  iVar1 = D_0048F4F8;
  if (D_0048F4F8 == 0) {
    FUN_00471458();
    iVar1 = D_0048F4F8;
  }
  while (lVar2 = FUN_002419f8(iVar1), lVar2 == 0) {
    FUN_002411d0(iVar1,1);
  }
  FUN_003cd8a0();
  lVar2 = FUN_002bc1c8(0x51f420);
  if (lVar2 != 0) {
    FUN_002bc220(0x51f420);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c270);
#endif
#ifdef NON_MATCHING
u64 FUN_0021c300(u64 param_1, u64 param_2)
{
  u64 uVar1;
  
  if (D_00486E14 == 0) {
    D_00486E14 = 1;
    FUN_0021c270();
    FUN_002bcfc0(0x51f420);
    FUN_002e5900();
    FUN_003cc030(param_2);
    FUN_003cd8a0();
    FUN_002bcfc0(0x51f420);
    FUN_002e5900();
    D_00486E14 = 0;
    uVar1 = FUN_002bc730(param_1,param_2);
  }
  else {
    D_00486E14 = 0;
    uVar1 = 0;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c300);
#endif
#ifdef NON_MATCHING
void FUN_0021c3a8(u64 param_1, u64 param_2)
{
  FUN_002aacb8(0x51c660,0);
  FUN_002aac20(0x51c660,0);
  FUN_002bc730(param_1,param_2);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c3a8);
#endif
void FUN_0021c408(u64 param_1, u64 param_2)
{
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  FUN_0023ce30(D_0048F4F8);
  FUN_002bc730(param_1,param_2);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021c468(u64 param_1, u64 param_2)
{
  s32 iVar1;
  s32 iVar2;
  s64 lVar3;
  s64 lVar4;
  s64 lVar5;
  u64 uVar6;
  s32 iVar7;
  
  if (D_00486E18 == 0) {
    D_00486E18 = 1;
    iVar7 = 0;
    lVar3 = FUN_002bc1a8();
    iVar2 = (s32)D_00487A94;
    if (0 < *(s32 *)(D_00487A94 + 8)) {
      do {
        lVar4 = FUN_00471788(iVar2,iVar7);
        if (lVar4 == 0) {
          iVar1 = *(s32 *)(iVar2 + 8);
        }
        else {
          lVar5 = FUN_001ffa80(lVar4);
          if (lVar5 != 0) {
            FUN_0018fa50(lVar4,1);
            (**(u64 (**)(...))(*(s32 *)((s32)lVar4 + 0x5c) + 0x10))(lVar4,3);
          }
          iVar1 = *(s32 *)(iVar2 + 8);
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < iVar1);
    }
    iVar2 = (s32)D_00487A98;
    iVar7 = 0;
    if (0 < *(s32 *)(D_00487A98 + 8)) {
      do {
        lVar4 = FUN_004717d0(iVar2,iVar7);
        if (lVar4 == 0) {
          iVar1 = *(s32 *)(iVar2 + 8);
        }
        else {
          lVar5 = FUN_003e69f0(lVar4);
          if (lVar5 != 0) {
            FUN_0018fa50(lVar4,1);
            (**(u64 (**)(...))(*(s32 *)((s32)lVar4 + 0x5c) + 0x10))(lVar4,3);
          }
          iVar1 = *(s32 *)(iVar2 + 8);
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < iVar1);
    }
    lVar4 = FUN_002bc1a8(param_1);
    if (lVar4 != lVar3) {
      D_00486E18 = 0;
    }
    uVar6 = FUN_002bc730(param_1,param_2);
  }
  else {
    D_00486E18 = 0;
    uVar6 = 0;
  }
  return uVar6;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c468);
#endif
#ifdef NON_MATCHING
u64 FUN_0021c5e8(u64 _a0, u64 _a1)
{
  u32 uVar1;
  u64 uVar2;
  s64 lVar3;
  
  FUN_002bcc50(0x51f420,0x21c300);
  FUN_002bcc50(0x51c660,0x21c3a8);
  uVar2 = FUN_002bb658();
  FUN_002bcc50(uVar2,0x21c468);
  FUN_002bcc50(0x6f3db8,0x21c408);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,4,0x2000);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,8,0x400);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xc,0xc00);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x10,0xc00);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x18,0xc00);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x20,0x800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x28,0x3c00);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x30,0xc00);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x38,0xf400);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x40,0x800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x50,0x1800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x60,0x1000);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x70,0xa000);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x80,0x2800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x90,0x1800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xa0,0x800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xb0,0x45000);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xc0,0x800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xd0,0x1800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xe0,0x2800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0xf0,0x8800);
  uVar2 = FUN_002bb658();
  FUN_002bd0c8(uVar2,0x100,0x5800);
  uVar1 = FUN_0046e278();
  FUN_00408028(uVar1);
  FUN_0021c980();
  FUN_002209b8();
  if (D_0048F4F8 == 0) {
    FUN_00471458();
  }
  FUN_0023ba70(D_0048F4F8);
  if (D_0048FCB0 == 0) {
    FUN_00473e30();
  }
  D_00486E1C = 0;
  lVar3 = FUN_002d78e0(0x14,0);
  if (lVar3 != 0) {
    FUN_002e5688(0x51f420);
    FUN_0021cb98();
    FUN_0021ca70();
    FUN_0021cad0(0);
    FUN_003b9ae0();
    FUN_0021ed88();
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c5e8);
#endif
#ifdef NON_MATCHING
u64 FUN_0021c928(u64 param_1, u64 param_2)
{
  s64 lVar1;
  u64 uVar2;
  
  FUN_004431d8();
  lVar1 = FUN_0021c260(param_1,param_2);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = FUN_0021c5e8(param_1,param_2);
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c928);
#endif
#ifdef NON_MATCHING
void FUN_0021c980(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 *puVar2;
  
  FUN_00179230();
  FUN_0021c248();
  FUN_00179268();
  FUN_0021c238();
  FUN_0021c240();
  FUN_0021cd18();
  FUN_002836b0();
  iVar1 = FUN_002852a8(0);
  *(u16 *)(iVar1 + 0x92) = 0;
  puVar2 = (u32 *)FUN_004769a0();
  *puVar2 = 0;
  D_00489F84 = 0;
  D_00489F88 = 0;
  D_00489F80 = 1;
  if (D_0048F3D0 == 0) {
    FUN_00470fa8();
  }
  FUN_002af100(D_0048F3D0,0);
  if (D_0048F3D0 == 0) {
    FUN_00470fa8();
  }
  FUN_002af660(D_0048F3D0,0);
  FUN_00277d00(0x510480);
  D_00489F80 = 1;
  D_00489F84 = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c980);
#endif
#ifdef NON_MATCHING
void FUN_0021ca70(u64 _a0, u64 _a1)
{
  FUN_0040d7d8();
  FUN_0040d8b8(0x4ac5f8,0,1000000);
  FUN_0040d8b8(0x4ac618,0,10);
  FUN_0040d898();
  FUN_0045cfb8(0x70000000,0,0x4000);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ca70);
#endif
#ifdef NON_MATCHING
void FUN_0021cad0(s32 param_1)
{
  if (param_1 == 1) {
    FUN_0021dbb0(0);
    D_00486DF8 = 1;
  }
  else {
    if (D_00486DF8 == 0) {
      FUN_0021dbb0(0);
    }
    else if (D_0048A670 != 0) {
      FUN_00370480(3,3,0x280,0x1c0,0,0x280,0x1c0,0);
      FUN_003321f0();
    }
    FUN_0021e170(0,0,0x4ac638,0);
    FUN_0021e170(0,0,0,0);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cad0);
#endif
#ifdef NON_MATCHING
void FUN_0021cb98(u64 _a0, u64 _a1)
{
  u64 uVar1;
  u64 uVar2;
  s32 iVar3;
  u64 uVar4;
  
  iVar3 = 99;
  uVar4 = 0;
  uVar1 = FUN_00277688(0x510480,0);
  do {
    iVar3 = iVar3 + -1;
    FUN_00284390();
  } while (-1 < iVar3);
  if ((D_004CD338 != 0) || (D_004CD33C != 0)) {
    uVar1 = 1;
    uVar4 = 1;
  }
  if (uVar1 == 0) {
    D_0048A668 = 1;
  }
  else if (uVar1 < 4) {
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    FUN_003fb130(D_0048A2A0);
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    FUN_003fa960(D_0048A2A0);
    D_0048A66C = 1;
    FUN_0021cad0(1);
    uVar2 = FUN_00471400();
    FUN_003b8320(uVar2);
    FUN_00175198(9,6);
    uVar2 = FUN_00471400();
    FUN_003b7c80(uVar2,uVar4);
    D_0048A66C = 0;
    FUN_003f3c20();
    uVar4 = FUN_00471400();
    FUN_003b83d8(uVar4);
    FUN_003325f0();
    FUN_00370668();
    FUN_00317930(0x520f90);
    D_0048A670 = 1;
    iVar3 = FUN_00471400();
    *(u32 *)(iVar3 + 0x30) = 0;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cb98);
#endif
void FUN_0021cd18(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_0021cd20(u8 param_1, u8 param_2, u8 param_3, u8 param_4, u8 param_5, u8 param_6, s16 param_7)
{
  s64 lVar1;
  u32 uVar2;
  u8 uStack_70;
  u8 uStack_6f;
  u8 uStack_6e;
  u8 uStack_6d;
  u8 uStack_6c;
  u8 uStack_6b;
  u8 uStack_6a;
  u8 uStack_69;
  u8 auStack_60 [16];
  
  FUN_002653f0();
  uStack_6d = (u8)param_7;
  uStack_70 = param_1;
  uStack_6f = param_2;
  uStack_6e = param_3;
  uStack_6c = param_4;
  uStack_6b = param_5;
  uStack_6a = param_6;
  uStack_69 = uStack_6d;
  f32 fTmp_uVar2 = FUN_0044a3c0(D_00487484 * 0.008726647f);
  FUN_001ab9e0(fTmp_uVar2,D_00487488,D_0051E490,0);
  FUN_0036ebf8(D_0051E490);
  lVar1 = FUN_002d7870(D_0051E490);
  if (lVar1 == 0) {
    uVar2 = 0;
  }
  else {
    FUN_0018f4a0(D_0051E490,&uStack_70,6);
    FUN_003dfc50();
    if (param_7 != 0) {
      FUN_002bf1d8(0,0,640.0f,448.0f,auStack_60);
      FUN_003e0c18(auStack_60,&uStack_6c,&uStack_6c,&uStack_70,&uStack_70);
    }
    uVar2 = 1;
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cd20);
#endif
#ifdef NON_MATCHING
u32 FUN_0021ce80(u16 param_1, u16 param_2, u16 param_3, u16 param_4, u16 param_5, u16 param_6, u16 param_7)
{
  bool bVar1;
  s32 iVar2;
  s64 lVar3;
  u32 uVar4;
  
  f32 fTmp_uVar4 = FUN_0044a3c0(D_00487484 * 0.008726647f);
  FUN_002653f0();
  FUN_001ab9e0(fTmp_uVar4,D_00487488,D_0051E490,0);
  FUN_0036ebf8(D_0051E490);
  lVar3 = FUN_002d7870(D_0051E490);
  if (lVar3 == 0) {
    uVar4 = 0;
  }
  else {
    bVar1 = false;
    if ((*(s16 *)(&D_006F4540 + (u32)D_006F4520 * 0x270) == 0x10) &&
       (lVar3 = FUN_0024a2d0(), lVar3 != 0)) {
      iVar2 = FUN_0024a2d0();
      bVar1 = *(s32 *)(iVar2 + 0x354) - 4U < 2;
    }
    if (bVar1) {
      FUN_0018f4a0(D_0051E490,0x4ff858,7);
    }
    else {
      FUN_0018f4a0(D_0051E490,0x4ff858,6);
    }
    FUN_003814a0(0x6f44d0);
    FUN_00175198(1,D_004874C8);
    FUN_00175198(7,2);
    FUN_0018ddc0(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    uVar4 = 1;
  }
  return uVar4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ce80);
#endif
void FUN_0021d048(u64 _a0, u64 _a1)
{
  FUN_0018e380();
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021d068(u64 _a0, u64 _a1)
{
  u32 uVar1;
  s32 iVar2;
  u32 uVar3;
  u32 uVar4;
  u64 uVar5;
  s64 lVar6;
  u64 uVar7;
  s32 iVar8;
  s32 iVar9;
  u32 uVar10;
  u8 uStack_90;
  u8 uStack_8f;
  u8 uStack_8e;
  u8 bStack_8d;
  u64 uStack_80;
  u64 uStack_78;
  u64 uStack_70;
  u64 uStack_68;
  
  uVar5 = FUN_00471400();
  lVar6 = FUN_003b5130(uVar5);
  if ((lVar6 == 0) || (iVar2 = FUN_00471400(), *(s32 *)(iVar2 + 0x58) != 0)) {
    if ((D_00486DE0 == 0) && (D_0048748F == 0)) {
      if (D_0048F3D0 == 0) {
        FUN_00470fa8(0);
      }
      uVar7 = FUN_002af108(D_0048F3D0);
      if (0xff < uVar7) {
        return;
      }
    }
    uVar5 = FUN_0021dbf0(0);
    uVar10 = (u32)D_0048748F;
    FUN_002bf1a8();
    if (D_0048F3D0 == 0) {
      FUN_00470fa8();
    }
    uVar3 = FUN_002af108(D_0048F3D0);
    uVar4 = 0x100;
    if (uVar3 < 0x101) {
      uVar4 = uVar3;
    }
    if (D_006F4C9C != 0) {
      uVar10 = 0;
    }
    uVar3 = 0x32;
    if (0x32 < (s32)uVar4) {
      uVar3 = uVar4;
    }
    if (uVar10 + 0x100 == uVar3) {
      bStack_8d = 0;
      uStack_8e = 0;
      uStack_8f = 0;
      uStack_90 = 0;
    }
    else {
      iVar2 = (uVar10 + 0x100) - uVar3;
      if (iVar2 == 0) {
        /* trap(7); */
      }
      iVar9 = (0x100 - uVar10) * uVar3;
      iVar8 = iVar9 + 0xff;
      if (-1 < iVar9) {
        iVar8 = iVar9;
      }
      uVar4 = 0xff - (iVar8 >> 8);
      if ((s32)uVar4 < 0) {
        uVar4 = 0;
      }
      uStack_90 = (u8)((s32)(D_0048748C * uVar10) / iVar2);
      uStack_8f = (u8)((s32)(D_0048748D * uVar10) / iVar2);
      iVar8 = (uVar4 & 0xff) + (s32)((f32)(uVar4 & 0xff) * 0.234375f);
      iVar9 = 0xff;
      if (iVar8 < 0x100) {
        iVar9 = iVar8;
      }
      bStack_8d = (u8)iVar9;
      uStack_8e = (u8)((s32)(D_0048748E * uVar10) / iVar2);
    }
    uVar1 = 0x43f00000;
    FUN_002bf1d8(0,0,480.0f,272.0f,&uStack_70);
    uStack_80 = uStack_70;
    uStack_78 = uStack_68;
    FUN_003e0b10(&uStack_80,&uStack_90,1);
    if ((D_0048748F != 0) && (D_006F4C9C != 0)) {
      bStack_8d = D_0048748F;
      uStack_8e = 0xff;
      uStack_90 = 0xff;
      uStack_8f = 0xff;
      FUN_002bf1d8(0,0,uVar1,272.0f,&uStack_70);
      FUN_003dffd0(uVar5,&uStack_70,&uStack_90,&uStack_90,&uStack_90,&uStack_90);
      return;
    }
  }
  D_00486DE0 = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d068);
#endif
#ifdef NON_MATCHING
void FUN_0021d350(u64 _a0, u64 _a1)
{
  bool bVar1;
  bool bVar2;
  s32 iVar3;
  s32 iVar4;
  u64 uVar5;
  s64 lVar6;
  f32 fVar7;
  f32 fVar8;
  u8 auStack_80 [16];
  u8 auStack_70 [16];
  u8 auStack_60 [4];
  u8 auStack_5c [12];
  
  if (D_0048A2A0 == 0) {
    uVar5 = FUN_002bd148(5000);
    D_0048A2A0 = FUN_003fb340(uVar5);
  }
  lVar6 = FUN_003fb400(D_0048A2A0);
  if (lVar6 != 0) {
    fVar8 = 1.0f;
    if (D_00486E28 != 0) {
      fVar8 = 5.0f;
    }
    bVar1 = false;
    D_004CD11C = FUN_002209e0();
    iVar3 = D_00486E30;
    D_00486E30 = 0;
    if ((D_0048748C == -1) && (D_0048748D == -1)) {
      bVar1 = D_0048748E == -1;
    }
    if (D_00486E24 != 0.0f) {
      uVar5 = FUN_00471400();
      lVar6 = FUN_003b5130(uVar5);
      if (lVar6 == 0) {
        bVar2 = true;
        if (bVar1) {
          bVar2 = false;
          lVar6 = FUN_0024a430();
          if (lVar6 != 0) {
            iVar4 = FUN_0024a430();
            if (*(s32 *)(iVar4 + 0x8c4) == 0x39) {
              bVar2 = true;
            }
            else {
              iVar4 = FUN_0024a430();
              if (*(s32 *)(iVar4 + 0x8c4) == 0x3a) {
                bVar2 = true;
              }
              else {
                iVar4 = FUN_0024a430();
                if (*(s32 *)(iVar4 + 0x8c4) == 0x41) {
                  bVar2 = true;
                }
              }
            }
          }
        }
        fVar7 = (f32)FUN_002f4de8();
        if ((bVar2) && (fVar8 < fVar7 - D_00486E24)) {
          D_00486E30 = 1;
          fVar7 = fVar7 - D_00486E24;
          if (iVar3 == 0) {
            fVar7 = (f32)FUN_002f4de8();
            D_00486E24 = fVar7 - fVar8;
            fVar7 = fVar8;
          }
          fVar8 = (f32)FUN_0044a8e8((fVar7 + fVar7) - 1.0f,0x40000000);
          D_00486E2C = fabsf(fVar8 - 1.0f) * 255.0f;
        }
      }
    }
    if (((D_00486E30 == 0) && (D_00486E2C != 0.0f)) &&
       (D_00486E2C = D_00486E2C - 32.0f, D_00486E2C < 0.0f)) {
      D_00486E2C = 0.0f;
    }
    bVar2 = false;
    lVar6 = FUN_002209e0();
    if (lVar6 == 0) {
      D_00486E38 = 0.0f;
    }
    else {
      if (D_00486E38 == 0.0f) {
        D_00486E38 = (f32)FUN_002f4de8();
      }
      bVar2 = true;
      fVar8 = (f32)FUN_002f4de8();
      if (fVar8 - D_00486E38 <= 2.0f) {
        bVar2 = false;
      }
    }
    if ((bVar2) || (D_00486E2C != 0.0f)) {
      FUN_003f4000(1);
      FUN_003f3c30();
      if (bVar2) {
        if (bVar1) {
          FUN_00470e40(auStack_80,0,0,0,0xff);
          FUN_003f4020(auStack_80);
        }
        else {
          FUN_00470e40(auStack_80,0xed,0x82,0xb4,0xff);
          FUN_003f4020(auStack_80);
        }
        FUN_003f41e0(2);
        uVar5 = FUN_002852a8(0);
        FUN_00285258(uVar5,0);
        FUN_0017a818(24.0f,16.0f,456.0f,256.0f,auStack_70);
        FUN_003f4050(auStack_70);
        if (D_00486E24 != 0.0f) {
          FUN_002bf1d8(0,0,480.0f,272.0f,auStack_80);
          FUN_003287d8(auStack_60,0,0,0,0xff);
          FUN_003e0b10(auStack_80,auStack_60,1);
        }
        uVar5 = FUN_00471400();
        lVar6 = FUN_003b5130(uVar5);
        if (lVar6 != 0) {
          FUN_002bf1d8(0,76.0f,480.0f,196.0f,auStack_80);
          FUN_003287d8(auStack_5c,0x32,0x32,0x32,0xd2);
          FUN_003e0b10(auStack_80,auStack_5c,1);
        }
        FUN_0017a818(20.0f,0,460.0f,272.0f,auStack_80);
        iVar3 = FUN_003f4308(D_00486E84,0,auStack_80,1);
        iVar4 = FUN_003f4110();
        FUN_003f3d10(D_00486E84,0,(s32)(136.0f - (f32)(iVar3 * iVar4) * 0.5f));
        uVar5 = FUN_00471400();
        lVar6 = FUN_003b5130(uVar5);
        if (((lVar6 != 0) && (D_00486E34 == 1)) &&
           ((iVar3 = FUN_00471400(), *(s32 *)(iVar3 + 0x4c) == 0 ||
            (iVar3 = FUN_00471400(), *(s32 *)(iVar3 + 0x4c) == 3)))) {
          iVar3 = FUN_00471400();
          D_00486E34 = *(s32 *)(iVar3 + 0x4c);
        }
        uVar5 = FUN_00471400();
        FUN_003b6910(uVar5,2);
      }
      if (D_00486E2C != 0.0f) {
        FUN_003f41e0(4);
        FUN_0017a818(24.0f,16.0f,456.0f,256.0f,auStack_80);
        FUN_003f4050(auStack_80);
        FUN_003f4000(0);
        if (bVar1) {
          FUN_00470e40(auStack_80,0,0,0,(s32)D_00486E2C & 0xff);
          FUN_003f4020(auStack_80);
        }
        else {
          FUN_00470e40(auStack_80,0xed,0x82,0xb4,(s32)D_00486E2C & 0xff);
          FUN_003f4020(auStack_80);
        }
        if (D_0048A2A0 == 0) {
          uVar5 = FUN_002bd148(5000);
          D_0048A2A0 = FUN_003fb340(uVar5);
        }
        uVar5 = FUN_003fb3e0(D_0048A2A0);
        FUN_003f3d10(uVar5,0x18,0x10);
      }
    }
    else {
      uVar5 = FUN_00471400();
      lVar6 = FUN_003b5130(uVar5);
      if ((lVar6 != 0) && ((D_00486E34 == 0 || (D_00486E34 == 3)))) {
        uVar5 = FUN_00471400();
        FUN_003b6910(uVar5,D_00486E34);
        D_00486E34 = 1;
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d350);
#endif
#ifdef NON_MATCHING
void FUN_0021d9e0(u64 _a0, u64 _a1)
{
  s32 iVar1;
  s64 lVar2;
  u64 uVar3;
  
  iVar1 = FUN_003703a8();
  if (iVar1 != D_004FF7D0) {
    D_004FF7D0 = FUN_003703a8();
    lVar2 = FUN_00108640();
    if (lVar2 == 0) {
      if (D_0048A2A0 == 0) {
        uVar3 = FUN_002bd148(5000);
        D_0048A2A0 = FUN_003fb340(uVar3);
      }
      lVar2 = FUN_003fb400(D_0048A2A0);
      if ((lVar2 != 0) &&
         (((D_00486E24 != 0.0f || (lVar2 = FUN_002209e0(0), lVar2 != 0)) &&
          (lVar2 = FUN_0021cd20(0,0,0,0,0,0,0xff), lVar2 != 0)))) {
        FUN_003dfc50();
        FUN_0019b118();
        FUN_0021d068();
        FUN_0021f900();
        FUN_0021dad8(1);
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d9e0);
#endif
#ifdef NON_MATCHING
void FUN_0021dad8(s64 param_1)
{
  s64 lVar1;
  
  if (param_1 != 0) {
    lVar1 = FUN_00377418(0x6f44d0);
    if (lVar1 == 2) {
      if (D_00486E24 == 0.0f) {
        D_00486E24 = (f32)FUN_002f4de8();
      }
      goto LAB_0021db7c;
    }
    lVar1 = FUN_00377418(0x6f44d0);
    if ((lVar1 != 0) && ((lVar1 = FUN_00377418(0x6f44d0), lVar1 != 1 || (240.0f <= D_006F4FC4))))
    goto LAB_0021db7c;
  }
  D_00486E24 = 0.0f;
LAB_0021db7c:
  FUN_0021af50();
  FUN_0018f1c8(D_0051E490);
  FUN_002d7850(D_0051E490);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dad8);
#endif
u32 FUN_0021dba8(u64 _a0, u64 _a1)
{
  return 1;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021dbb0(u64 _a0, u64 _a1)
{
  s64 lVar1;
  u64 uVar2;
  
  lVar1 = FUN_002d79f0();
  uVar2 = 0;
  if (lVar1 != 0) {
    uVar2 = FUN_003b99f8();
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dbb0);
#endif
u32 FUN_0021dbe0(u64 _a0, u64 _a1)
{
  return D_00486DE0;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021dbf0(s64 param_1)
{
  s32 iVar1;
  u32 *puVar2;
  s64 lVar3;
  u64 uVar4;
  s32 *piVar5;
  u32 uStack_40;
  u8 *puStack_3c;
  
  if (param_1 == 0) goto LAB_0021ddd4;
  D_00486DE0 = 1;
  iVar1 = FUN_003a5830(0x4ac640);
  if (iVar1 == -1) {
    iVar1 = FUN_003a57c8(0x4ac640);
  }
  if (iVar1 < 0) {
LAB_0021dc8c:
    piVar5 = (s32 *)0x0;
  }
  else {
    piVar5 = (s32 *)0x0;
    if (iVar1 < D_00489ECC[2]) {
      if ((*(u8 *)(D_00489ECC[1] + iVar1) & 0x80) != 0) goto LAB_0021dc8c;
      piVar5 = (s32 *)(*D_00489ECC + iVar1 * 0x1c);
    }
  }
  lVar3 = 0;
  if (*piVar5 != 0) {
    lVar3 = FUN_00346a80(*piVar5,param_1);
  }
  if ((lVar3 == 0) || (*(s32 *)lVar3 == 0)) {
    FUN_0021de00();
    uStack_40 = 0;
    puStack_3c = (u8*)&D_004CD030;
    FUN_00470d40(&uStack_40,0x4ac648);
    FUN_00470d40(&uStack_40,param_1);
    FUN_00470d40(&uStack_40,0x4ac660);
    FUN_003a5fd8(puStack_3c,iVar1);
    if (iVar1 < 0) {
LAB_0021dd4c:
      puVar2 = (u32 *)0x0;
    }
    else {
      puVar2 = (u32 *)0x0;
      if (iVar1 < D_00489ECC[2]) {
        if ((*(u8 *)(D_00489ECC[1] + iVar1) & 0x80) != 0) goto LAB_0021dd4c;
        puVar2 = (u32 *)(*D_00489ECC + iVar1 * 0x1c);
      }
    }
    FUN_00346a00(*puVar2);
    D_004FF868 = FUN_00346b80(param_1);
    FUN_002e5e88(0x4ff868,1,1);
    if (puStack_3c != (u8*)&D_004CD030) {
      uVar4 = FUN_002bb658();
      FUN_002bc9f8(uVar4,puStack_3c);
    }
  }
  iVar1 = FUN_00471400();
  if (*(s32 *)(iVar1 + 0x5c) != 0) {
    uVar4 = FUN_00471400();
    FUN_003b7860(uVar4);
  }
LAB_0021ddd4:
  return (u64)&D_004FF868;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dbf0);
#endif
#ifdef NON_MATCHING
void FUN_0021de00(u64 _a0, u64 _a1)
{
  s32 iVar1;
  s32 *piVar2;
  
  D_00486DE0 = 0;
  iVar1 = FUN_003a5830(0x4ac640);
  if (iVar1 == -1) {
    return;
  }
  if (-1 < iVar1) {
    piVar2 = (s32 *)0x0;
    if (D_00489ECC[2] <= iVar1) goto LAB_0021de78;
    if ((*(u8 *)(D_00489ECC[1] + iVar1) & 0x80) == 0) {
      piVar2 = (s32 *)(*D_00489ECC + iVar1 * 0x1c);
      goto LAB_0021de78;
    }
  }
  piVar2 = (s32 *)0x0;
LAB_0021de78:
  if (*piVar2 != 0) {
    FUN_002e5f50(0x4ff868,1);
    D_004FF868 = 0;
    FUN_003a5a30(iVar1);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021de00);
#endif
#ifdef NON_MATCHING
u64 FUN_0021deb0(u64 _a0, u64 _a1)
{
  u32 uVar1;
  s64 lVar2;
  s32 iVar3;
  
  if (D_00486E4C == -1) {
    uVar1 = FUN_00408058();
    lVar2 = FUN_00443bc8(uVar1,6);
    D_00486E4C = (s32)((u64)(lVar2 << 1) >> 0x20);
  }
  uVar1 = FUN_00408058();
  lVar2 = FUN_00443bc8(uVar1,2);
  iVar3 = D_00486E4C * 2;
  D_00486E4C = D_00486E4C + 1;
  if (D_00486E4C == 6) {
    D_00486E4C = 0;
  }
  FUN_0045f378(0x4ff7d8,0x4ac668,D_00486E40[(s32)((u64)(lVar2 << 1) >> 0x20) + iVar3]);
  return 0x4ff7d8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021deb0);
#endif
u64 FUN_0021df78(u64 _a0, u64 _a1)
{
  return (u64)D_00486E54;
}
void FUN_0021df88(u64 _a0, u64 _a1)
{
  if (D_00486E04 != 3.0f) {
    D_00486E04 = 0.0f;
  }
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021dfb0(f32 param_1)
{
  f32 fVar1;
  u32 uVar2;
  u8 auStack_60 [16];
  u8 auStack_50 [4];
  u8 auStack_4c [4];
  u8 auStack_48 [4];
  u8 auStack_44 [4];
  
  D_00488370 = 0;
  FUN_002bf1d8(34.0f,248.0f,151.0f,258.0f,auStack_60);
  fVar1 = 32.0f;
  FUN_003287d8(auStack_50,0,0,0,0xcc);
  uVar2 = 0x437e0000;
  FUN_003e0b10(auStack_60,auStack_50,1);
  FUN_002bf1d8(31.0f,245.0f,148.0f,255.0f,auStack_60);
  FUN_003287d8(auStack_4c,0,0,0,0xff);
  FUN_003e0b10(auStack_60,auStack_4c,1);
  FUN_002bf1d8(fVar1,246.0f,147.0f,uVar2,auStack_60);
  FUN_003287d8(auStack_48,0xff,0xff,0xff,0xff);
  FUN_003e0b10(auStack_60,auStack_48,1);
  FUN_002bf1d8(fVar1,246.0f,param_1 * 115.0f + fVar1,uVar2,auStack_60);
  FUN_003287d8(auStack_44,0xed,0x82,0xb4,0xff);
  FUN_003e0b10(auStack_60,auStack_44,1);
  D_00488370 = 1;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dfb0);
#endif
void FUN_0021e160(u32 param_1)
{
  D_00486E64 = param_1;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021e170(s64 param_1, u64 param_2, u64 param_3, s64 param_4)
{
  bool bVar1;
  f32 fVar2;
  s32 iVar3;
  u64 uVar4;
  s64 lVar5;
  u64 uVar6;
  u64 uStack_80;
  u64 uStack_78;
  u8 auStack_70 [16];
  u64 uStack_60;
  u64 uStack_58;
  
  uVar4 = FUN_0021dbf0(param_3);
  if (D_0051E4B0 == 0) {
    bVar1 = false;
    if (param_1 != 0) {
      lVar5 = FUN_0045d41c(param_1,0x4ac680);
      bVar1 = lVar5 == 0;
    }
    uVar6 = 0xff;
    if (bVar1) {
      uVar6 = 0;
    }
    lVar5 = FUN_0021cd20(0,0,0,0,0,0,uVar6);
    if (lVar5 != 0) {
      FUN_003dfc50();
      FUN_0019b118();
      FUN_002bf1d8(0,0,480.0f,272.0f,&uStack_80);
      if (bVar1) {
        uStack_80 = 0x3f80000000000000ULL;
        uStack_78 = 0x3f800000;
      }
      FUN_003287d8(auStack_70,0xff,0xff,0xff,0xff);
      FUN_00175198(2,1);
      uStack_78 = 0;
      uStack_80 = 0;
      uVar6 = FUN_002fa128();
      iVar3 = FUN_00370b60();
      FUN_002fa118(iVar3 << 0xb);
      FUN_002f9ce8();
      FUN_00175198(6,0);
      FUN_00175198(4,0);
      FUN_003dff20(uVar4,&uStack_80,auStack_70);
      FUN_00175198(6,1);
      FUN_00175198(4,1);
      FUN_002fa118(uVar6);
      FUN_002bf1d8(0,0,640.0f,448.0f,&uStack_60);
      uStack_80 = uStack_60;
      uStack_78 = uStack_58;
      if (D_00486E64 != 0) {
        FUN_003f4000(1);
        FUN_003f3c30();
        FUN_003f41e0(2);
        if (D_00486E64 == 1) {
          if (D_0048A2A0 == 0) {
            uVar4 = FUN_002bd148(5000);
            D_0048A2A0 = FUN_003fb340(uVar4);
          }
          uVar4 = FUN_003fb1a8(D_0048A2A0,0x4ac690);
          FUN_003f3d10(uVar4,0,0xf0);
        }
        else if (D_00486E64 == 2) {
          if (D_0048A2A0 == 0) {
            uVar4 = FUN_002bd148(5000);
            D_0048A2A0 = FUN_003fb340(uVar4);
          }
          uVar4 = FUN_003fb1a8(D_0048A2A0,0x4ac698);
          FUN_003f3d10(uVar4,0,0x60);
        }
        else if (D_00486E64 == 3) {
          if (D_0048A2A0 == 0) {
            uVar4 = FUN_002bd148(5000);
            D_0048A2A0 = FUN_003fb340(uVar4);
          }
          uVar4 = FUN_003fb1a8(D_0048A2A0,0x4ac6a0);
          FUN_003f3d10(uVar4,0,0x60);
          if (D_0048A2A0 == 0) {
            uVar4 = FUN_002bd148(5000);
            D_0048A2A0 = FUN_003fb340(uVar4);
          }
          uVar4 = FUN_003fb1a8(D_0048A2A0,0x4ac6a8);
          FUN_003f3d10(uVar4,0,0x96);
        }
      }
      if (param_1 != 0) {
        D_00486E04 = D_00486E04 + 1.0f;
        if (param_4 == 0) {
          if (18.0f < D_00486E04) {
            D_00486E04 = 18.0f;
          }
          fVar2 = 0.055555556f;
        }
        else {
          if (11.0f < D_00486E04) {
            D_00486E04 = 11.0f;
          }
          fVar2 = 0.09090909f;
        }
        FUN_0021dfb0(D_00486E04 * fVar2);
        FUN_003f4000(1);
        FUN_003f3c30();
        FUN_003f41e0(4);
      }
      FUN_0021dad8(0);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e170);
#endif
#ifdef NON_MATCHING
void FUN_0021e590(u64 _a0, u64 _a1)
{
  u32 uVar1;
  u64 uVar2;
  s64 lVar3;
  u8 auStack_90 [16];
  u8 auStack_80 [16];
  u8 auStack_70 [16];
  u8 auStack_60 [16];
  
  uVar2 = FUN_0021df78(D_004CD118);
  uVar2 = FUN_0021dbf0(uVar2);
  lVar3 = FUN_0021cd20(0,0,0,0,0,0,0xff);
  if (lVar3 != 0) {
    FUN_003dfc50();
    FUN_0019b118();
    uVar1 = 0x43880000;
    FUN_002bf1d8(0,0,480.0f,272.0f,auStack_90);
    FUN_003287d8(auStack_80,0xff,0xff,0xff,0xff);
    FUN_002bf1d8(0,0,480.0f,uVar1,auStack_70);
    FUN_003287d8(auStack_60,0,0,0,0xff);
    FUN_003e0b10(auStack_70,auStack_60,1);
    FUN_003dffd0(uVar2,auStack_90,auStack_80,auStack_80,auStack_80,auStack_80);
    FUN_0021dad8(0);
    lVar3 = FUN_0021cd20(0,0,0,0,0,0,0xff);
    if (lVar3 != 0) {
      FUN_0021dad8(0);
      FUN_003cd8a0();
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e590);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021E718);
#endif
void FUN_0021e720(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021e728(u64 _a0, u64 _a1)
{
  bool bVar1;
  bool bVar2;
  s32 iVar3;
  u64 uVar4;
  u64 uVar5;
  u64 uVar6;
  u64 uVar7;
  u64 uVar8;
  u64 uVar9;
  
  bVar1 = true;
  iVar3 = FUN_002852a8(0);
  uVar4 = *(u64 *)(iVar3 + 2);
  uVar6 = *(u64 *)(iVar3 + 10);
  uVar8 = *(u64 *)(iVar3 + 0x12);
  uVar9 = *(u64 *)(iVar3 + 0x1a);
  uVar5 = *(u64 *)(iVar3 + 0x22);
  uVar7 = *(u64 *)(iVar3 + 0x2a);
  while( true ) {
    iVar3 = FUN_002852a8(1);
    bVar2 = false;
    if ((*(s16 *)(iVar3 + 0x24) != 0) && (bVar2 = true, *(s16 *)(iVar3 + 0x54) != 0)) {
      bVar2 = false;
    }
    if ((bVar2) || (iVar3 = FUN_002852a8(1), *(s16 *)(iVar3 + 0x22) != 0)) break;
    if (bVar1) {
      bVar1 = false;
      FUN_002f4d30();
    }
    FUN_00284390();
    FUN_0018ee48(D_0051E490);
    FUN_0018f1c8(D_0051E490);
    iVar3 = FUN_002852a8(1);
    bVar2 = false;
    if ((*(s16 *)(iVar3 + 0x24) != 0) && (bVar2 = true, *(s16 *)(iVar3 + 0x54) != 0)) {
      bVar2 = false;
    }
    if ((bVar2) || (iVar3 = FUN_002852a8(1), *(s16 *)(iVar3 + 0x22) != 0)) break;
  }
  iVar3 = FUN_002852a8(0);
  *(u64 *)(iVar3 + 0x32) = uVar4;
  *(u64 *)(iVar3 + 0x3a) = uVar6;
  *(u64 *)(iVar3 + 0x42) = uVar8;
  *(u64 *)(iVar3 + 0x4a) = uVar9;
  *(u64 *)(iVar3 + 0x52) = uVar5;
  *(u64 *)(iVar3 + 0x5a) = uVar7;
  iVar3 = FUN_002852a8(0);
  *(u64 *)(iVar3 + 2) = uVar4;
  *(u64 *)(iVar3 + 10) = uVar6;
  *(u64 *)(iVar3 + 0x12) = uVar8;
  *(u64 *)(iVar3 + 0x1a) = uVar9;
  *(u64 *)(iVar3 + 0x22) = uVar5;
  *(u64 *)(iVar3 + 0x2a) = uVar7;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e728);
#endif
void FUN_0021e948(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_0021e950(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u64 uVar2;
  s64 lVar3;
  u32 uVar4;
  
  FUN_002217f0();
  uVar2 = FUN_002bb658();
  FUN_002bbca0(uVar2);
  FUN_002bbca0(0x51f420);
  if (D_0051C790 != 0) {
    FUN_002bbca0();
  }
  FUN_003dfc50();
  D_004CD340 = 0;
  D_00486E28 = 1;
  FUN_003ba8d8();
  D_00486E28 = 0;
  if (D_0048A650 == 0) {
    FUN_002fa3d0(0x520d60);
  }
  FUN_001a6310();
  if (D_00486DDC != 0) {
    FUN_00376d90(0,0x6f44d0,0);
    uVar2 = FUN_0021deb0();
    FUN_0021dbf0(uVar2);
    D_0048748F = 0xff;
    D_006F4C9C = 1;
    D_00486DDC = 0;
  }
  lVar3 = FUN_00377418(0x6f44d0);
  if ((lVar3 == 2) && (FUN_003b10c8(), D_00486DF0 != 0)) {
    D_0048A654 = 1;
    D_00486DF0 = 0;
    D_0048A650 = 1;
  }
  if (D_0048A654 == 0) {
    if ((D_00486E20 == 0) && (D_00486DE4 == 0)) {
      uVar2 = FUN_00471400();
      lVar3 = FUN_003b5130(uVar2);
      if ((lVar3 == 0) && (lVar3 = FUN_00377418(0x6f44d0), lVar3 != 2)) {
        if ((D_004CD2E0 == 0) || (lVar3 = FUN_0040d478(), lVar3 != 0)) {
          FUN_0021ce80(*(u16 *)(D_00486838 + 0x32bc),
                       *(u16 *)(D_00486838 + 0x32c0),
                       *(u16 *)(D_00486838 + 0x32c4),
                       *(u16 *)(D_00486838 + 13000),
                       *(u16 *)(D_00486838 + 0x32cc),
                       *(u16 *)(D_00486838 + 0x32d0),0xff);
        }
        else {
          FUN_0021ce80(0xff,0xff,0xff,0xff,0xff,0xff,0xff);
        }
        FUN_0019b118();
        FUN_0018f400(2000.0f,D_0051E490);
        FUN_0018f4a8(*(u32 *)(D_00486838 + 0x3310),D_0051E490);
        FUN_0021eef0();
        iVar1 = FUN_00476770(0x520f90);
        if (0x12bff < 0xe6670U - iVar1) {
          FUN_0021efb8();
        }
        FUN_0021efb0();
        iVar1 = FUN_00476770(0x520f90);
        if (0x12bff < 0xe6670U - iVar1) {
          FUN_0037bf10(0x6f44d0);
        }
        FUN_0021f348();
      }
      else {
        FUN_002653f0();
        f32 fTmp_uVar4 = FUN_0044a3c0(D_00487484 * 0.008726647f);
        FUN_001ab9e0(fTmp_uVar4,D_00487488,D_0051E490,0);
        FUN_0036ebf8(D_0051E490);
        FUN_002d7870(D_0051E490);
        FUN_0018f4a0(D_0051E490,0x4ff858,2);
      }
      FUN_0021f7d8();
      FUN_0021d068();
      if ((D_00486DDC == 0) && (D_0048A650 == 1)) {
        FUN_0021dad8(1);
        return 0;
      }
      D_00486E28 = 1;
      FUN_0021f900();
      D_00486E28 = 0;
      FUN_00272e78();
      D_00486E28 = 1;
      FUN_0021dad8(1);
    }
    if (D_00486DDC != 0) {
      uVar2 = FUN_0021deb0();
      FUN_0021dbf0(uVar2);
      FUN_00376d90(0,0x6f44d0,0);
      D_006F4C9C = 1;
      D_0048748F = 0xff;
      D_00486DDC = 0;
    }
    FUN_002f4960();
    FUN_0021e948();
    uVar4 = 1;
    if (D_00487A48 != 0) {
      FUN_0021e728();
      uVar4 = 1;
    }
  }
  else {
    D_00486E24 = 0;
    D_00486DE4 = 1;
    FUN_00376d90(0,0x6f44d0,0);
    D_006F4C9C = 1;
    FUN_0037b620(0x6f44d0);
    FUN_0021e170(0,0,0,0);
    uVar4 = 0;
  }
  return uVar4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e950);
#endif
#ifdef NON_MATCHING
void FUN_0021ed88(u64 _a0, u64 _a1)
{
  u64 uVar1;
  
  FUN_0021e160(0);
  FUN_002f4858();
  FUN_003b9b60(0x4ac770);
  FUN_0021e170(0x4ac788,0,0,0);
  FUN_0021e720();
  FUN_003ae820();
  if (D_00489F24 != 0) {
    uVar1 = FUN_0021df78(D_004CD118);
    FUN_0021dbf0(uVar1);
  }
  FUN_002f4960();
  while( true ) {
    FUN_001a7d60();
    while ((D_0048A654 != 1 && (D_00489F24 != 1))) {
      FUN_0021e950();
    }
    FUN_00287198();
    FUN_00285230();
    FUN_002fa908(0x520d60,3);
    FUN_003ba350();
    FUN_002f4d30();
    if ((D_0048A654 != 1) && (D_00489F24 != 1)) break;
    if (D_00489F24 == 1) {
      D_0048A654 = D_00489F24;
      D_0048A650 = D_00489F24;
    }
    FUN_003ba478();
    D_0048A654 = 0;
    FUN_002fa908(0x520d60,1);
  }
  FUN_002fa3b0(0x520d60);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ed88);
#endif
#ifdef NON_MATCHING
void FUN_0021eef0(u64 _a0, u64 _a1)
{
  FUN_0018ce80();
  FUN_0021d048();
  FUN_00108dc8();
  FUN_0019b118();
  if (D_0048F4FC == 0) {
    FUN_004714a0();
  }
  FUN_00108f30(D_0048F4FC);
  FUN_0035d308();
  if (D_0048F4FC == 0) {
    FUN_004714a0();
  }
  FUN_001091d0(D_0048F4FC);
  FUN_0032cd20();
  FUN_0019b118();
  FUN_0023e3c0(7,0xf0,0xff,1);
  FUN_0036ef38();
  FUN_0023e3c0(7,0x10,0xff,0);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021eef0);
#endif
void FUN_0021efb0(u64 _a0, u64 _a1)
{
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021efb8(u64 _a0, u64 _a1)
{
  s32 iVar1;
  
  iVar1 = FUN_00476770(0x520f90);
  if (0x12bff < 0xe6670U - iVar1) {
    FUN_0012c898();
    iVar1 = FUN_00476770(0x520f90);
    if (0x12bff < 0xe6670U - iVar1) {
      FUN_0038b850();
      iVar1 = FUN_00476770(0x520f90);
      if (0x12bff < 0xe6670U - iVar1) {
        FUN_0035cd78();
        iVar1 = FUN_00476770(0x520f90);
        if (0x12bff < 0xe6670U - iVar1) {
          FUN_0038b248();
          iVar1 = FUN_00476770(0x520f90);
          if (0x12bff < 0xe6670U - iVar1) {
            FUN_004076b0();
            iVar1 = FUN_00476770(0x520f90);
            if (0x12bff < 0xe6670U - iVar1) {
              FUN_0036b7e0();
              iVar1 = FUN_00476770(0x520f90);
              if (0x12bff < 0xe6670U - iVar1) {
                FUN_0019b118();
                FUN_0035cd98();
                iVar1 = FUN_00476770(0x520f90);
                if ((0x12bff < 0xe6670U - iVar1) &&
                   (iVar1 = FUN_00476770(0x520f90), 0x12bff < 0xe6670U - iVar1)) {
                  if (D_0048F4F8 == 0) {
                    FUN_00471458(0);
                  }
                  FUN_0023e748(D_0048F4F8,2);
                  if (D_0048F4FC == 0) {
                    FUN_004714a0();
                  }
                  FUN_00108f30(D_0048F4FC);
                  iVar1 = FUN_00476770(0x520f90);
                  if (0x12bff < 0xe6670U - iVar1) {
                    FUN_0035d0d0();
                    FUN_0019b118();
                    FUN_0023e3c0(7,0xf0,0xff,1);
                    iVar1 = FUN_00476770(0x520f90);
                    if (0x12bff < 0xe6670U - iVar1) {
                      FUN_0036ef38();
                      FUN_0023e3c0(7,0x10,0xff,0);
                      FUN_0019b118();
                      iVar1 = FUN_00476770(0x520f90);
                      if (0x12bff < 0xe6670U - iVar1) {
                        FUN_003e52c8();
                        FUN_0027d488();
                        D_004864C8 = 0;
                        iVar1 = FUN_00476770(0x520f90);
                        if (0x12bff < 0xe6670U - iVar1) {
                          FUN_00187960();
                          iVar1 = FUN_00476770(0x520f90);
                          if (0x12bff < 0xe6670U - iVar1) {
                            FUN_002bafd0();
                            iVar1 = FUN_00476770(0x520f90);
                            if (0x12bff < 0xe6670U - iVar1) {
                              FUN_00167650();
                              FUN_00225b90();
                              iVar1 = FUN_00476770(0x520f90);
                              if (0x12bff < 0xe6670U - iVar1) {
                                FUN_0027c418();
                                iVar1 = FUN_00476770(0x520f90);
                                if (0x12bff < 0xe6670U - iVar1) {
                                  FUN_001ead88();
                                  iVar1 = FUN_00476770(0x520f90);
                                  if (0x12bff < 0xe6670U - iVar1) {
                                    FUN_00318f38();
                                    iVar1 = FUN_00476770(0x520f90);
                                    if (0x12bff < 0xe6670U - iVar1) {
                                      FUN_0040e600();
                                      iVar1 = FUN_00476770(0x520f90);
                                      if (0x12bff < 0xe6670U - iVar1) {
                                        FUN_002438a0();
                                        iVar1 = FUN_00476770(0x520f90);
                                        if ((0x12bff < 0xe6670U - iVar1) &&
                                           (iVar1 = FUN_00476770(0x520f90),
                                           0x12bff < 0xe6670U - iVar1)) {
                                          FUN_0035d560();
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021efb8);
#endif
#ifdef NON_MATCHING
void FUN_0021f348(u64 _a0, u64 _a1)
{
  s16 sVar1;
  u32 uVar2;
  u32 uVar3;
  s64 lVar4;
  s32 iVar5;
  bool bVar6;
  s32 iVar7;
  u8 auStack_70 [16];
  u8 auStack_60 [16];
  
  FUN_00175198(4,0);
  FUN_00175198(6,0);
  FUN_00175198(10,1);
  FUN_00175198(8,5);
  FUN_00175198(9,6);
  if (D_00481CD4 != 0) {
    FUN_001676c8();
  }
  FUN_001e10e8();
  if (D_006F4D14 != 0) {
    FUN_00376ca0(0x6f44d0);
  }
  if (D_0048F820 == 0) {
    FUN_00472cf8(0);
  }
  iVar7 = 0;
  FUN_002804c8(D_0048F820);
  lVar4 = FUN_0024a430();
  if (lVar4 != 0) {
    iVar7 = *(s32 *)(*(char *)((s32)lVar4 + 0x789) * 0x1c + (s32)lVar4 + 0x578);
  }
  sVar1 = *(s16 *)(&D_006F4540 + (u32)D_006F4520 * 0x270);
  bVar6 = false;
  if (((((sVar1 == 7) || (sVar1 == 0x27)) || (sVar1 == 8)) || ((sVar1 == 0x28 || (sVar1 == 0x2e))))
     || (sVar1 == 0x2f)) {
    bVar6 = true;
  }
  if ((((iVar7 != 0x1e) && (iVar7 != 0x12)) && ((iVar7 != 0x1f && (iVar7 != 0x27)))) || (!bVar6)) {
    if (D_0048F374 == 0) {
      FUN_00470cf8();
    }
    if (*(s32 *)(D_0048F374 + 0x2c28) == 0) goto LAB_0021f72c;
  }
  FUN_003287d8(auStack_70,0,0,0,0xff);
  if (iVar7 == 0x12) {
    uVar2 = 0x43f00000;
    FUN_002bf1d8(0,0,480.0f,-44.0f,auStack_60);
    FUN_003e0b10(auStack_60,auStack_70,1);
    uVar3 = 0x43990000;
LAB_0021f5bc:
    FUN_002bf1d8(0,uVar3,uVar2,272.0f,auStack_60);
    FUN_003e0b10(auStack_60,auStack_70,1);
  }
  else {
    if (iVar7 == 0x27) {
LAB_0021f570:
      uVar2 = 0x43f00000;
      FUN_002bf1d8(0,0,480.0f,40.0f,auStack_60);
      FUN_003e0b10(auStack_60,auStack_70,1);
      uVar3 = 0x43680000;
      goto LAB_0021f5bc;
    }
    if (D_0048F374 == 0) {
      FUN_00470cf8();
      iVar5 = *(s32 *)(D_0048F374 + 0x2c28);
    }
    else {
      iVar5 = *(s32 *)(D_0048F374 + 0x2c28);
    }
    if (iVar5 != 0) goto LAB_0021f570;
    uVar2 = 0x43f00000;
    FUN_002bf1d8(0,0,480.0f,-74.0f,auStack_60);
    FUN_003e0b10(auStack_60,auStack_70,1);
    FUN_002bf1d8(0,346.0f,uVar2,272.0f,auStack_60);
    FUN_003e0b10(auStack_60,auStack_70,1);
  }
  iVar5 = 0xd2;
  if (iVar7 == 0x27) {
LAB_0021f684:
    if (D_0048F3D0 == 0) {
      FUN_00470fa8();
    }
    lVar4 = FUN_002af658(D_0048F3D0);
    if (lVar4 != 0) {
      iVar5 = 0xaa;
    }
  }
  else {
    if (D_0048F374 == 0) {
      FUN_00470cf8();
      iVar7 = *(s32 *)(D_0048F374 + 0x2c28);
    }
    else {
      iVar7 = *(s32 *)(D_0048F374 + 0x2c28);
    }
    if (iVar7 != 0) goto LAB_0021f684;
  }
  uVar2 = 0x43880000;
  FUN_002bf1d8(0,0,(f32)(0xf0 - iVar5),0x43880000,auStack_60);
  FUN_003e0b10(auStack_60,auStack_70,1);
  FUN_002bf1d8((f32)(iVar5 + 0xf0),0,0x43f00000,uVar2,auStack_60);
  FUN_003e0b10(auStack_60,auStack_70,1);
LAB_0021f72c:
  FUN_0018bbe0(0x4e41e0);
  if (D_0048F370 == 0) {
    FUN_00470cb0();
  }
  FUN_00104af8(D_0048F370);
  if (D_0048F374 == 0) {
    FUN_00470cf8();
  }
  FUN_0031c628(D_0048F374);
  if (D_00481CD4 == 0) {
    FUN_001676c8();
  }
  FUN_00396670(0x50aa18);
  FUN_003aee80();
  FUN_002a9708();
  FUN_0025cd98();
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f348);
#endif
#ifdef NON_MATCHING
void FUN_0021f7d8(u64 _a0, u64 _a1)
{
  u64 uVar1;
  s64 lVar2;
  u64 uVar3;
  u32 uVar4;
  u32 uVar5;
  f32 fVar6;
  u8 auStack_30 [16];
  u8 auStack_20 [16];
  
  uVar1 = FUN_00471400();
  lVar2 = FUN_003b5130(uVar1);
  if (lVar2 != 0) {
    uVar1 = FUN_00471400();
    FUN_003b53f8(uVar1);
    if (D_0048F3D0 == 0) {
      FUN_00470fa8();
    }
    uVar3 = FUN_002af108(D_0048F3D0);
    if ((s64)uVar3 < 0) {
      fVar6 = (f32)(s32)(uVar3 & 0xffffffff);
    }
    else {
      fVar6 = (f32)(s32)uVar3;
    }
    uVar4 = 0x7f - (s32)((fVar6 - 140.0f) * 0.43243244f);
    uVar5 = 0;
    if ((-1 < (s32)uVar4) && (uVar5 = 0xff, (s32)uVar4 < 0x100)) {
      uVar5 = uVar4;
    }
    FUN_003287d8(auStack_30,0,0,0,uVar5 & 0xff);
    FUN_002bf1d8(0,0,480.0f,272.0f,auStack_20);
    FUN_003e0b10(auStack_20,auStack_30,1);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f7d8);
#endif
#ifdef NON_MATCHING
void FUN_0021f900(u64 _a0, u64 _a1)
{
  if (D_00486DE0 == 0) {
    if (D_0048F374 == 0) {
      FUN_00470cf8();
    }
    FUN_0031ca80(D_0048F374);
  }
  FUN_0021d350();
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f900);
#endif
#ifdef NON_MATCHING
u8 FUN_0021f950(u64 param_1, u64 param_2)
{
  u8 uVar1;
  s64 lVar2;
  u32 uVar3;
  
  switch(param_1) {
  case 0:
    uVar3 = FUN_0044a3c0(D_00487484 * 0.008726647f);
    FUN_001ab9e0(uVar3,1.7777778f,D_0051E490,param_2);
  case 0x12:
  case 0x15:
    uVar1 = 1;
    break;
  default:
    uVar1 = 2;
    break;
  case 7:
    lVar2 = FUN_0021dba8();
    uVar1 = lVar2 != 0;
    break;
  case 0x11:
    lVar2 = FUN_0021dbb0(param_2);
    uVar1 = lVar2 != 0;
    break;
  case 0x14:
    FUN_003b99d0();
    lVar2 = FUN_002d7aa0();
    uVar1 = lVar2 != 0;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f950);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021FA18);
#endif
void FUN_0021fa20(u64 _a0, u64 _a1)
{
  D_00486E20 = 0;
  D_00486DE4 = 0;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_0021fa38(s32 param_1, u32 param_2, u32 param_3, s64 param_4)
{
  u64 uVar1;
  u32 uStack_80;
  u32 uStack_7c;
  s32 iStack_70;
  u32 uStack_6c;
  u32 uStack_58;
  u32 uStack_54;
  u32 uStack_50;
  
  if (param_4 != 0) {
    *(s32 *)param_4 = 0;
  }
  uStack_58 = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  FUN_00263798(&uStack_80,0x4ac7f8,0x48);
  uStack_7c = 0x1000000;
  uStack_80 = param_2;
  iStack_70 = param_1;
  uStack_6c = param_3;
  uVar1 = FUN_00263948(&uStack_80,4);
  FUN_00265208(&uStack_80);
  if (param_4 != 0) {
    *(s32 *)param_4 = iStack_70 - param_1;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021fa38);
#endif
void FUN_0021fae8(s64 param_1, s64 param_2)
{
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    FUN_003dfb58((u64)&D_004FF868);
  }
  return;
}
void FUN_0021fb18(u64 _a0, u64 _a1)
{
  FUN_0021fae8(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_0021fb38(u64 param_1, s32 param_2)
{
  u16 uVar1;
  u8 bVar2;
  u32 uVar3;
  s32 iVar4;
  u32 uVar5;
  s64 lVar6;
  s32 iVar7;
  bool bVar8;
  s32 iVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  u32 uVar14;
  f32 fStack_70;
  f32 fStack_6c;
  f32 fStack_68;
  u32 uStack_64;
  s32 iStack_60;
  s32 aiStack_5c [3];
  
  iVar9 = (s32)param_1;
  fVar10 = *(f32 *)(iVar9 + 0x30) - *(f32 *)(param_2 + 0x30);
  fVar12 = *(f32 *)(iVar9 + 0x34) - *(f32 *)(param_2 + 0x34);
  lVar6 = FUN_0020c310();
  if (lVar6 != 0) {
    return;
  }
  lVar6 = FUN_001fd9e0(param_1);
  if (lVar6 == 0) {
    return;
  }
  if (*(s32 *)(iVar9 + 0x8f4) == 2) {
    if ((*(u64 *)(iVar9 + 0x1d0) & 0x20000000000ULL) == 0) {
      return;
    }
    iVar4 = *(s32 *)(iVar9 + 0x2a4);
  }
  else {
    iVar4 = *(s32 *)(iVar9 + 0x2a4);
  }
  if (iVar4 == param_2) {
    return;
  }
  if (*(s32 *)(iVar9 + 0x8cc) == 0x11) {
    return;
  }
  if (*(s32 *)(iVar9 + 0x8cc) == 0x12) {
    return;
  }
  if (225.0f < fVar10 * fVar10 + fVar12 * fVar12) {
    return;
  }
  bVar8 = false;
  if ((*(s32 *)(iVar9 + 0x550) == 0xd) || (*(s32 *)(iVar9 + 0x550) == 0xf)) {
    bVar8 = true;
  }
  if (bVar8) {
    iVar4 = FUN_0024a430();
    if (param_2 == iVar4) {
      return;
    }
    iVar4 = *(s32 *)(iVar9 + 0x2a4);
  }
  else {
    iVar4 = *(s32 *)(iVar9 + 0x2a4);
  }
  if (iVar4 == 0) {
    iVar4 = *(s32 *)(iVar9 + 0x554);
  }
  else {
    iVar4 = FUN_0024a430();
    if (iVar4 == *(s32 *)(iVar9 + 0x2a4)) {
      return;
    }
    FUN_00181ed8(param_1);
    iVar4 = *(s32 *)(iVar9 + 0x554);
  }
  if ((*(u16 *)(iVar4 + 0x14) & 0x80) != 0) {
    iVar4 = *(s32 *)(iVar9 + 0x8c4);
    if (iVar4 == 0x10) {
      lVar6 = FUN_002cea70(iVar9 + *(char *)(iVar9 + 0x789) * 0x1c + 0x574);
      if (lVar6 == 0) goto LAB_0021fd38;
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    if (iVar4 != 9) {
      if (iVar4 != 0x16) {
        uVar3 = FUN_00408058();
        lVar6 = FUN_00443bc8(uVar3,3000);
        iStack_60 = (s32)((u64)(lVar6 << 1) >> 0x20) + 3000;
        FUN_0020ed50(param_1,0x12,&iStack_60,0,0);
        FUN_00214a90(param_1,0x76,0x5dc);
        *(s32 *)(iVar9 + 0x6b4) = param_2;
        FUN_0036d480(param_2,iVar9 + 0x6b4);
        FUN_001ef918(param_1,0);
        return;
      }
      iVar4 = *(s32 *)(iVar9 + 0x550);
      goto LAB_0021fd3c;
    }
  }
LAB_0021fd38:
  iVar4 = *(s32 *)(iVar9 + 0x550);
LAB_0021fd3c:
  if (iVar4 != *(s32 *)(param_2 + 0x550)) {
    lVar6 = FUN_0020c320(param_1);
    if (((lVar6 != 0) || (iVar4 = *(s32 *)(iVar9 + 0x550), iVar4 == 0x10)) || (iVar4 == 0x11)) {
      FUN_00307550(param_1,param_2);
      iVar4 = *(s32 *)(iVar9 + 0x550);
    }
    if (iVar4 == 6) {
      lVar6 = FUN_0020c310(param_2);
      if (lVar6 == 0) {
        iVar4 = *(s32 *)(iVar9 + 0x550);
      }
      else {
        FUN_003aac80(param_2 + 0x900,2);
        if ((*(u64 *)(iVar9 + 0x1c8) & 0x120000000000ULL) != 0) {
          uVar3 = FUN_00408058();
          lVar6 = FUN_00443bc8(uVar3,2000);
          FUN_0030a150(param_1,(s32)((u64)(lVar6 << 1) >> 0x20) + 1000,0);
          return;
        }
        iVar4 = *(s32 *)(iVar9 + 0x550);
      }
      if (iVar4 == 6) {
        return;
      }
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    else {
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    if (iVar4 == 0x10) {
      lVar6 = FUN_002cea70(iVar9 + *(char *)(iVar9 + 0x789) * 0x1c + 0x574);
      if (lVar6 == 0) {
        return;
      }
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    else {
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    if (iVar4 == 9) {
      lVar6 = FUN_0020c310(param_2);
      if (lVar6 == 0) {
        return;
      }
      iVar4 = FUN_00218a48(param_1);
      if (iVar4 == param_2) {
        return;
      }
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    else {
      iVar4 = *(s32 *)(iVar9 + 0x8c4);
    }
    if ((iVar4 != 0x16) && (*(s32 *)(iVar9 + 0x8a4) != 8)) {
      uVar3 = FUN_00408058();
      lVar6 = FUN_00443bc8(uVar3,3000);
      iStack_60 = (s32)((u64)(lVar6 << 1) >> 0x20) + 3000;
      FUN_0020ed50(param_1,0x11,&iStack_60,0,0);
      FUN_00174a90(param_1,0x76);
      *(s32 *)(iVar9 + 0x6b4) = param_2;
      FUN_0036d480(param_2,iVar9 + 0x6b4);
      FUN_001ef918(param_1,0);
      if (*(s32 *)(iVar9 + 0x8c4) == 9) {
        FUN_002185d0(param_1,param_2);
      }
      iVar4 = FUN_0024a430();
      if ((iVar4 == param_2) && ((*(u64 *)(iVar9 + 0x1d0) & 0x40) != 0)) {
        uVar3 = FUN_00408058();
        lVar6 = FUN_00443bc8(uVar3,200);
        iVar4 = (s32)((u64)(lVar6 << 1) >> 0x20) + 100;
        iVar7 = iVar4 / 0x28 + 1;
        iVar4 = iVar4 / iVar7;
        if (0 < iVar7) {
          fVar10 = 0.024543693f;
          uVar3 = *(u32 *)(iVar9 + 0x3c);
          while( true ) {
            uVar14 = *(u32 *)(iVar9 + 0x38);
            fVar11 = *(f32 *)(iVar9 + 0x34);
            fVar12 = *(f32 *)(iVar9 + 0x30);
            bVar2 = FUN_00408058();
            fVar13 = (f32)FUN_0044a2d0((f32)bVar2 * fVar10);
            fVar12 = fVar12 + fVar13 * 1.5f;
            bVar2 = FUN_00408058();
            fVar13 = (f32)FUN_0044a0e0((f32)bVar2 * fVar10);
            fVar11 = fVar11 + fVar13 * 1.5f;
            fVar13 = (f32)FUN_001967f8(fVar12,fVar11,uVar14,aiStack_5c);
            if (aiStack_5c[0] != 0) {
              uVar1 = *(u16 *)(D_0048A040 + 0x50);
              fStack_70 = fVar12;
              fStack_6c = fVar11;
              fStack_68 = fVar13 + 0.5f;
              uStack_64 = uVar3;
              uVar5 = FUN_00408058();
              FUN_001ddb38(&fStack_70,uVar1,8,iVar4 + (uVar5 & 7),0,0,0);
            }
            iVar7 = iVar7 + -1;
            if (iVar7 == 0) break;
            uVar3 = *(u32 *)(iVar9 + 0x3c);
          }
        }
        *(u64 *)(iVar9 + 0x1d0) = *(u64 *)(iVar9 + 0x1d0) & 0xffffffffffffffbfULL;
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021fb38);
#endif
#ifdef NON_MATCHING
void FUN_002200c0(u64 param_1, u64 param_2)
{
  s32 iVar1;
  bool bVar2;
  s64 lVar3;
  
  iVar1 = *(s32 *)((s32)param_1 + 0x550);
  bVar2 = false;
  if ((iVar1 == 0xd) || (iVar1 == 0xf)) {
    bVar2 = true;
  }
  if ((((!bVar2) || ((*(u64 *)((s32)param_2 + 0x48) & 0xe) != 6)) ||
      (lVar3 = FUN_0020c310(param_2), lVar3 == 0)) &&
     ((lVar3 = FUN_0020c310(param_1), lVar3 != 0 && ((*(u64 *)((s32)param_2 + 0x48) & 0xe) == 6)))
     ) {
    FUN_0030a520(param_1,param_2);
    FUN_001f0d68(param_1,param_2,1,0,0);
    FUN_00203a70(param_1,700);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002200c0);
#endif
#ifdef NON_MATCHING
void FUN_002201a0(s32 param_1, s32 param_2)
{
  char cVar1;
  s32 iVar2;
  u32 uVar3;
  s64 lVar4;
  u64 uVar5;
  s32 iVar6;
  s32 iVar7;
  s64 unaff_s4 = 0;
  
  iVar7 = 0;
  if ((*(u64 *)(param_2 + 0x48) & 0xe) == 6) {
    iVar7 = param_2;
  }
  if (*(s32 *)(param_1 + 0x8f4) == 1) {
    if (*(s32 *)(param_1 + 0x8a4) == 8) {
      if (iVar7 == 0) {
        iVar2 = *(s32 *)(param_1 + 0x8c4);
      }
      else {
        if (*(s32 *)(param_1 + 0x8a0) == iVar7) {
          FUN_003bb3d8(param_1,0);
          FUN_003bb3d8(param_1,20000);
          goto LAB_00220220;
        }
        iVar2 = *(s32 *)(param_1 + 0x8c4);
      }
    }
    else {
      iVar2 = *(s32 *)(param_1 + 0x8c4);
    }
  }
  else {
LAB_00220220:
    iVar2 = *(s32 *)(param_1 + 0x8c4);
  }
  if (iVar2 == 0x11) {
    return;
  }
  lVar4 = FUN_0020c310(param_1);
  if (lVar4 != 0) {
    return;
  }
  if (((*(s32 *)(param_1 + 0x8c4) == 0x37) && (lVar4 = FUN_00219d50(param_1), lVar4 != 0)) &&
     (iVar2 = *(s32 *)(param_1 + 0x480), iVar2 != 0)) {
    iVar6 = *(s32 *)(iVar2 + 900);
    if (iVar6 == param_1) {
      cVar1 = *(char *)(iVar2 + 0x264);
LAB_0022029c:
      if (cVar1 != '\x01') {
        return;
      }
      uVar5 = (*(s64 *)(iVar2 + 0x48) << 0x1c) >> 0x20 & 0x1f;
      if ((uVar5 != 2) && (uVar5 != 3)) {
        return;
      }
      if (*(char *)(iVar2 + 0x215) == '\x01') {
        FUN_0043b558();
        *(u8 *)(*(s32 *)(param_1 + 0x480) + 0x214) = 2;
        *(char *)(*(s32 *)(param_1 + 0x480) + 0x217) =
             (char)(s32)(*(f32 *)(*(s32 *)(*(s32 *)(param_1 + 0x480) + 0x160) + 0x54) * 60.0f);
        *(u64 *)(*(s32 *)(param_1 + 0x480) + 0x48) =
             *(u64 *)(*(s32 *)(param_1 + 0x480) + 0x48) & 0xfffffffffffffe0fULL | 0x30;
        return;
      }
      return;
    }
    if (((iVar6 != 0) && (*(s32 *)(iVar6 + 0x8c4) == 0x37)) && (*(s32 *)(iVar6 + 0x8a4) != 0x26)) {
      cVar1 = *(char *)(iVar2 + 0x264);
      goto LAB_0022029c;
    }
  }
  lVar4 = FUN_001fd9e0(param_1);
  if (lVar4 == 0) {
    if (*(s32 *)(param_1 + 0x8c4) != 0x37) {
      return;
    }
    iVar2 = *(s32 *)(param_1 + 0x8f4);
  }
  else {
    iVar2 = *(s32 *)(param_1 + 0x8f4);
  }
  if (iVar2 == 2) {
    if ((*(u64 *)(param_1 + 0x1c8) & 0x40000) == 0) {
      return;
    }
    iVar2 = *(s32 *)(param_1 + 0x2a4);
  }
  else {
    iVar2 = *(s32 *)(param_1 + 0x2a4);
  }
  if (iVar2 == param_2) {
    return;
  }
  if ((iVar2 != 0) && (iVar2 = FUN_0024a430(), iVar2 == *(s32 *)(param_1 + 0x2a4))) {
    return;
  }
  if (iVar7 == 0) {
    return;
  }
  if ((*(u64 *)(param_1 + 0x1c8) & 0x80000000000ULL) == 0) {
    if ((*(u64 *)(param_1 + 0x1c8) & 0x120000000000ULL) != 0) {
      uVar3 = FUN_00408058();
      lVar4 = FUN_00443bc8(uVar3,2000);
      FUN_0030a150(param_1,(s32)((u64)(lVar4 << 1) >> 0x20) + 1000,0);
      return;
    }
    iVar2 = *(s32 *)(param_1 + 0x8cc);
  }
  else {
    lVar4 = FUN_002cea70(iVar7 + *(char *)(iVar7 + 0x789) * 0x1c + 0x574);
    if (lVar4 == 0) {
      *(u32 *)(param_1 + 0x6e4) = D_004CD104;
      return;
    }
    iVar2 = *(s32 *)(param_1 + 0x8cc);
  }
  if (iVar2 == 0x1f) {
    FUN_0020eb78(param_1);
    goto LAB_002205e8;
  }
  if ((s64)(100 - *(char *)(*(s32 *)(iVar7 + 0x554) + 0x17)) <
      (s64)*(char *)(*(s32 *)(param_1 + 0x554) + 0x16)) {
    FUN_003bb670(param_1,10,param_2);
    FUN_001ef918(param_1,4);
    lVar4 = FUN_002cea70(iVar7 + *(char *)(iVar7 + 0x789) * 0x1c + 0x574);
    if (lVar4 == 0) {
      return;
    }
    FUN_00174a90(param_1,0x8e);
    return;
  }
  if (*(s32 *)(param_1 + 0x554) == *(s32 *)(param_2 + 0x554)) {
    return;
  }
  if ((((s32)(u32)*(u16 *)(iVar7 + 0x79c) >> (*(s32 *)(param_1 + 0x550) - 7U & 0x1f) & 1U) == 0)
     && (lVar4 = FUN_00219a78(param_1,iVar7), lVar4 != 0)) {
    unaff_s4 = 0;
  }
  if (unaff_s4 != 0) {
    FUN_003bb670(param_1,10,param_2);
    FUN_001ef918(param_1,4);
    return;
  }
  lVar4 = FUN_0020c320(param_1);
  if (((lVar4 != 0) || (iVar2 = *(s32 *)(param_1 + 0x550), iVar2 == 0x10)) || (iVar2 == 0x11)) {
    FUN_00307550(param_1,param_2);
    iVar2 = *(s32 *)(param_1 + 0x550);
  }
  iVar6 = 0;
  if (iVar2 == 6) {
LAB_00220554:
    iVar6 = 1;
LAB_00220558:
    uVar5 = *(u64 *)(param_2 + 0x48);
  }
  else if (iVar2 < 6) {
    uVar5 = *(u64 *)(param_2 + 0x48);
  }
  else {
    if (0xb < iVar2) goto LAB_00220558;
    if (9 < iVar2) goto LAB_00220554;
    uVar5 = *(u64 *)(param_2 + 0x48);
  }
  if ((uVar5 & 0xe) == 6) {
    iVar2 = *(s32 *)(param_2 + 0x550);
    if ((iVar2 == 6) || (((5 < iVar2 && (iVar2 < 0xc)) && (9 < iVar2)))) {
      iVar6 = iVar6 + 1;
    }
  }
  if ((iVar6 == 2) ||
     ((lVar4 = FUN_002cea70(iVar7 + *(char *)(iVar7 + 0x789) * 0x1c + 0x574), lVar4 == 0 &&
      (lVar4 = FUN_002cea70(param_1 + *(char *)(param_1 + 0x789) * 0x1c + 0x574), lVar4 != 0)))) {
    FUN_003bb670(param_1,10,param_2);
    FUN_001ef918(param_1,4);
    return;
  }
LAB_002205e8:
  FUN_003bb670(param_1,8,param_2);
  FUN_003bb3d8(param_1,20000);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002201a0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220668);
#endif
#ifdef NON_MATCHING
void FUN_002206a0(s64 param_1, s64 param_2)
{
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    D_004FF880 = 0;
    D_004FF88C = 0;
    D_004FF884 = 0;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002206a0);
#endif
void FUN_002206d0(u64 _a0, u64 _a1)
{
  FUN_002206a0(1,0xffff);
  return;
}
__asm__(".balign 8\n");
void FUN_002206f0(u64 _a0, u64 _a1)
{
  FUN_00220c68(_a0);
  return;
}
void FUN_00220710(s32 _a0, u64 _a1)
{
  FUN_00220dc0(_a0);
  return;
}
void FUN_00220730(s32 _a0, s32 _a1, s32 _a2)
{
  FUN_00220df0(_a0, _a1, _a2);
  return;
}
__asm__(".balign 8\n");
void FUN_00220750(s32 _a0, u64 _a1)
{
  FUN_00220e88(_a0);
  return;
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220770);
#ifdef NON_MATCHING
u32 FUN_00220778(u64 param_1, u64 param_2, u32 param_3)
{
  s64 lVar1;
  u32 uVar2;
  
  uVar2 = param_3 + 0xf & 0xfffffff0;
  if (uVar2 != param_3) {
    FUN_0045ce10(0x4ff890,(s32)param_2 + param_3,uVar2 - param_3);
  }
  FUN_00220ec8(param_1,param_2,param_3,0,5);
  while (lVar1 = FUN_002218f0(5), lVar1 != 0) {
    FUN_0021d9e0();
    FUN_00468318(1000);
  }
  if (uVar2 != param_3) {
    FUN_0045ce10((s32)param_2 + param_3,0x4ff890,uVar2 - param_3);
  }
  return param_3;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220778);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0022083C);
#endif
#ifdef NON_MATCHING
u32 FUN_00220840(s64 param_1, u32 * param_2)
{
  s32 iVar1;
  
  iVar1 = (s32)param_1;
  *param_2 = *(u32 *)(iVar1 + 0x2c);
  if (param_1 != 0) {
    if (*(s32 *)(iVar1 + 4) != 0) {
      *(u32 *)(*(s32 *)(iVar1 + 4) + 8) = *(u32 *)(iVar1 + 8);
      *(u32 *)(*(s32 *)(iVar1 + 8) + 4) = *(u32 *)(iVar1 + 4);
      *(u32 *)(iVar1 + 4) = 0;
    }
    FUN_002bd1a8();
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220840);
#endif
void FUN_00220890(u64 _a0, u64 _a1)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00220fa8(D_00490158);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002208d0(u64 param_1)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00221278(D_00490158,param_1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002208d0);
#endif
#ifdef NON_MATCHING
void FUN_00220918(u64 param_1, u64 param_2)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_002212e0(D_00490158,param_1,param_2);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220918);
#endif
void FUN_00220970(u64 param_1)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00221368(D_00490158,param_1);
  return;
}
__asm__(".balign 8\n");
void FUN_002209b8(u64 _a0, u64 _a1)
{
  FUN_0044ed60(0);
  FUN_002209f0((u64)&D_004ACEF8);
  return;
}
u8 FUN_002209e0(u64 _a0, u64 _a1)
{
  return D_00486E80 != 0;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002209f0(u64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  s64 lVar3;
  s64 lVar4;
  s32 iVar5;
  s32 iVar6;
  u32 uVar7;
  u8 auStack_2d0 [7];
  u8 auStack_2c9 [249];
  u32 auStack_1d0 [16];
  u8 auStack_190 [272];
  u32 uStack_80;
  u32 uStack_7c;
  
  lVar2 = FUN_0046c7b8();
  if (-1 < lVar2) {
    do {
      lVar3 = FUN_0046c9e8(lVar2,auStack_1d0);
      if (lVar3 == 0) break;
      uVar7 = auStack_1d0[0] & 0xf000;
      FUN_0045d568(auStack_2d0,param_1);
      FUN_0045d14c(auStack_2d0,0x4acf00);
      FUN_0045d14c(auStack_2d0,auStack_190);
      if (uVar7 == 0x2000) {
        iVar6 = D_00486E88 + 0x4ff8a8;
        FUN_0045d568(iVar6,auStack_2c9);
        FUN_0044e480(&uStack_80,iVar6);
        iVar5 = D_00486E8C * 0x10;
        *(s32 *)((u8*)D_005038A8 + iVar5) = iVar6;
        iVar1 = D_00486E88;
        *(u32 *)(&D_005038B0 + iVar5) = uStack_80;
        *(u32 *)(iVar5 + 0x5038b4) = uStack_7c;
        iVar5 = FUN_0045d680(iVar6);
        D_00486E88 = iVar1 + 1 + iVar5;
        D_00486E8C = D_00486E8C + 1;
      }
      if (((uVar7 == 0x1000) && (lVar4 = FUN_0045d41c(auStack_190,0x4acf08), lVar4 != 0)) &&
         (lVar4 = FUN_0045d41c(auStack_190,0x4acf10), lVar4 != 0)) {
        FUN_002209f0((u64)auStack_2d0);
      }
    } while (lVar3 != 0);
    FUN_0046c880(lVar2);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002209f0);
#endif
#ifdef NON_MATCHING
void FUN_00220b88(u8 * param_1, char * param_2)
{
  char cVar1;
  u8 *puVar2;
  s64 lVar3;
  u8 *puVar4;
  char *pcVar5;
  
  cVar1 = *param_2;
  pcVar5 = param_2;
  puVar4 = param_1;
  puVar2 = param_1;
  while (cVar1 != '\0') {
    cVar1 = *pcVar5;
    lVar3 = (s64)cVar1;
    pcVar5 = pcVar5 + 1;
    if (lVar3 == 0x2f) {
      lVar3 = 0x5c;
    }
    else if ((s32)cVar1 - 0x61U < 0x1a) {
      lVar3 = (s64)((cVar1 + -0x20) * 0x1000000 >> 0x18);
    }
    *puVar4 = (char)lVar3;
    puVar4 = puVar4 + 1;
    cVar1 = *pcVar5;
    if (lVar3 != 0x20) {
      puVar2 = puVar4;
    }
  }
  *puVar2 = 0;
  lVar3 = FUN_00462178(param_1,0x4acf18);
  if (lVar3 != 0) {
    param_1[7] = 0;
    FUN_0045d14c(param_1,param_1 + 0xf);
  }
  lVar3 = FUN_00462178(param_2,0x4acf28);
  if (lVar3 == 0) {
    FUN_0045d14c(param_1,0x4acf28);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220b88);
#endif
#ifdef NON_MATCHING
s32 FUN_00220c68(u64 param_1)
{
  u32 uVar1;
  u32 uVar2;
  s32 iVar3;
  s64 lVar4;
  s32 *piVar5;
  s32 iVar6;
  s32 iVar7;
  u8 auStack_120 [256];
  
  iVar7 = 0;
  FUN_00220b88(auStack_120,(char*)param_1);
  while ((iVar7 < D_00486E8C &&
         (lVar4 = FUN_0045d41c(*(u32 *)(D_005038A8 + iVar7 * 0x10),(u32)auStack_120 | 7),
         lVar4 != 0))) {
    iVar7 = iVar7 + 1;
  }
  if (iVar7 != D_00486E8C) {
    if (D_00486E94 == -1) {
      FUN_0045cfb8(0x5058a8,0,0x280);
    }
    iVar6 = 1;
    if (D_005058BC != 0) {
      piVar5 = (s32*)&D_005058BC;
      iVar6 = 2;
      while ((piVar5 = piVar5 + 5, iVar6 < 0x20 && (*piVar5 != 0))) {
        iVar6 = iVar6 + 1;
      }
    }
    if (iVar6 != 0x20) {
      iVar3 = iVar6 * 0x14;
      iVar7 = iVar7 * 0x10;
      uVar1 = *(u32 *)(&D_005038B0 + iVar7);
      *(u32 *)((u8*)D_005058A8 + iVar3) = *(u32 *)((u8*)D_005038A8 + iVar7);
      uVar2 = *(u32 *)(iVar7 + 0x5038b4);
      *(u32 *)(&D_005058AC + iVar3) = uVar1;
      D_00486E94 = D_00486E94 + 1;
      *(u32 *)(&D_005058B0 + iVar3) = uVar2;
      *(s32 *)(iVar3 + 0x5058b8) = D_00486E94;
      D_00486E90 = D_00486E90 + 1;
      *(u32 *)(&D_005058B4 + iVar3) = 0;
      return iVar6;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220c68);
#endif
u64 FUN_00220dc0(s32 param_1)
{
  D_00486E90 = D_00486E90 + -1;
  *(u32 *)((u8*)D_005058A8 + param_1 * 0x14) = 0;
  return 0;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_00220df0(s32 param_1, s32 param_2, s32 param_3)
{
  s32 iVar1;
  
  if (param_3 == 2) {
    param_2 = *(s32 *)(&D_005058B0 + param_1 * 0x14) - param_2;
  }
  else if (param_3 == 1) {
    param_2 = param_2 + *(s32 *)(&D_005058B4 + param_1 * 0x14);
  }
  if (param_2 < 0) {
    param_2 = 0;
  }
  *(s32 *)(&D_005058B4 + param_1 * 0x14) = param_2;
  iVar1 = *(s32 *)(&D_005058B0 + param_1 * 0x14);
  if (param_2 <= *(s32 *)(&D_005058B0 + param_1 * 0x14)) {
    iVar1 = param_2;
  }
  *(s32 *)(&D_005058B4 + param_1 * 0x14) = iVar1;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220df0);
#endif
struct S005058A8 {
  u32 unk0;
  u32 unk4;
  u32 unk8;
  u32 unkC;
  u32 unk10;
};
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff: v0/v1 vs v1/a0)
u32 FUN_00220e88(s32 param_1)
{
  return ((S005058A8 *)D_005058A8)[param_1].unk8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220e88);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff: v0/v1 vs v1/a0)
u32 FUN_00220ea8(s32 param_1)
{
  return ((S005058A8 *)D_005058A8)[param_1].unkC;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220ea8);
#endif
#ifdef NON_MATCHING
s32 FUN_00220ec8(s32 param_1, u64 param_2, s32 param_3, u64 param_4, u64 param_5)
{
  s32 iVar1;
  s32 iVar2;
  s32 *piVar3;
  
  param_1 = param_1 * 0x14;
  piVar3 = (s32 *)(&D_005058B4 + param_1);
  iVar1 = *piVar3;
  iVar2 = iVar1 + 0x7ff;
  if (-1 < iVar1) {
    iVar2 = iVar1;
  }
  D_004FF8A0 = param_3 + 0x7ffU & 0xfffff800;
  FUN_00221818(param_5,param_2,*(s32 *)(&D_005058AC + param_1) + (iVar2 >> 0xb),-param_3);
  param_3 = *piVar3 + param_3;
  D_00486E98 = D_00486E98 + 1;
  if (param_3 < 0) {
    param_3 = 0;
  }
  iVar2 = D_00486E98;
  *piVar3 = param_3;
  iVar1 = *(s32 *)(&D_005058B0 + param_1);
  if (param_3 <= *(s32 *)(&D_005058B0 + param_1)) {
    iVar1 = param_3;
  }
  *piVar3 = iVar1;
  return iVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220ec8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220FA0);
#endif
#ifdef NON_MATCHING
u32 FUN_00220fa8(u64 param_1)
{
  s32 iVar1;
  u64 (*pcVar2)(...);
  u32 uVar3;
  s64 lVar4;
  u64 uVar5;
  s32 iVar6;
  
  lVar4 = FUN_002218f0(0);
  uVar3 = 1;
  if (lVar4 == 0) {
    iVar6 = (s32)param_1;
    iVar1 = *(s32 *)(iVar6 + 0xe24);
    if (iVar1 != 0) {
      *(u32 *)(iVar1 + 0x2c) = *(u32 *)(iVar1 + 0x1c);
      *(u32 *)(iVar1 + 0x20) = *(u32 *)(iVar1 + 0x1c);
      *(u32 *)(*(s32 *)(iVar6 + 0xe24) + 0x1c) = 0;
      iVar1 = *(s32 *)(iVar6 + 0xe24);
      *(u32 *)(*(s32 *)(iVar1 + 4) + 8) = *(u32 *)(iVar1 + 8);
      *(u32 *)(*(s32 *)(iVar1 + 8) + 4) = *(u32 *)(iVar1 + 4);
      *(u32 *)(iVar1 + 4) = 0;
      pcVar2 = *(u64 (**)(...))(*(s32 *)(iVar6 + 0xe24) + 0x34);
      if (pcVar2 == (u64 (*)(...))0) {
        *(u32 *)(iVar6 + 0xe24) = 0;
      }
      else {
        (*pcVar2)();
        *(u32 *)(iVar6 + 0xe24) = 0;
      }
    }
    lVar4 = FUN_002210d0(param_1);
    *(s32 *)(iVar6 + 0xe24) = (s32)lVar4;
    if (lVar4 == 0) {
      uVar3 = 1;
      if (*(s32 *)(iVar6 + 0xe1c) == iVar6 + 0xe18) {
        uVar3 = 0;
      }
    }
    else {
      FUN_002bcf88(0x51f420,*(u32 *)((s32)lVar4 + 0xc),0);
      uVar5 = FUN_00220ea8(*(u32 *)(*(s32 *)(iVar6 + 0xe24) + 0x14));
      FUN_00220df0(*(u32 *)(*(s32 *)(iVar6 + 0xe24) + 0x14),
                   *(u32 *)(*(s32 *)(iVar6 + 0xe24) + 0x18),0);
      iVar1 = *(s32 *)(iVar6 + 0xe24);
      FUN_00220ec8(*(u32 *)(iVar1 + 0x14),*(u32 *)(iVar1 + 0xc),
                   *(u32 *)(iVar1 + 0x1c),*(u32 *)(iVar1 + 0x34),0);
      FUN_00220df0(*(u32 *)(*(s32 *)(iVar6 + 0xe24) + 0x14),uVar5,0);
      uVar3 = 1;
    }
  }
  return uVar3;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220fa8);
#endif
#ifdef NON_MATCHING
s32 FUN_002210d0(s32 param_1)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(param_1 + 0xe1c);
  if (iVar1 == param_1 + 0xe18) {
    iVar1 = 0;
  }
  return iVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002210d0);
#endif
#ifdef NON_MATCHING
u64 FUN_002210f8(u64 param_1)
{
  u32 uVar1;
  s32 iVar2;
  s32 iVar3;
  s32 iVar4;
  s32 iVar5;
  
  iVar4 = (s32)param_1;
  iVar3 = iVar4 + 0xc;
  *(s32 **)(iVar4 + 8) = &D_00490160;
  iVar2 = 0x3f;
  do {
    *(u32 *)(iVar3 + 4) = 0;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + 0x38;
  } while (iVar2 != -1);
  iVar2 = iVar4 + 0xe0c;
  *(s32 *)(iVar4 + 0xe14) = iVar2;
  *(s32 *)(iVar4 + 0xe10) = iVar2;
  iVar5 = 0;
  *(s32 *)(iVar4 + 0xe1c) = iVar4 + 0xe18;
  iVar3 = iVar4 + 0xc;
  *(s32 *)(iVar4 + 0xe20) = iVar4 + 0xe18;
  do {
    uVar1 = *(u32 *)(iVar4 + 0xe14);
    iVar5 = iVar5 + 1;
    *(s32 *)(iVar3 + 4) = iVar2;
    *(u32 *)(iVar3 + 8) = uVar1;
    *(s32 *)(*(s32 *)(iVar4 + 0xe14) + 4) = iVar3;
    *(s32 *)(iVar4 + 0xe14) = iVar3;
    iVar3 = iVar3 + 0x38;
  } while (iVar5 < 0x40);
  *(u32 *)(iVar4 + 0xe24) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002210f8);
#endif
#ifdef NON_MATCHING
s32 FUN_00221190(s32 param_1, u64 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6)
{
  u32 uVar1;
  s32 iVar2;
  
  iVar2 = *(s32 *)(param_1 + 0xe10);
  if (iVar2 == param_1 + 0xe0c) {
    iVar2 = 0;
  }
  else {
    *(u32 *)(iVar2 + 0xc) = param_3;
    *(s32 *)(iVar2 + 0x14) = (s32)param_2;
    uVar1 = FUN_00220ea8(param_2);
    *(u32 *)(iVar2 + 0x18) = uVar1;
    *(u32 *)(iVar2 + 0x1c) = param_4;
    *(u32 *)(iVar2 + 0x34) = param_6;
    *(u32 *)(iVar2 + 0x20) = 0;
    *(u32 *)(iVar2 + 0x2c) = 0;
    *(u32 *)(iVar2 + 0x30) = 0;
    *(u32 *)(iVar2 + 0x28) = 0;
    if (param_5 != 0) {
      param_5 = param_5 + D_00488280;
    }
    *(s32 *)(iVar2 + 0x24) = param_5;
    *(u32 *)(*(s32 *)(iVar2 + 4) + 8) = *(u32 *)(iVar2 + 8);
    *(u32 *)(*(s32 *)(iVar2 + 8) + 4) = *(u32 *)(iVar2 + 4);
    *(u32 *)(iVar2 + 4) = 0;
    uVar1 = *(u32 *)(param_1 + 0xe20);
    *(s32 *)(iVar2 + 4) = param_1 + 0xe18;
    *(u32 *)(iVar2 + 8) = uVar1;
    *(s32 *)(*(s32 *)(param_1 + 0xe20) + 4) = iVar2;
    *(s32 *)(param_1 + 0xe20) = iVar2;
  }
  return iVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221190);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221270);
#endif
void FUN_00221278(s32 param_1, s32 param_2)
{
  if (((param_2 != 0) && (*(s32 *)(param_2 + 4) != 0)) && (*(s32 *)(param_1 + 0xe24) != param_2)) {
    *(u32 *)(param_2 + 0x2c) = *(u32 *)(param_2 + 0x20);
    *(u32 *)(*(s32 *)(param_2 + 4) + 8) = *(u32 *)(param_2 + 8);
    *(u32 *)(*(s32 *)(param_2 + 8) + 4) = *(u32 *)(param_2 + 4);
    *(u32 *)(param_2 + 4) = 0;
    if (*(u64 (**)(...))(param_2 + 0x34) != (u64 (*)(...))0) {
      (*(u64 (*)(...))*(u32*)(param_2 + 0x34))(param_2);
    }
  }
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FUN_002212e0(s32 param_1, s32 param_2, s64 param_3)
{
  u32 uVar1;
  u32 uVar2;
  
  FUN_00220fa8();
  uVar2 = 0;
  if (*(s32 *)(param_2 + 4) == 0) {
    uVar2 = 1;
    if (param_3 != 0) {
      *(u32 *)param_3 = *(u32 *)(param_2 + 0x2c);
    }
    *(u32 *)(param_2 + 0x14) = 0;
    uVar1 = *(u32 *)(param_1 + 0xe14);
    *(s32 *)(param_2 + 4) = param_1 + 0xe0c;
    *(u32 *)(param_2 + 8) = uVar1;
    *(s32 *)(*(s32 *)(param_1 + 0xe14) + 4) = param_2;
    *(s32 *)(param_1 + 0xe14) = param_2;
  }
  return uVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002212e0);
#endif
#ifdef NON_MATCHING
u32 FUN_00221368(u64 param_1, u64 param_2)
{
  s64 lVar1;
  u32 auStack_30 [4];
  
  *(u32 *)((s32)param_2 + 0x30) = 1;
  while( true ) {
    FUN_0021d9e0();
    lVar1 = FUN_002212e0(param_1,param_2,(s64)auStack_30);
    if (lVar1 != 0) break;
    FUN_00468318(1000);
  }
  return auStack_30[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221368);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002213C8);
#endif
#ifdef NON_MATCHING
u64 FUN_002213d0(u64 param_1, u64 param_2, u64 param_3, u64 param_4, s64 param_5, u64 param_6)
{
  u64 uVar1;
  s32 iVar2;
  
  if (param_5 == 0) {
    if (D_00490158 == 0) {
      FUN_00477300(0);
    }
    uVar1 = FUN_00221190(D_00490158,param_1,param_2,param_3,param_4,param_6);
    FUN_00220890();
  }
  else {
    uVar1 = FUN_002bd148(0x38);
    iVar2 = (s32)uVar1;
    *(u32 *)(iVar2 + 4) = 0;
    *(u32 *)(iVar2 + 0x2c) = 0;
    *(s32 *)(iVar2 + 0x34) = (s32)param_5;
    FUN_00220ec8(param_1,param_2,param_3,param_5,4);
    *(s32 *)(iVar2 + 0x2c) = (s32)param_3;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002213d0);
#endif
#ifdef NON_MATCHING
void FUN_002214b8(u64 param_1, s64 param_2, s64 param_3)
{
  s64 lVar1;
  
  if (param_2 != 0) {
    FUN_003cba28();
    if (param_3 != 0) {
      while (lVar1 = FUN_00220fa8(param_1), lVar1 != 0) {
        FUN_003cba28();
        FUN_0021d9e0();
        FUN_00468318(1000);
      }
    }
    FUN_003cba28();
    FUN_003cd8a0();
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002214b8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221538);
#endif
void FUN_00221540(u64 _a0, u64 _a1)
{
  return;
}
void FUN_00221548(u64 param_1, u64 param_2)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_002214b8(D_00490158,param_1,param_2);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002215a0(u32 param_1)
{
  bool bVar1;
  s32 iVar2;
  s64 lVar3;
  
  FUN_0046a530(0);
  while( true ) {
    lVar3 = FUN_0046ab78(0x505b48,0x65686577,0);
    if (lVar3 < 0) {
      FUN_004719a8(0x4acf70);
    }
    if (D_00505B6C != 0) break;
    iVar2 = 9999;
    do {
      bVar1 = iVar2 != 0;
      iVar2 = iVar2 + -1;
    } while (bVar1);
  }
  D_00505B80 = param_1;
  FUN_0046ad58(0x505b48,0,0,0x505b80,0x10,0,0,0);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002215a0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221670);
#endif
#ifdef NON_MATCHING
void FUN_00221678(u32 param_1)
{
  u32 uVar1;
  u64 uVar2;
  s32 iVar3;
  
  uVar1 = 0;
  iVar3 = 0;
  switch(param_1) {
  case 0xfb:
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    uVar1 = FUN_003fb3f0(D_0048A2A0);
    break;
  case 0xfc:
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    uVar1 = FUN_003fb3e8(D_0048A2A0);
    break;
  case 0xfd:
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    uVar1 = FUN_003fb3f8(D_0048A2A0);
    break;
  case 0xfe:
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    uVar1 = FUN_003fb3e0(D_0048A2A0);
    break;
  case 0xff:
    if (D_0048A2A0 == 0) {
      uVar2 = FUN_002bd148(5000);
      D_0048A2A0 = FUN_003fb340(uVar2);
    }
    uVar1 = FUN_003fb3d8(D_0048A2A0);
    break;
  default:
    goto switchD_002216b4_default;
  }
  iVar3 = 1;
switchD_002216b4_default:
  D_00486E80 = param_1;
  D_00486E84 = uVar1;
  if (iVar3 != 0) {
    D_004CD11C = iVar3;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221678);
#endif
#ifdef NON_MATCHING
void FUN_002217f0(u64 _a0, u64 _a1)
{
  FUN_00221968();
  FUN_00221678(D_00505BC4);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002217f0);
#endif
#ifdef NON_MATCHING
u32 FUN_00221818(u32 param_1, u64 param_2, u32 param_3, s64 param_4)
{
  s32 iVar1;
  s32 iVar2;
  
  iVar2 = (s32)param_4;
  iVar1 = -iVar2;
  if (-1 < param_4) {
    iVar1 = iVar2 << 0xb;
  }
  FUN_00467e60(param_2,(s32)param_2 + (iVar1 + 0x7ffU & 0xfffff800));
  D_00505B90 = 0;
  D_00505B80 = param_1;
  D_00505B84 = (s32)param_2;
  D_00505B88 = param_3;
  D_00505B8C = iVar2;
  FUN_0046ad58(0x505b48,1,0,0x505b80,0x10,0x505bc0,0x10,0);
  FUN_00221678(D_00505BC4);
  return D_00505BC0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221818);
#endif
#ifdef NON_MATCHING
u32 FUN_002218f0(u32 param_1)
{
  D_00505B80 = param_1;
  FUN_0046ad58(0x505b48,2,0,0x505b80,0x10,0x505bc0,0x10,0);
  FUN_00221678(D_00505BC4);
  return D_00505BC0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002218f0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221960);
#endif
#ifdef NON_MATCHING
u32 FUN_00221968(u64 _a0, u64 _a1)
{
  FUN_0046ad58(0x505b48,5,0,0,0,0x505bc0,0x10,0);
  return D_00505BC0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221968);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002219B8);
#endif
#ifdef NON_MATCHING
u64 FUN_002219d8(u64 param_1)
{
  s32 iVar1;
  
  iVar1 = (s32)param_1;
  *(s32 **)(iVar1 + 8) = &D_00490180;
  *(u8 **)(iVar1 + 0x10) = (u8*)&D_004CD030;
  *(u32 *)(iVar1 + 0xc) = 0;
  *(u32 *)(iVar1 + 0x14) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002219d8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221A00);
#endif
#ifdef NON_MATCHING
void FUN_00221a08(s64 param_1, u64 param_2)
{
  s32 iVar1;
  u64 uVar2;
  u8 auStack_70 [4];
  u8 *puStack_6c;
  u32 uStack_60;
  u8 *puStack_5c;
  u32 uStack_50;
  u8 *puStack_4c;
  
  if (param_1 != 0) {
    if (D_0048FB70 == 0) {
      FUN_00473b68();
    }
    iVar1 = D_0048FB70;
    uVar2 = FUN_0045d680(0x4acfe0);
    FUN_0046f8c0(&uStack_60,0x4acfe0,uVar2);
    uVar2 = FUN_0045d680(param_1);
    FUN_00474188(auStack_70,param_1,uVar2,puStack_5c,uStack_60);
    FUN_00477490(iVar1 + 0xc,auStack_70);
    if (puStack_6c != (u8*)&D_004CD030) {
      uVar2 = FUN_002bb658();
      FUN_002bc9f8(uVar2,puStack_6c);
    }
    if (puStack_5c != (u8*)&D_004CD030) {
      uVar2 = FUN_002bb658();
      FUN_002bc9f8(uVar2,puStack_5c);
    }
  }
  if (D_0048FB70 == 0) {
    FUN_00473b68();
  }
  iVar1 = D_0048FB70;
  uVar2 = FUN_0045d680(0x4acfe8);
  FUN_0046f8c0(&uStack_50,0x4acfe8,uVar2);
  uVar2 = FUN_0045d680(param_2);
  FUN_00474188(auStack_70,param_2,uVar2,puStack_4c,uStack_50);
  FUN_00477490(iVar1 + 0xc,auStack_70);
  if (puStack_6c != (u8*)&D_004CD030) {
    uVar2 = FUN_002bb658();
    FUN_002bc9f8(uVar2,puStack_6c);
  }
  if (puStack_4c != (u8*)&D_004CD030) {
    uVar2 = FUN_002bb658();
    FUN_002bc9f8(uVar2,puStack_4c);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221a08);
#endif
#ifdef NON_MATCHING
s64 FUN_00221bb0(s64 param_1)
{
  s64 lVar1;
  
  if (param_1 != 0) {
    if (D_0048FB70 == 0) {
      FUN_00473b68(param_1,0xffffffffffffffffULL);
    }
    lVar1 = FUN_00109c38(*(u32 *)(D_0048FB70 + 0x14),0xffffffffffffffffULL);
    if (lVar1 == 0) {
      lVar1 = 0x4acff0;
    }
    FUN_00221a08(0x4ad008,lVar1);
    if (D_0048FB70 == 0) {
      FUN_00473b68();
    }
    FUN_00109788(*(u32 *)(D_0048FB70 + 0x14),0xfffffffffffffffeULL);
  }
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221bb0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221C48);
#endif
void FUN_00221c50(s32 param_1, s32 param_2)
{
  u64 uVar1;
  
  uVar1 = FUN_0019b0a0(*(u32 *)(param_1 + 0x14),*(u32 *)(param_2 + 4));
  FUN_00221bb0(uVar1);
  return;
}
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221C78);
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00221c88(u8 *param_1)
{
  *(u32 *)(param_1 + 8) = *(u32 *)(param_1 + 4);
  if (*(s32 *)(param_1 + 0x14) == 0x120) {
    *(u32 *)(param_1 + 0xc) = FUN_002f3058(param_1, param_1 + 0x10);
  } else {
    *(u32 *)(param_1 + 0xc) = *(u32 *)(param_1 + 0x14);
    *(u32 *)(param_1 + 0x10) = *(u32 *)(param_1 + 0x18);
    *(u32 *)(param_1 + 0x14) = 0x120;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221c88);
#endif
void FUN_00221ce8(u8 * param_1)
{
  *(u32 *)(param_1 + 0x14) = FUN_002f3058(param_1, param_1 + 0x18);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00221d18(u64 param_1, u64 param_2)
{
  u64 result = FUN_002f2020(param_1);
  result = FUN_001a9ef0(*(u32 *)((u8 *)param_1 + 0x20), D_004AD090, result);
  FUN_002f1f90(param_1, result);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221d18);
#endif
u8 FUN_00221d68(u8 * param_1, s32 param_2)
{
  if (*(s32 *)(param_1 + 0xC) == param_2) {
    FUN_00221c88(param_1);
    return 1;
  }
  return 0;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00221d98(u64 param_1, u64 param_2)
{
  if (!FUN_00221d68((u8 *)param_1, (s32)param_2)) {
    FUN_00221d18(param_1, param_2);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221d98);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00221de0(u64 param_1, u64 param_2, u64 param_3, s32 param_4)
{
  if (FUN_00221d68((u8 *)param_1, (s32)param_2) != 0) {
    return;
  }
  if (param_4 == *(s32 *)((u8 *)param_1 + 4)) {
    FUN_00221d18(param_1, param_2);
    return;
  }
  u64 a = FUN_002f2020(param_1, param_2);
  u64 b = FUN_002f2020(param_1, param_3);
  u64 r = FUN_001a9ef0(*(u32 *)((u8 *)param_1 + 0x20), D_004AD0A0, a, b, param_4);
  FUN_002f1f90(param_1, r);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221de0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00221ea0(u64 param_1)
{
  if (*(u32 *)((u8 *)param_1 + 0xC) != 0x116) {
    FUN_002f1f90(param_1, D_004AD0D0);
  }
  u32 result = *(u32 *)((u8 *)param_1 + 0x10);
  FUN_00221c88((u8 *)param_1);
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221ea0);
#endif
void FUN_00221ee8(u32 * param_1, u32 param_2, u32 param_3)
{
  s32 *p = (s32 *)param_1;
  p[1] = (s32)param_3;
  p[3] = -1;
  p[0] = (s32)param_2;
  p[4] = -1;
}
void FUN_00221f00(s32 param_1, u32 * param_2, u64 param_3)
{
  u32 ret = FUN_003b31b0(*(u32 *)(param_1 + 0x1C), param_3);
  FUN_00221ee8(param_2, 4, ret);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00221f40(u64 param_1, u64 param_2)
{
  FUN_00221f00((s32)param_1, (u32 *)param_2, FUN_00221ea0(param_1));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221f40);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 FUN_00221f80(s32 param_1, u32 param_2)
{
  u8 *p = *(u8 **)(param_1 + 0x1C);
  u8 *q = *(u8 **)p;
  if (*(s32 *)(q + 0x38) < *(s32 *)(p + 0x30) + 1) {
    u32 base = (u32)FUN_003905f0(*(u32 *)(param_1 + 0x20),
                                 *(u32 *)(q + 0x18),
                                 (u64)(q + 0x38), 0xC, 0x7FFFFFFD, D_004AD0E0);
    *(u32 *)(q + 0x18) = base;
  }
  u32 index = *(u32 *)(p + 0x30);
  *(u32 *)(*(u32 *)(q + 0x18) + index * 0xC) = param_2;
  s32 oldCount = *(s32 *)(p + 0x30);
  *(s32 *)(p + 0x30) = oldCount + 1;
  return oldCount;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221f80);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222020(u64 param_1, u64 param_2, s32 param_3)
{
  u32 *p = *(u32 **)((u8 *)param_1 + 0x1c);
  FUN_002f1e98(param_1, p[0xd] + param_3 + 1, 0xc8, D_004AD0E8);
  u32 result = FUN_00221f80((s32)param_1, (u32)param_2);
  *(u32 *)((u8 *)p + (p[0xd] + param_3) * 4 + 0x2b8) = result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222020);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002220a0(s32 param_1, s32 param_2)
{
  s32 *p = *(s32 **)(param_1 + 0x1c);
  p[0xd] += param_2;
  for (; param_2 != 0; --param_2) {
    s32 idx = p[(p[0xd] - param_2) + 0xae];
    *(s32 *)(idx * 0xc + *(s32 *)(p[0] + 0x18) + 4) = p[6];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002220a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222100(s32 param_1, s32 param_2)
{
  s32 *p = *(s32 **)(param_1 + 0x1c);
  s32 count = p[0xd];
  while (param_2 < count) {
    count = count - 1;
    p[0xd] = count;
    s32 idx = p[count + 0xae];
    *(s32 *)(idx * 0xc + *(s32 *)(p[0] + 0x18) + 8) = p[6];
    count = p[0xd];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222100);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222160(u64 param_1, u64 param_2, u64 param_3)
{
  u64 hash = FUN_0045d680(param_2);
  hash = FUN_002bf408(*(u32 *)((u8 *)param_1 + 0x20), param_2, hash);
  FUN_00222020(param_1, hash, (s32)param_3);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222160);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void FUN_002221c0(s32 param_1, u64 param_2)
{
  FUN_00222160(param_1, param_2, 0);
  FUN_002220a0(param_1, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002221c0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_002221f8(s32 *param_1, u32 param_2, s32 *param_3)
{
  u8 *ctx = *(u8 **)param_1;
  u32 count = ctx[0x44];
  for (u32 i = 0; i < count; ++i) {
    s32 *entry = param_1 + 0xe + i * 5;
    if (entry[0] == param_3[0] && entry[1] == param_3[1]) {
      return i;
    }
  }
  FUN_002f1e98(param_1[3], count + 1, 0x20, D_004AD0F8);
  u32 *slot = (u32 *)param_1;
  if (*(s32 *)(slot[0] + 0x24) < (s32)(count + 1)) {
    u64 values = FUN_003905f0(param_1[4], *(u32 *)(slot[0] + 0x1c),
                              (u64)(slot[0] + 0x24), 4, 0x7FFFFFFD, D_004AD0E0);
    *(u32 *)(slot[0] + 0x1c) = (u32)values;
  }
  *(u32 *)(*(u32 *)(slot[0] + 0x1c) + count * 4) = param_2;
  u32 *dst = (u32 *)((u8 *)param_1 + 0x38 + count * 0x14);
  u32 *src = (u32 *)param_3;
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  ctx[0x44] = (u8)(count + 1);
  return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002221f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 FUN_00222348(s32 *param_1, s32 param_2)
{
  s32 i = param_1[0xd] - 1;
  if (i >= 0) {
    s32 *idxPtr = param_1 + i + 0xae;
    s32 *entries = *(s32 **)(*param_1 + 0x18);
    do {
      if (param_2 == entries[(*idxPtr) * 3]) {
        return i;
      }
      --i;
      --idxPtr;
    } while (i >= 0);
  }
  return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222348);
#endif
void FUN_002223a0(s32 param_1, s32 param_2)
{
  s32 *node = *(s32 **)(param_1 + 0x14);
  while (node != NULL && node[2] > param_2) {
    node = (s32 *)*node;
  }
  if (node != NULL) {
    node[3] = 1;
  }
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002223d8(s64 param_1, u64 param_2, u64 param_3, s64 param_4)
{
  if (param_1 == 0) {
    FUN_00221ee8((u32 *)param_3, 7, 0xff);
  } else {
    s32 index = FUN_00222348((s32 *)param_1, (s32)param_2);
    if (index < 0) {
      FUN_002223d8(*(s32 *)((u8 *)param_1 + 8), param_2, param_3, 0);
      s32 *out = (s32 *)param_3;
      if (out[0] == 7) {
        if (param_4 != 0) {
          out[1] = (s32)FUN_003b31b0(param_1, param_2);
        }
      } else {
        out[1] = (s32)FUN_002221f8((s32 *)param_1, (u32)param_2, out);
        out[0] = 6;
      }
    } else {
      FUN_00221ee8((u32 *)param_3, 5, (u32)index);
      if (param_4 == 0) {
        FUN_002223a0((s32)param_1, index);
      }
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002223d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u64 FUN_002224d8(s32 param_1, u64 param_2, u64 param_3)
{
  u64 result = FUN_00221ea0(param_1);
  FUN_002223d8((s64)*(s32 *)(param_1 + 0x1c), result, param_2, param_3);
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002224d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222538(s32 param_1, s32 param_2, s32 param_3, u64 param_4)
{
  s32 *node = *(s32 **)(param_1 + 0x1c);
  s32 *entry = (s32 *)param_4;
  s32 diff = param_2 - param_3;
  if (entry[0] == 0xC) {
    diff += 1;
    if (diff > 0) {
      FUN_003b3008(node, diff - 1);
    } else {
      diff = 0;
    }
    FUN_003b3248(node, entry, diff);
  } else {
    if (entry[0] != 0) {
      FUN_003b3728(node, entry);
    }
    if (diff > 0) {
      s32 saved = *(s32 *)((u8 *)node + 0x24);
      FUN_003b3008(node, diff);
      FUN_003b2938(node, saved, diff);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222538);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002225e8(u64 param_1, u64 param_2, s64 param_3)
{
  s32 *p = *(s32 **)((u8 *)param_1 + 0x1c);
  FUN_002220a0((s32)param_1, (s32)param_2);
  FUN_002f1e98(param_1, p[0xd], 0x64, D_004AD108);
  *(u8 *)(*p + 0x45) = (u8)p[0xd];
  *(u8 *)(*p + 0x46) = (u8)param_3;
  if (param_3 != 0) {
    FUN_002221c0((s32)param_1, (u64)D_004AD118);
  }
  FUN_003b3008(p, p[0xd]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002225e8);
#endif
void FUN_00222670(s32 param_1, u32 * param_2, u32 param_3)
{
  s32 *p = (s32 *)param_2;
  s32 tmp;
  p[4] = (s32)param_3;
  p[1] = -1;
  tmp = *(s32 *)(param_1 + 0x34);
  p[3] = 0;
  p[2] = tmp;
  p[0] = *(s32 *)(param_1 + 0x14);
  *(s32 **)(param_1 + 0x14) = p;
}
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222698(u64 param_1)
{
  u8 *base = (u8 *)param_1;
  s32 *node = *(s32 **)(base + 0x14);
  *(u32 *)(base + 0x14) = (u32)node[0];
  FUN_00222100(*(s32 *)(base + 0xc), node[2]);
  if (node[3] != 0) {
    FUN_003b43b0(param_1, 0x21, node[2], 0, 0);
  }
  *(u32 *)(base + 0x24) = *(u32 *)(base + 0x34);
  FUN_003b2ed0(param_1, node[1]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222698);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222710(s32 param_1, s32 *param_2, u64 param_3)
{
  u8 *node = *(u8 **)(param_1 + 0x1c);
  u32 root = *(u32 *)node;
  if (*(s32 *)(root + 0x34) < *(s32 *)(node + 0x2c) + 1) {
    *(u32 *)(root + 0x10) = (u32)FUN_003905f0(
        *(u32 *)(param_1 + 0x20), *(u32 *)(root + 0x10), root + 0x34,
        4, 0x3ffff, D_004AD120);
  }
  s32 index = *(s32 *)(node + 0x2c);
  *(u32 *)(*(u32 *)(root + 0x10) + index * 4) = (u32)*param_2;
  *(s32 *)(node + 0x2c) = index + 1;
  u64 reg = FUN_003b43f0(node, 0x22, 0, index);
  FUN_00221ee8((u32 *)param_3, 10, (u32)reg);
  u32 count = *(u8 *)(*param_2 + 0x44);
  for (s32 i = 0; i < (s32)count; ++i) {
    u8 *entry = (u8 *)param_2 + 0x38 + i * 0x14;
    u32 kind = *(u32 *)entry == 5 ? 0 : 4;
    FUN_003b43b0(node, kind, 0, *(u32 *)(entry + 4), 0);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222710);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222838(s32 param_1, s32 *param_2)
{
  u32 state = (u32)FUN_003a6a80(*(u32 *)(param_1 + 0x20));
  param_2[0] = (s32)state;
  s32 p = *(s32 *)(param_1 + 0x1C);
  param_2[3] = param_1;
  param_2[2] = p;
  param_2[4] = *(s32 *)(param_1 + 0x20);
  *(s32 **)(param_1 + 0x1C) = param_2;
  param_2[8] = -1;
  param_2[6] = 0;
  param_2[7] = 0;
  param_2[9] = 0;
  param_2[10] = 0;
  param_2[1] = (s32)FUN_00242da8(*(u32 *)(param_1 + 0x20), 0, 0);
  param_2[5] = 0;
  param_2[11] = 0;
  param_2[12] = 0;
  param_2[13] = 0;
  *(u8 *)(state + 0x47) = 2;
  *(u32 *)(state + 0x20) = *(u32 *)(param_1 + 0x2C);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222838);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002228e0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u8 *desc = *(u8 **)(state + 0x1c);
  u32 alloc = *(u32 *)(state + 0x20);
  s32 *info = *(s32 **)desc;
  FUN_00222100((s32)param_1, 0);
  FUN_003b43b0(desc, 0x1b, 0, 1, 0);
  *(u32 *)((u8 *)info + 0x0c) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x0c),
      (s64)*(s32 *)((u8 *)info + 0x2c) << 3,
      (s64)*(s32 *)(desc + 0x18) << 3);
  *(s32 *)((u8 *)info + 0x2c) = *(s32 *)(desc + 0x18);
  *(u32 *)((u8 *)info + 0x14) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x14),
      (s64)*(s32 *)((u8 *)info + 0x30) << 2,
      (s64)*(s32 *)(desc + 0x18) << 2);
  *(s32 *)((u8 *)info + 0x30) = *(s32 *)(desc + 0x18);
  *(u32 *)((u8 *)info + 0x08) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x08),
      (s64)*(s32 *)((u8 *)info + 0x28) << 3,
      (s64)*(s32 *)(desc + 0x28) << 3);
  *(s32 *)((u8 *)info + 0x28) = *(s32 *)(desc + 0x28);
  *(u32 *)((u8 *)info + 0x10) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x10),
      (s64)*(s32 *)((u8 *)info + 0x34) << 2,
      (s64)*(s32 *)(desc + 0x2c) << 2);
  *(s32 *)((u8 *)info + 0x34) = *(s32 *)(desc + 0x2c);
  *(u32 *)((u8 *)info + 0x18) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x18),
      (s64)*(s32 *)((u8 *)info + 0x38) * 12,
      (s64)*(s32 *)(desc + 0x30) * 12);
  *(s32 *)((u8 *)info + 0x38) = *(s32 *)(desc + 0x30);
  *(u32 *)((u8 *)info + 0x1c) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x1c),
      (s64)*(s32 *)((u8 *)info + 0x24) << 2,
      (s64)*(u8 *)((u8 *)info + 0x44) << 2);
  *(u32 *)((u8 *)info + 0x24) = *(u8 *)((u8 *)info + 0x44);
  *(u32 *)(state + 0x1c) = *(u32 *)(desc + 0x08);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002228e0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00222a70(u64 param_1, u64 param_2, u32 param_3)
{
  u8 state[0x40];
  u8 nested[0x178];
  *(u32 *)(state + 0x28) = param_3;
  *(u32 *)(state + 0x30) = 0;
  u64 hash = FUN_0045d680(*(u32 *)((u8 *)param_2 + 0x10));
  hash = FUN_002bf408((s32)param_1, *(u32 *)((u8 *)param_2 + 0x10), hash);
  FUN_002f2160((s32)param_1, (u64)state, param_2, hash);
  FUN_00222838((s32)state, (s32 *)nested);
  FUN_00221c88(state);
  FUN_00224ce0((u64)state);
  if (*(s32 *)(state + 0xC) != 0x120) {
    FUN_002f1f90((u64)state, D_004AD138);
  }
  FUN_002228e0((u64)state);
  return *(u32 *)nested;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222a70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222b18(u64 param_1, u64 param_2)
{
  u32 node = *(u32 *)((s32)param_1 + 0x1c);
  u32 buf[8];
  FUN_003b3788(node);
  FUN_00221c88((u8 *)param_1);
  FUN_00221f40(param_1, (u64)buf);
  FUN_003b3e08(node, param_2, (u64)buf);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b18);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222b80(u64 param_1, u64 param_2)
{
  FUN_00221c88((u8 *)param_1);
  FUN_00223ad0(param_1, param_2);
  FUN_003b3808(*(u32 *)((u8 *)param_1 + 0x1C), param_2);
  FUN_00221d98(param_1, 0x5D);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b80);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222bd8(u64 param_1, s32 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  u32 bufA[8];
  u32 bufB[8];
  if (*(s32 *)(state + 0xc) == 0x116) {
    FUN_002f1e98(param_1, *(u32 *)(param_2 + 0x18), 0x7ffffffd, D_004AD148);
    *(s32 *)(param_2 + 0x18) = *(s32 *)(param_2 + 0x18) + 1;
    FUN_00221f40(param_1, (u64)bufA);
  } else {
    FUN_00222b80(param_1, (u64)bufA);
  }
  FUN_00221d98(param_1, 0x3d);
  FUN_003b3848(node, bufA);
  FUN_00223ad0(param_1, (u64)bufB);
  s32 field = *(s32 *)(param_2 + 0x14);
  u64 a = FUN_003b3848(node, bufA);
  u64 b = FUN_003b3848(node, bufB);
  FUN_003b43b0(node, 9, *(u32 *)(field + 4), a, b);
  *(u32 *)(node + 0x24) = saved;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222bd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222cd8(u64 param_1, s32 *param_2)
{
  if (param_2[0] != 0) {
    FUN_003b3728(param_1, param_2);
    param_2[0] = 0;
    if (param_2[8] == 0x20) {
      s32 *ptr = *(s32 **)((u8 *)param_2 + 0x14);
      FUN_003b43f0(param_1, 0x1f, ptr[1], param_2[7] - 1);
      param_2[8] = 0;
      *(u32 *)((u8 *)param_1 + 0x24) = ptr[1] + 1;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222cd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222d58(u64 param_1, u64 param_2)
{
  u8 *entry = (u8 *)param_2;
  if (*(u32 *)(entry + 0x20) == 0) {
    return;
  }
  u8 *ptr;
  if (*(u32 *)entry == 0xC) {
    FUN_003b3248(param_1, entry, -1);
    ptr = *(u8 **)(entry + 0x14);
    FUN_003b43f0(param_1, 0x20, *(u32 *)(ptr + 4), *(u32 *)(entry + 0x1c) - 1);
  } else {
    if (*(u32 *)entry != 0) {
      FUN_003b3728(param_1, entry);
    }
    ptr = *(u8 **)(entry + 0x14);
    FUN_003b43f0(param_1, 0x1F, *(u32 *)(ptr + 4), *(u32 *)(entry + 0x1c) - 1);
  }
  *(u32 *)((u8 *)param_1 + 0x24) = *(u32 *)(ptr + 4) + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222d58);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222e08(u64 param_1, s32 param_2)
{
  FUN_00223ad0(param_1, (u64)(s64)param_2);
  FUN_002f1e98(param_1, *(u32 *)(param_2 + 0x1c), 0x3ffff, D_004AD148);
  *(u32 *)(param_2 + 0x1c) += 1;
  *(u32 *)(param_2 + 0x20) += 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e08);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222e70(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 savedOpcode = *(u32 *)(state + 4);
  u32 reg = (u32)FUN_003b43b0(node, 10, 0, 0, 0);
  u32 buf[9];
  FUN_00221ee8((u32 *)param_2, 10, reg);
  FUN_00221ee8(buf, 0, 0);
  buf[5] = (u32)param_2;
  buf[6] = 0;
  buf[7] = 0;
  buf[8] = 0;
  FUN_003b3728(*(u32 *)(state + 0x1c), param_2);
  FUN_00221d98(param_1, 0x7b);
  do {
    FUN_00221d68(state, 0x3b);
    if (*(s32 *)(state + 0x0c) == 0x7d) {
      break;
    }
    FUN_00222cd8((u64)node, (s32 *)buf);
    s32 opcode = *(s32 *)(state + 0x0c);
    if (opcode == 0x5b) {
      FUN_00222bd8(param_1, (s32)buf);
    } else if (opcode == 0x116) {
      FUN_00221ce8(state);
      if (*(s32 *)(state + 0x14) == 0x3d) {
        FUN_00222bd8(param_1, (s32)buf);
      } else {
        FUN_00222e08(param_1, (s32)buf);
      }
    } else {
      FUN_00222e08(param_1, (s32)buf);
    }
  } while (FUN_00221d68(state, 0x2c) != 0 || FUN_00221d68(state, 0x3b) != 0);
  FUN_00221de0(param_1, 0x7d, 0x7b, (s32)savedOpcode);
  FUN_00222d58((u64)node, (u64)buf);
  u64 fieldA = FUN_001a9a20(buf[7]);
  u8 *table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
  u64 *record = (u64 *)(table + reg * 8);
  *record = (*record & 0xffffffffff007fffULL) | ((fieldA & 0x1ffULL) << 15);
  u32 fieldB = (u32)FUN_001a9a58(buf[6]) + 1;
  table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
  record = (u64 *)(table + reg * 8);
  *record = (*record & 0xffffffffffff803fULL) | ((u64)(fieldB & 0x1ffU) << 6);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223080(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 count = 0;
  s32 flag = 0;
  if (*(s32 *)(state + 0xC) != 0x29) {
    do {
      s32 opcode = *(s32 *)(state + 0xC);
      if (opcode == 0x116) {
        u32 value = FUN_00221ea0(param_1);
        FUN_00222020(param_1, value, count);
        ++count;
      } else if (opcode == 0x118) {
        flag = 1;
        FUN_00221c88(state);
      } else {
        FUN_002f1f90(param_1, D_004AD160);
      }
      if (flag != 0) {
        break;
      }
    } while (FUN_00221d68(state, 0x2C) != 0);
  }
  FUN_002225e8(param_1, (u64)count, (s64)flag);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223080);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223168(u64 param_1, u64 param_2, s64 param_3, u64 param_4)
{
  u32 buf[0x178];
  FUN_00222838((s32)param_1, (s32 *)buf);
  *(u32 *)(*(u32 *)buf + 0x3C) = (u32)param_4;
  FUN_00221d98(param_1, 0x28);
  if (param_3 != 0) {
    FUN_002221c0((s32)param_1, (u64)D_004AD180);
  }
  FUN_00223080(param_1);
  FUN_00221d98(param_1, 0x29);
  FUN_00224ce0(param_1);
  FUN_00221de0(param_1, 0x106, 0x109, (s32)param_4);
  FUN_002228e0(param_1);
  FUN_00222710((s32)param_1, (s32 *)buf, param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223168);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 FUN_00223228(u64 param_1, u64 param_2)
{
  s32 count = 1;
  FUN_00223ad0(param_1, param_2);
  while (FUN_00221d68((u8 *)param_1, 0x2c) != 0) {
    ++count;
    FUN_003b3728(*(u32 *)((u8 *)param_1 + 0x1c), param_2);
    FUN_00223ad0(param_1, param_2);
  }
  return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223228);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_0022329C);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002232a0(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0x0c);
  u32 node = *(u32 *)(state + 0x1c);
  s32 savedOpcode = *(s32 *)(state + 4);
  u32 buf[8];
  if (opcode == 0x7b) {
    FUN_00222e70(param_1, (u64)buf);
  } else if (opcode == 0x28) {
    if (savedOpcode != *(s32 *)(state + 8)) {
      FUN_002f1f90(param_1, D_004AD188);
    }
    FUN_00221c88(state);
    if (*(s32 *)(state + 0x0c) == 0x29) {
      buf[0] = 0;
    } else {
      FUN_00223228(param_1, (u64)buf);
      FUN_003b3248(node, buf, -1);
    }
    FUN_00221de0(param_1, 0x29, 0x28, savedOpcode);
  } else if (opcode == 0x11f) {
    FUN_00221f00((s32)param_1, buf, *(u32 *)(state + 0x10));
    FUN_00221c88(state);
  } else {
    FUN_002f1f90(param_1, D_004AD1C0);
    return;
  }
  s32 regIndex = *(s32 *)((u8 *)param_2 + 4);
  s32 delta;
  if (buf[0] == 0x0c) {
    delta = -1;
  } else {
    s32 current;
    if (buf[0] == 0) {
      current = *(s32 *)(node + 0x24);
    } else {
      FUN_003b3728(node, buf);
      current = *(s32 *)(node + 0x24);
    }
    delta = (current - 1) - regIndex;
  }
  u64 reg = FUN_003b43b0(node, 0x19, regIndex, delta + 1, 2);
  FUN_00221ee8((u32 *)param_2, 0x0c, (u32)reg);
  FUN_003b4298(node, savedOpcode);
  *(s32 *)(node + 0x24) = regIndex + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002232a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223440(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0xC);
  if (opcode == 0x28) {
    u32 saved = *(u32 *)(state + 4);
    FUN_00221c88(state);
    FUN_00223ad0(param_1, param_2);
    FUN_00221de0(param_1, 0x29, 0x28, (s32)saved);
    FUN_003b32d0(*(u32 *)(state + 0x1c), param_2);
  } else if (opcode == 0x116) {
    FUN_002224d8((s32)param_1, param_2, 1);
  } else {
    FUN_002f1f90(param_1, D_004AD1E0);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223440);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002234f8(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 buf[8];
  FUN_00223440(param_1, param_2);
  while (true) {
    s32 opcode = *(s32 *)(state + 0xc);
    if (opcode == 0x3a) {
      FUN_00221c88(state);
      FUN_00221f40(param_1, (u64)buf);
      FUN_003b3a10(node, param_2, (u64)buf);
      FUN_002232a0(param_1, param_2);
    } else if (opcode == 0x28 || opcode == 0x7b || opcode == 0x11f) {
      FUN_003b3728(node, param_2);
      FUN_002232a0(param_1, param_2);
    } else if (opcode == 0x2e) {
      FUN_00222b18(param_1, param_2);
    } else if (opcode == 0x5b) {
      FUN_003b3788(node, param_2);
      FUN_00222b80(param_1, (u64)buf);
      FUN_003b3e08(node, param_2, (u64)buf);
    } else {
      return;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002234f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223660(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x7b) {
    FUN_00222e70(param_1, param_2);
    return;
  }
  if (opcode == 0x109) {
    FUN_00221c88(state);
    FUN_00223168(param_1, param_2, 0, *(u32 *)(state + 4));
    return;
  }
  if (opcode == 0x11f) {
    FUN_00221f00((s32)param_1, (u32 *)param_2, *(u32 *)(state + 0x10));
  } else {
    u32 kind;
    u32 value = 0;
    if (opcode == 0x10d) {
      kind = 1;
    } else if (opcode == 0x107) {
      kind = 3;
    } else if (opcode == 0x113) {
      kind = 2;
    } else if (opcode == 0x11e) {
      kind = 4;
      value = (u32)FUN_003b31e0(*(f32 *)(state + 0x10), *(u32 *)(state + 0x1c));
    } else {
      FUN_002234f8(param_1, param_2);
      return;
    }
    FUN_00221ee8((u32 *)param_2, kind, value);
  }
  FUN_00221c88(state);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223660);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
u32 FUN_002237b8(s32 param_1)
{
  switch (param_1) {
    case 0x2D:
      return 0;
    case 0x10E:
      return 1;
    default:
      return 2;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_002237e8(s32 param_1)
{
  switch (param_1) {
    case 0x101: return 0xc;
    case 0x2f: return 3;
    case 0x2b: return 0;
    case 0x2a: return 2;
    case 0x2d: return 1;
    case 0x3e: return 0xa;
    case 0x3c: return 8;
    case 0x5e: return 4;
    case 0x11a: return 0xb;
    case 0x117: return 5;
    case 0x10f: return 0xd;
    case 0x119: return 7;
    case 0x11b: return 9;
    case 0x11c: return 6;
    case 0x11d: return 6;
    default: return 0xe;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_00223950(u64 param_1, u64 param_2, s64 param_3)
{
  u8 *state = (u8 *)param_1;
  u8 *table = (u8 *)D_004AD300;
  u32 buf[8];
  s32 count = *(s32 *)(state + 0x30) + 1;
  *(s32 *)(state + 0x30) = count;
  if (count >= 0xc9) {
    FUN_002f1f90(param_1, D_004AD1F8);
  }
  u32 kind = FUN_002237b8(*(s32 *)(state + 0xc));
  if (kind == 2) {
    FUN_00223660(param_1, param_2);
  } else {
    FUN_00221c88(state);
    FUN_00223950(param_1, param_2, 8);
    FUN_003b3e40(*(u32 *)(state + 0x1c), kind, param_2);
  }
  s64 result = (s64)FUN_002237e8(*(s32 *)(state + 0xc));
  if (result != 0xe) {
    u32 limit = table[result * 2];
    while (param_3 < (s64)limit) {
      FUN_00221c88(state);
      FUN_003b3f08(*(u32 *)(state + 0x1c), (u64)result, param_2);
      s64 next = FUN_00223950(param_1, (u64)buf, (s64)table[result * 2 + 1]);
      FUN_003b4058(*(u32 *)(state + 0x1c), (u64)result, param_2, (u64)buf);
      result = next;
      if (result == 0xe) {
        break;
      }
      limit = table[result * 2];
    }
  }
  *(s32 *)(state + 0x30) = *(s32 *)(state + 0x30) - 1;
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223950);
#endif
void FUN_00223ad0(u64 param_1, u64 param_2)
{
  FUN_00223950(param_1, param_2, -1);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00223af0(s32 param_1)
{
  if (param_1 == 0x114 || param_1 == 0x120) {
    return 1;
  }
  return (u32)(param_1 >= 0x104 && param_1 < 0x107);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223af0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223b40(u64 param_1)
{
  u32 buf[8];
  s32 node = *(s32 *)((u8 *)param_1 + 0x1C);
  FUN_00222670(node, buf, 0);
  FUN_00224ce0(param_1);
  FUN_00222698(node);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b40);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223b90(s32 param_1, u32 *param_2, s32 param_3)
{
  u8 *p = *(u8 **)(param_1 + 0x1C);
  u32 newValue = *(u32 *)(p + 0x24);
  bool found = false;
  while (param_2 != NULL) {
    if (param_2[1] == 8) {
      if (param_2[2] == *(u32 *)(param_3 + 4)) {
        param_2[2] = newValue;
        found = true;
      }
      if (param_2[3] == *(u32 *)(param_3 + 4)) {
        param_2[3] = newValue;
        found = true;
      }
    }
    param_2 = (u32 *)*param_2;
  }
  if (found) {
    FUN_003b43b0((s32)p, 0, *(u32 *)(p + 0x24), *(u32 *)(param_3 + 4), 0);
    FUN_003b3008(p, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223c38(u64 param_1, u64 param_2, s64 param_3)
{
  u8 *state = (u8 *)param_1;
  s32 *nodeInfo = (s32 *)param_2;
  if ((u32)(nodeInfo[1] - 5) > 3) {
    FUN_002f1f90(param_1, D_004AD210);
  }
  if (FUN_00221d68(state, 0x2c) != 0) {
    u32 combined[9];
    combined[0] = (u32)param_2;
    FUN_002234f8(param_1, (u64)&combined[1]);
    if (combined[1] == 5) {
      FUN_00223b90((s32)param_1, (u32 *)param_2, (s32)&combined[1]);
    }
    FUN_00223c38(param_1, (u64)combined, param_3 + 1);
  } else {
    u32 buf[8];
    FUN_00221d98(param_1, 0x3d);
    s64 count = FUN_00223228(param_1, (u64)buf);
    if (count == param_3) {
      FUN_003b3248(*(u32 *)(state + 0x1c), buf, 1);
      FUN_003b38f0(*(u32 *)(state + 0x1c), param_2 + 4, (u64)buf);
      return;
    }
    FUN_00222538((s32)param_1, (s32)param_3, (s32)count, (u64)buf);
    if (param_3 < count) {
      u32 node = *(u32 *)(state + 0x1c);
      *(u32 *)(node + 0x24) = *(u32 *)(node + 0x24) - (u32)(count - param_3);
    }
  }
  u32 node = *(u32 *)(state + 0x1c);
  u32 tailBuf[8];
  FUN_00221ee8(tailBuf, 0xb, *(u32 *)(node + 0x24) - 1);
  FUN_003b38f0(node, param_2 + 4, (u64)tailBuf);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223c38);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223da0(s32 param_1, u64 param_2)
{
  s32 *p = (s32 *)param_2;
  FUN_00223ad0(param_1, param_2);
  if (p[0] == 1) {
    p[0] = 3;
  }
  FUN_003b3bc8(*(s32 *)(param_1 + 0x1c), param_2);
  FUN_003b2ed0(*(s32 *)(param_1 + 0x1c), p[3]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223da0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223e00(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  FUN_00221c88(state);
  u32 savedIndex = (u32)FUN_003b2a20(node);
  u32 currentIndex = (u32)FUN_003b2b50(node);
  u32 nodeBuf[8];
  FUN_00223ad0(param_1, (u64)nodeBuf);
  if (nodeBuf[0] == 4) {
    nodeBuf[0] = 2;
  }
  u32 savedOpcode = *(u32 *)(state + 4);
  FUN_003b3c80(node, nodeBuf);
  FUN_003b2f10(node, &nodeBuf[4], *(u32 *)(node + 0x20));
  *(s32 *)(node + 0x20) = -1;
  s32 moved = *(s32 *)(node + 0x18) - (s32)currentIndex;
  if (moved > 100) {
    FUN_002f1f90(param_1, D_004AD220);
  }
  u64 savedEntries[106];
  if (moved > 0) {
    u8 *table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
    for (s32 i = 0; i < moved; ++i) {
      savedEntries[i] = *(u64 *)(table + (currentIndex + i) * 8);
    }
  }
  *(s32 *)(node + 0x18) = (s32)currentIndex;
  u32 restoreBuf[8];
  FUN_00222670((s32)node, restoreBuf, 1);
  FUN_00221d98(param_1, 0x103);
  u32 newIndex = (u32)FUN_003b2b50(node);
  FUN_00223b40(param_1);
  FUN_003b2ed0(node, savedIndex);
  s32 adjustment = *(s32 *)(node + 0x18) - (s32)currentIndex;
  if ((s32)nodeBuf[3] != -1) {
    nodeBuf[3] += adjustment;
  }
  if ((s32)nodeBuf[4] != -1) {
    nodeBuf[4] += adjustment;
  }
  for (s32 i = 0; i < moved; ++i) {
    FUN_003b42b8(node, savedEntries[i], savedOpcode);
  }
  FUN_00221de0(param_1, 0x106, 0x115, (s32)param_2);
  FUN_00222698((u64)node);
  FUN_003b2e90(node, nodeBuf[3], newIndex);
  FUN_003b2ed0(node, nodeBuf[4]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223e00);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224010(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *p = *(u8 **)(state + 0x1C);
  u64 saved = FUN_003b2b50(p);
  u32 nodeBuf[8];
  u32 outBuf[8];
  FUN_00222670((s32)p, nodeBuf, 1);
  FUN_00221c88(state);
  FUN_00223b40(param_1);
  FUN_00221de0(param_1, 0x114, 0x110, (s32)param_2);
  FUN_00223da0((s32)param_1, (u64)outBuf);
  FUN_003b2e90(p, *(u32 *)((u8 *)outBuf + 0x10), saved);
  FUN_00222698((u64)p);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224010);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u32 FUN_002240b8(u8 * param_1)
{
  u32 buf[8];
  FUN_00223ad0((u64)param_1, (u64)buf);
  FUN_003b3728(*(u32 *)(param_1 + 0x1C), buf);
  return buf[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002240f8(u64 param_1, u64 param_2, u64 param_3, u64 param_4, s64 param_5)
{
  u8 *node = *(u8 **)((u8 *)param_1 + 0x1c);
  u32 buf[8];
  FUN_002220a0((s32)param_1, (s32)param_4);
  FUN_00221d98(param_1, 0x103);
  FUN_00222670((s32)node, buf, 1);
  u64 saved = FUN_003b2b50(node);
  FUN_00223b40(param_1);
  FUN_003b2ed0(node, (u32)(saved - 1));
  u64 result;
  if (param_5 == 0) {
    result = FUN_003b43b0(node, 0x1d, param_2, 0, (s32)param_4 - 3);
  } else {
    result = FUN_003b43f0(node, 0x1c, param_2, 0x1fffe);
  }
  FUN_003b4298(node, param_3);
  if (param_5 == 0) {
    result = FUN_003b2a20(node);
  }
  FUN_003b2e90(node, result, saved);
  FUN_00222698((u64)node);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224220(u64 param_1, u64 param_2, u64 param_3)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  FUN_00222020(param_1, param_2, 0);
  FUN_00222160(param_1, (u64)D_004AD240, 1);
  FUN_00222160(param_1, (u64)D_004AD250, 2);
  FUN_00221d98(param_1, 0x3d);
  FUN_002240b8(state);
  FUN_00221d98(param_1, 0x2c);
  FUN_002240b8(state);
  u32 value;
  if (FUN_00221d68(state, 0x2c) == 0) {
    u64 computed = FUN_003b31e0(1.0f, node);
    FUN_003b43f0(node, 1, *(u32 *)(node + 0x24), computed);
    FUN_003b3008(node, 1);
    value = *(u32 *)(node + 0x24);
  } else {
    FUN_002240b8(state);
    value = *(u32 *)(node + 0x24);
  }
  FUN_003b43b0(node, 0xd, value - 3, value - 3, value - 1);
  FUN_003b2a20(node);
  FUN_002240f8(param_1, (u64)saved, param_3, 3, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224220);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224350(u64 param_1, u64 param_2)
{
  u8 *node = *(u8 **)((u8 *)param_1 + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  u32 buf[8];
  FUN_00222160(param_1, (u64)D_004AD260, 0);
  FUN_00222160(param_1, (u64)D_004AD270, 1);
  FUN_00222020(param_1, param_2, 2);
  s32 count = 3;
  while (FUN_00221d68((u8 *)param_1, 0x2c) != 0) {
    u64 value = FUN_00221ea0(param_1);
    FUN_00222020(param_1, value, count);
    ++count;
  }
  FUN_00221d98(param_1, 0x10b);
  u32 savedState = *(u32 *)((u8 *)param_1 + 4);
  s32 extra = (s32)FUN_00223228(param_1, (u64)buf);
  FUN_00222538((s32)param_1, count, extra, (u64)buf);
  FUN_003b2fa0(node, 3);
  FUN_003b43f0(node, 0x1e, saved, 0x1fffe);
  FUN_002240f8(param_1, saved, savedState, count, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224350);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224474);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224478(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 buf[8];
  FUN_00222670((s32)node, buf, 0);
  FUN_00221c88(state);
  u64 value = FUN_00221ea0(param_1);
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x3d) {
    FUN_00224220(param_1, value, param_2);
  } else if (opcode == 0x2c || opcode == 0x10b) {
    FUN_00224350(param_1, value);
  } else {
    FUN_002f1f90(param_1, D_004AD280);
  }
  FUN_00221de0(param_1, 0x106, 0x108, (s32)param_2);
  FUN_00222698(node);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224478);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224560(u64 param_1, u64 param_2)
{
  FUN_00221c88((u8 *)param_1);
  FUN_00223da0((s32)param_1, param_2);
  FUN_00221d98(param_1, 0x112);
  FUN_00223b40(param_1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224560);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002245b0(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 buf[8];
  s32 result = -1;
  FUN_00224560(param_1, (u64)buf);
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x105) {
    do {
      u64 count = FUN_003b2a20(node);
      FUN_003b2f10(node, &result, count);
      FUN_003b2ed0(node, buf[4]);
      FUN_00224560(param_1, (u64)buf);
    } while (*(s32 *)(state + 0xc) == 0x105);
    opcode = *(s32 *)(state + 0xc);
  }
  if (opcode == 0x104) {
    u64 count = FUN_003b2a20(node);
    FUN_003b2f10(node, &result, count);
    FUN_003b2ed0(node, buf[4]);
    FUN_00221c88(state);
    FUN_00223b40(param_1);
  } else {
    FUN_003b2f10(node, &result, buf[4]);
  }
  FUN_003b2ed0(node, (u32)result);
  FUN_00221de0(param_1, 0x106, 0x10a, (s32)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002245b0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002246d8(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 *node = *(s32 **)(state + 0x1c);
  u32 value = FUN_00221ea0(param_1);
  FUN_00222020(param_1, value, 0);
  u32 buf0[8];
  u32 buf1[8];
  FUN_00221ee8(buf0, 5, *(u32 *)((u8 *)node + 0x24));
  FUN_003b3008(node, 1);
  FUN_002220a0((s32)param_1, 1);
  FUN_00223168(param_1, (u64)buf1, 0, (u64)*(u32 *)(state + 4));
  FUN_003b38f0(node, buf0, buf1);
  s32 index = *(s32 *)((u8 *)node + 0x34) - 1;
  u32 tableOffset = *(u32 *)((u8 *)node + index * 4 + 0x2B8);
  u8 *entries = (u8 *)*(u32 *)(*(u32 *)node + 0x18);
  *(u32 *)(entries + tableOffset * 0xC + 4) = *(u32 *)((u8 *)node + 0x18);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002246d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002247a0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 count = 0;
  do {
    u32 value = FUN_00221ea0(param_1);
    FUN_00222020(param_1, (u64)value, count);
    ++count;
  } while (FUN_00221d68(state, 0x2C) != 0);
  u32 buf[8];
  s32 extra = 0;
  if (FUN_00221d68(state, 0x3D) != 0) {
    extra = FUN_00223228(param_1, (u64)buf);
  } else {
    buf[0] = 0;
    extra = 0;
  }
  FUN_00222538((s32)param_1, count, extra, (u64)buf);
  FUN_002220a0((s32)param_1, count);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002247a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u8 FUN_00224840(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  FUN_002224d8((s32)param_1, param_2, 1);
  if (*(s32 *)(state + 0xC) == 0x2E) {
    do {
      FUN_00222b18(param_1, param_2);
    } while (*(s32 *)(state + 0xC) == 0x2E);
  }
  if (*(s32 *)(state + 0xC) == 0x3A) {
    FUN_00222b18(param_1, param_2);
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224840);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002248d8(u64 param_1, u64 param_2)
{
  u32 buf0[8];
  u32 buf1[8];
  FUN_00221c88((u8 *)param_1);
  u8 result = FUN_00224840(param_1, (u64)buf0);
  FUN_00223168(param_1, (u64)buf1, (s64)result, param_2);
  FUN_003b38f0(*(u32 *)((u8 *)param_1 + 0x1c), buf0, buf1);
  FUN_003b4298(*(u32 *)((u8 *)param_1 + 0x1c), param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002248d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224950(u64 param_1)
{
  s32 buf[8];
  u32 node = *(u32 *)((u8 *)param_1 + 0x1c);
  FUN_002234f8(param_1, (u64)buf);
  if (buf[0] == 0xc) {
    FUN_003b3248(node, buf, 0);
  } else {
    s32 tmp = 0;
    FUN_00223c38(param_1, (u64)&tmp, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224950);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002249c8(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u32 *node = *(u32 **)(state + 0x1c);
  FUN_00221c88(state);
  s32 action;
  s32 index;
  if (FUN_00223af0(*(s32 *)(state + 0xc)) != 0 || *(s32 *)(state + 0xc) == 0x3b) {
    action = 0;
    index = 0;
  } else {
    u32 buf[8];
    action = (s32)FUN_00223228(param_1, (u64)buf);
    if (*(u32 *)buf == 0xc) {
      FUN_003b3248(node, buf, 0xffffffffffffffff);
      if (action == 1) {
        u64 *slot = (u64 *)(*(s32 *)(*node + 0xc) + buf[1] * 8);
        *slot = (*slot & 0xffffffffffffffc0ULL) | 0x1a;
      }
      index = (s32)node[0xd];
      action = -1;
    } else if (action == 1) {
      index = (s32)FUN_003b3788(node, buf);
    } else {
      FUN_003b3728(node, buf);
      index = (s32)node[0xd];
    }
  }
  FUN_003b43b0(node, 0x1b, index, action + 1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002249c8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224ad0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 *node = *(s32 **)(state + 0x1c);
  u8 *p = *(u8 **)((u8 *)node + 0x14);
  u32 flags = 0;
  FUN_00221c88(state);
  while (p != NULL && *(u32 *)(p + 0x10) == 0) {
    flags |= *(u32 *)(p + 0xC);
    p = *(u8 **)p;
  }
  if (p == NULL) {
    FUN_002f1f90(param_1, D_004AD298);
  }
  if (flags != 0) {
    FUN_003b43b0(node, 0x21, *(u32 *)(p + 8), 0, 0);
  }
  u32 count = FUN_003b2a20(node);
  FUN_003b2f10(node, p + 4, count);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ad0);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224B88);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00224b90(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u32 value = *(u32 *)(state + 4);
  switch (*(u32 *)(state + 0xc)) {
    case 0x102:
      FUN_00224ad0(param_1);
      return 1;
    case 0x103:
      FUN_00221c88(state);
      FUN_00223b40(param_1);
      FUN_00221de0(param_1, 0x106, 0x103, value);
      return 0;
    case 0x108:
      FUN_00224478(param_1, (u64)value);
      return 0;
    case 0x109:
      FUN_002248d8(param_1, (u64)value);
      return 0;
    case 0x10a:
      FUN_002245b0(param_1, (u64)value);
      return 0;
    case 0x10c:
      FUN_00221c88(state);
      if (FUN_00221d68(state, 0x109) != 0) {
        FUN_002246d8(param_1);
      } else {
        FUN_002247a0(param_1);
      }
      return 0;
    case 0x110:
      FUN_00224010(param_1, (u64)value);
      return 0;
    case 0x111:
      FUN_002249c8(param_1);
      return 1;
    case 0x115:
      FUN_00223e00(param_1, (u64)value);
      return 0;
    default:
      FUN_00224950(param_1);
      return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224ce0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 result = 0;
  s32 count = *(s32 *)(state + 0x30) + 1;
  *(s32 *)(state + 0x30) = count;
  if (count >= 201) {
    FUN_002f1f90(param_1, D_004AD1F8);
  }
  while (true) {
    if (result != 0) {
      break;
    }
    if (FUN_00223af0(*(s32 *)(state + 0xC)) != 0) {
      break;
    }
    result = (s32)FUN_00224b90(param_1);
    FUN_00221d68(state, 0x3B);
    u8 *p = *(u8 **)(state + 0x1C);
    *(u32 *)(p + 0x24) = *(u32 *)(p + 0x34);
  }
  *(s32 *)(state + 0x30) = *(s32 *)(state + 0x30) - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ce0);
#endif
void FUN_00224d80(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0xc) = param_2;
  return;
}
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224D88);
__asm__(".balign 8\n");
#ifdef NON_MATCHING
s32 FUN_00224d90(s32 param_1, u64 param_2)
{
  s64 lVar1;
  s32 iVar2;
  s32 iVar3;
  s32 iVar4;
  
  iVar4 = 0;
  iVar2 = *(s32 *)(param_1 + 0xc);
  if (0 < *(s32 *)(iVar2 + 0x10148)) {
    iVar3 = 0;
    do {
      lVar1 = FUN_00461b00(*(s32 *)(iVar2 + 0x10140) + iVar3,param_2);
      if (lVar1 == 0) {
        return *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + iVar3;
      }
      iVar2 = *(s32 *)(param_1 + 0xc);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x30;
    } while (iVar4 < *(s32 *)(iVar2 + 0x10148));
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224d90);
#endif
#ifdef NON_MATCHING
s32 FUN_00224e48(s32 param_1, u64 param_2)
{
  s32 iVar1;
  s64 lVar2;
  
  lVar2 = FUN_00224d90(param_1, param_2);
  if (lVar2 == 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = ((s32)lVar2 - *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140)) * -0x55555555 >> 4;
  }
  return iVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224e48);
#endif
s32 FUN_00224ea0(s32 param_1, u64 param_2, s32 param_3)
{
  s64 lVar1;
  s32 iVar2;
  s32 iVar3;
  
  iVar3 = 0;
  iVar2 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1013c) + *(s32 *)(param_3 + 0x1c) * 0x28;
  if (0 < *(s32 *)(param_3 + 0x20)) {
    do {
      lVar1 = FUN_00461b00(iVar2 + 4,param_2);
      if (lVar1 == 0) {
        return iVar2;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x28;
    } while (iVar3 < *(s32 *)(param_3 + 0x20));
  }
  return 0;
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224F40);
s32 FUN_00224f48(s32 param_1, s32 param_2)
{
  return *(s32 *)(param_1 + 0xc) + param_2 * 0x34;
}
u64 FUN_00224f60(s32 param_1, s32 param_2, u64 param_3)
{
  return FUN_001cfa90(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
u64 FUN_00224f98(s32 param_1, s32 param_2, u64 param_3)
{
  return FUN_001cf9d0(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_00224fd0(u64 param_1, s32 param_2, u64 param_3, u64 param_4)
{
  s32 *piVar1;
  s32 *piVar2;
  s32 iVar3;
  u64 uVar4;
  s32 *piVar5;
  
  uVar4 = FUN_00224f60(param_1,param_3,param_4);
  piVar5 = (s32 *)uVar4;
  piVar1 = *(s32 **)(param_2 + 0x18);
  if ((piVar5[2] & 0x20U) == 0) {
    FUN_0018ec98(0,uVar4);
  }
  else {
    for (piVar2 = (s32 *)*piVar1; piVar2 != (s32 *)0x0; piVar2 = (s32 *)*piVar2) {
      if ((piVar2[2] & 0x20U) != 0) {
        if (piVar2 != (s32 *)0x0) {
          FUN_0018ec48(uVar4);
          piVar5[2] = piVar5[2] | 1;
          goto LAB_00225064;
        }
        break;
      }
    }
    FUN_0018ec98(0,uVar4);
  }
LAB_00225064:
  piVar5[0x10] = 1;
  if (*piVar1 != 0) {
    *(s32 **)(*piVar1 + 4) = piVar5;
  }
  iVar3 = *piVar1;
  piVar5[1] = (s32)piVar1;
  *piVar5 = iVar3;
  *piVar1 = (s32)piVar5;
  return uVar4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224fd0);
#endif
#ifdef NON_MATCHING
u64 FUN_002250a0(u64 param_1, s32 param_2, s64 param_3, u64 param_4, u64 param_5)
{
  s32 *piVar1;
  s32 iVar2;
  u64 uVar3;
  s32 *piVar4;
  
  uVar3 = FUN_00224f60(param_1,param_4,param_5);
  piVar4 = (s32 *)uVar3;
  piVar1 = *(s32 **)(param_2 + 0x18);
  if (((piVar4[2] & 0x20U) == 0) || (param_3 == 0)) {
    FUN_0018ec98(0,uVar3);
  }
  else {
    FUN_0018ec48(uVar3,param_3);
    piVar4[2] = piVar4[2] | 1;
  }
  if (*piVar1 != 0) {
    *(s32 **)(*piVar1 + 4) = piVar4;
  }
  iVar2 = *piVar1;
  piVar4[1] = (s32)piVar1;
  *piVar4 = iVar2;
  *piVar1 = (s32)piVar4;
  piVar4[0x10] = 1;
  return uVar3;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002250a0);
#endif
#ifdef NON_MATCHING
u64 FUN_00225148(f32 param_1, u64 param_2, s32 param_3, u64 param_4, s16 param_5)
{
  s16 sVar1;
  u32 *puVar2;
  u32 uVar3;
  bool bVar4;
  bool bVar5;
  s32 iVar6;
  u32 uVar7;
  u32 *puVar8;
  u32 *puVar9;
  u32 *puVar10;
  f32 fVar11;
  
  puVar8 = (u32 *)0x0;
  bVar5 = false;
  puVar10 = (u32 *)0x0;
  puVar2 = *(u32 **)(param_3 + 0x18);
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  uVar3 = *(u32 *)(iVar6 + 8);
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  bVar4 = (*(u32 *)(iVar6 + 8) & 0x10) != 0;
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  if ((*(u32 *)(iVar6 + 8) & 0x100000) == 0) {
    puVar2 = (u32 *)*puVar2;
    while (puVar2 != (u32 *)0x0) {
      if ((uVar3 & 0x20) == 0) {
        sVar1 = *(s16 *)(puVar2 + 0xc);
      }
      else {
        if ((puVar2[2] & 0x20) != 0) {
          puVar10 = puVar2;
        }
        sVar1 = *(s16 *)(puVar2 + 0xc);
      }
      puVar9 = puVar2;
      if (sVar1 == param_5) {
LAB_002252a0:
        puVar2 = (u32 *)*puVar2;
        puVar8 = puVar9;
      }
      else if ((puVar2[2] & 0x100000) == 0) {
        if (((puVar2[2] & 0x10) != 0) == bVar4) {
          if (0.0f < *(f32*)&puVar2[4]) {
            fVar11 = -param_1 * *(f32*)&puVar2[4];
            if (fVar11 < *(f32*)&puVar2[9]) {
              *(f32*)&puVar2[9] = fVar11;
              goto LAB_00225290;
            }
            if (!bVar4) {
              *(f32*)&puVar2[9] = fVar11;
              goto LAB_00225290;
            }
            uVar7 = puVar2[2];
          }
          else {
            puVar2[9] = 0xbf800000;
LAB_00225290:
            uVar7 = puVar2[2];
          }
          bVar5 = true;
          puVar2[2] = uVar7 | 4;
          puVar9 = puVar8;
          goto LAB_002252a0;
        }
        puVar2 = (u32 *)*puVar2;
      }
      else {
        puVar2 = (u32 *)*puVar2;
      }
    }
  }
  if (puVar8 == (u32 *)0x0) {
    puVar8 = (u32 *)FUN_002250a0(param_2,param_3,(s64)puVar10,param_4,param_5);
    if (bVar5) {
      *(f32*)&puVar8[9] = param_1;
    }
    else {
      if (!bVar4) {
        puVar8[4] = 0x3f800000;
        return (u64)puVar8;
      }
      *(f32*)&puVar8[9] = param_1;
    }
    *(f32*)&puVar8[4] = 0;
  }
  else {
    *(f32*)&puVar8[9] = (1.0f - *(f32*)&puVar8[4]) * param_1;
    if (((puVar8[2] & 1) == 0) && ((f32)puVar8[10] == *(f32 *)(puVar8[8] + 0x20))) {
      FUN_0018ec98(0,puVar8);
    }
  }
  return (u64)puVar8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225148);
#endif
#ifdef NON_MATCHING
void FUN_00225378(u64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  u64 uVar3;
  s32 iVar4;
  u32 uVar5;
  s32 iVar6;
  u32 uVar7;
  
  iVar6 = (s32)param_1;
  iVar1 = *(s32 *)(iVar6 + 0xc);
  uVar7 = 0;
  if (*(s32 *)(iVar1 + 0x10130) != 0) {
    do {
      *(u32 *)(uVar7 * 0x14 + *(s32 *)(iVar1 + 0x1014c) + 0x10) = uVar7;
      lVar2 = FUN_00224d90(param_1,*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x18);
      if (lVar2 == 0) {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else if (*(s32 *)((s32)lVar2 + 0x14) == 0) {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else if (*(s32 *)(uVar7 * 0x14 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c)) == 0) {
        if (D_004CD10C < 9) {
          iVar1 = 0;
        }
        else {
          iVar1 = *(s32 *)(D_00486518 + 0x20);
        }
        uVar5 = 0;
        (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x24) + 0x1c))(iVar1);
        uVar3 = (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x24) + 0x14))(iVar1);
        FUN_00178648(uVar3);
        iVar1 = uVar7 * 0x14;
        *(u32 *)(iVar1 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 0xc) =
             *(u32 *)(*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x2c);
        iVar4 = *(s32 *)(iVar6 + 0xc) + uVar7 * 0x34;
        FUN_001cf610(*(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + iVar1,iVar4 + 0x18,uVar3,
                     *(u32 *)(iVar4 + 0x30));
        if (*(s32 *)(iVar1 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 8) != 0) {
          iVar1 = *(s32 *)(iVar6 + 0xc);
          while( true ) {
            iVar1 = FUN_001cf9d0(*(s32 *)(iVar1 + 0x1014c) + uVar7 * 0x14,
                                 *(u32 *)
                                  ((*(s32 *)(iVar1 + uVar7 * 0x34 + 0x2c) + uVar5) * 0x38 + iVar1 +
                                  0x28a0));
            iVar4 = *(s32 *)(*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x2c) + uVar5;
            uVar5 = uVar5 + 1;
            *(u32 *)(iVar1 + 8) =
                 *(u32 *)(iVar1 + 8) | *(u32 *)(iVar4 * 0x38 + *(s32 *)(iVar6 + 0xc) + 0x28d4);
            if (*(u32 *)(uVar7 * 0x14 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 8) <= uVar5)
            break;
            iVar1 = *(s32 *)(iVar6 + 0xc);
          }
        }
        lVar2 = FUN_0019b320(uVar3);
        if (lVar2 != 0) {
          FUN_002c01f8(uVar3,0x3c2d30,0);
        }
        FUN_002c0178(uVar3);
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < *(u32 *)(iVar1 + 0x10130));
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225378);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225600);
#endif
#ifdef NON_MATCHING
void FUN_00225610(u64 param_1, s64 param_2)
{
  s16 sVar1;
  s32 *piVar2;
  s32 iVar3;
  s32 *piVar4;
  s64 lVar5;
  s32 *piVar6;
  u32 uVar7;
  s32 iVar8;
  s32 iVar9;
  s32 iVar10;
  s16 sVar11;
  
  iVar10 = (s32)param_1;
  iVar9 = *(s32 *)(*(s32 *)(iVar10 + 0xc) + 0x10140) + (s32)param_2 * 0x30;
  lVar5 = FUN_00224e48(param_1,0x4ad368);
  sVar11 = -1;
  if (param_2 == lVar5) {
    sVar11 = 3;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad370);
  if (param_2 == lVar5) {
    sVar11 = 5;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad378);
  if (param_2 == lVar5) {
    sVar11 = 4;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad380);
  piVar2 = D_00487A94;
  if (param_2 == lVar5) {
    sVar11 = 6;
  }
  iVar8 = 0;
  if (0 < ((s32*)D_00487A94)[2]) {
    do {
      iVar3 = 0;
      if (((-1 < iVar8) && (iVar3 = 0, iVar8 < piVar2[2])) &&
         (iVar3 = 0, (*(u8 *)(piVar2[1] + iVar8) & 0x80) == 0)) {
        iVar3 = *piVar2 + iVar8 * 0xd20;
      }
      iVar8 = iVar8 + 1;
      if (iVar3 == 0) {
LAB_0022576c:
        iVar3 = piVar2[2];
      }
      else if (*(s32 *)(iVar3 + 0x50) == 0) {
        iVar3 = piVar2[2];
      }
      else {
        piVar4 = (s32 *)FUN_001566e0();
        if (piVar4 != (s32 *)0x0) {
          sVar1 = *(s16 *)((s32)piVar4 + 0x32);
          while( true ) {
            piVar6 = (s32 *)0x0;
            if (sVar1 == sVar11) {
              piVar6 = piVar4;
            }
            piVar4 = (s32 *)*piVar4;
            if (piVar6 != (s32 *)0x0) {
              FUN_0018ed00();
            }
            if (piVar4 == (s32 *)0x0) break;
            sVar1 = *(s16 *)((s32)piVar4 + 0x32);
          }
          goto LAB_0022576c;
        }
        iVar3 = piVar2[2];
      }
    } while (iVar8 < iVar3);
  }
  iVar8 = *(s32 *)(iVar10 + 0xc);
  uVar7 = 0;
  if (*(s32 *)(iVar8 + 0x10130) != 0) {
    iVar3 = 0;
    do {
      if (*(s32 *)(iVar3 + *(s32 *)(iVar8 + 0x1014c)) == iVar9) {
        FUN_001cf848();
        iVar8 = *(s32 *)(iVar10 + 0xc);
      }
      else {
        iVar8 = *(s32 *)(iVar10 + 0xc);
      }
      uVar7 = uVar7 + 1;
      iVar3 = iVar3 + 0x14;
    } while (uVar7 < *(u32 *)(iVar8 + 0x10130));
  }
  uVar7 = 0;
  if (*(s32 *)(iVar9 + 0x24) != 0) {
    if (*(s32 *)(iVar9 + 0x20) != 0) {
      iVar8 = *(s32 *)(iVar9 + 0x1c);
      while( true ) {
        iVar8 = iVar8 + uVar7;
        uVar7 = uVar7 + 1;
        FUN_002e5f50(*(s32 *)(*(s32 *)(iVar10 + 0xc) + 0x1013c) + iVar8 * 0x28,4);
        if (*(u32 *)(iVar9 + 0x20) <= uVar7) break;
        iVar8 = *(s32 *)(iVar9 + 0x1c);
      }
    }
    FUN_002e5f50(iVar9 + 0x24,4);
    FUN_002bc9f8(0x51f420,*(u32 *)(iVar9 + 0x24));
  }
  *(u16 *)(iVar9 + 0x18) = 0;
  *(u32 *)(iVar9 + 0x24) = 0;
  *(u32 *)(iVar9 + 0x14) = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225610);
#endif
void FUN_00225888(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + 1;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002258b8(s32 param_1, u64 param_2)
{
  s16 sVar1;
  s32 iVar2;
  
  iVar2 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + (s32)param_2 * 0x30;
  sVar1 = *(s16 *)(iVar2 + 0x18);
  *(s16 *)(iVar2 + 0x18) = sVar1 + -1;
  if (sVar1 == 1) {
    FUN_003cbc88(param_2);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002258b8);
#endif
void FUN_00225910(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + -1;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u16 FUN_00225940(s32 param_1, s32 param_2)
{
  return *(u16 *)(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30 + 0x18);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225940);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225968);
#endif
#ifdef NON_MATCHING
u32 FUN_00225978(u64 param_1, s32 param_2, s16 param_3)
{
  s16 sVar1;
  s32 *piVar2;
  
  piVar2 = *(s32 **)(param_2 + 0x18);
  if (piVar2 != (s32 *)0x0) {
    sVar1 = (s16)piVar2[0xc];
    while( true ) {
      if (sVar1 == param_3) {
        return 1;
      }
      piVar2 = (s32 *)*piVar2;
      if (piVar2 == (s32 *)0x0) break;
      sVar1 = *(s16 *)(piVar2 + 0xc);
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225978);
#endif
#ifdef NON_MATCHING
void FUN_002259a8(u64 param_1, s32 param_2, s32 * param_3, u32 param_4)
{
  u64 *puVar1;
  u64 *puVar2;
  s32 iVar3;
  u64 uVar4;
  u64 uVar5;
  u64 uVar6;
  u32 uVar7;
  s32 iVar8;
  
  uVar7 = 0;
  iVar8 = *(s32 *)(*(s32 *)((s32)param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  if (*(s32 *)(iVar8 + 0x20) != 0) {
    iVar3 = *(s32 *)(iVar8 + 0x1c);
    while( true ) {
      iVar3 = iVar3 + uVar7;
      puVar1 = (u64 *)*param_3;
      uVar7 = uVar7 + 1;
      param_3 = param_3 + 1;
      puVar2 = (u64 *)(*(s32 *)(*(s32 *)((s32)param_1 + 0xc) + 0x1013c) + iVar3 * 0x28);
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      uVar6 = puVar1[3];
      *puVar2 = *puVar1;
      puVar2[1] = uVar4;
      puVar2[2] = uVar5;
      puVar2[3] = uVar6;
      puVar2[4] = puVar1[4];
      FUN_002e5e88(puVar2,4,1);
      if (*(u32 *)(iVar8 + 0x20) <= uVar7) break;
      iVar3 = *(s32 *)(iVar8 + 0x1c);
    }
  }
  FUN_00225378(param_1);
  *(u32 *)(iVar8 + 0x24) = param_4;
  *(u32 *)(iVar8 + 0x14) = 1;
  FUN_002e5e88(iVar8 + 0x24,4,1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002259a8);
#endif
struct S00486EA0 {
  u32 unk0;
  f32 unk4;
};
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff: v0 vs a0)
f32 FUN_00225af0(s32 param_1)
{
  return ((S00486EA0 *)&D_00486EA0)[param_1].unk4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225af0);
#endif
#ifdef NON_MATCHING
void FUN_00225b08(u64 _a0, u64 _a1)
{
  u32 *puVar1;
  s32 iVar2;
  
  iVar2 = 7;
  puVar1 = &D_005079C4;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x110;
  } while (-1 < iVar2);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b08);
#endif
#ifdef NON_MATCHING
void FUN_00225b38(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 *puVar2;
  
  iVar1 = D_00505C04;
  puVar2 = D_00505C00;
  while( true ) {
    if (iVar1 != 0) {
      FUN_00226060((u64)puVar2);
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b38);
#endif
#ifdef NON_MATCHING
void FUN_00225b90(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 *puVar2;
  
  iVar1 = D_00505C04;
  puVar2 = D_00505C00;
  while( true ) {
    if (iVar1 != 0) {
      FUN_00227348((s32)puVar2);
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b90);
#endif
#ifdef NON_MATCHING
u32 * FUN_00225be8(s32 param_1)
{
  s32 iVar1;
  u32 *puVar2;
  
  puVar2 = D_00505C00;
  iVar1 = D_00505C10;
  while( true ) {
    if (iVar1 == param_1) {
      return puVar2;
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x114];
    puVar2 = puVar2 + 0x110;
  }
  return (u32 *)0x0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225be8);
#endif
#ifdef NON_MATCHING
u32 FUN_00225c20(s32 param_1, u32 param_2, u32 * param_3, u32 param_4, s64 param_5)
{
  s32 iVar1;
  s32 iVar2;
  f32 *pfVar3;
  s32 iVar4;
  u32 *puVar5;
  u32 uVar6;
  u32 uVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fStack_54;
  
  iVar2 = D_00505C04;
  puVar5 = D_00505C00;
  while ((iVar2 == 0 || (puVar5[4] != param_1))) {
    if (0x507dff < (s32)(puVar5 + 0x110)) {
      iVar2 = 0;
      puVar5 = D_00505C00;
      iVar4 = 0;
      while (iVar2 = iVar2 + 1, puVar5[1] != 0) {
        puVar5 = puVar5 + 0x110;
        iVar4 = iVar4 + 0x440;
        if (7 < iVar2) {
          return 0;
        }
      }
      puVar5[4] = param_1;
      *puVar5 = param_2;
      puVar5[8] = *param_3;
      puVar5[9] = param_3[1];
      puVar5[10] = param_3[2];
      uVar7 = param_3[3];
      puVar5[0x108] = param_4;
      puVar5[0xb] = uVar7;
      FUN_002276a8((s32)puVar5);
      if (param_5 == 0) {
        puVar5[5] = 0;
      }
      else {
        puVar5[5] = D_004CD104 + 20000;
      }
      uVar6 = 1;
      iVar2 = 0x10;
      pfVar3 = (f32 *)(&D_00505C30 + iVar4);
      do {
        fVar8 = (f32)FUN_00225af0(*(u32 *)((s32)D_00505C00 + iVar4));
        if ((uVar6 & 1) == 0) {
          fVar9 = pfVar3[-3];
          fVar8 = pfVar3[-4] - fVar8 * 0.03125f;
        }
        else {
          fVar9 = pfVar3[-3];
          fVar8 = pfVar3[-4] + fVar8 * 0.03125f;
        }
        pfVar3[1] = fVar9;
        *pfVar3 = fVar8;
        pfVar3[2] = pfVar3[-2];
        pfVar3[3] = fStack_54;
        iVar1 = iVar2 + iVar4;
        uVar6 = uVar6 + 1;
        *(u32 *)(iVar1 + 0x505e20) = 0;
        pfVar3 = pfVar3 + 4;
        iVar2 = iVar2 + 0x10;
        *(u32 *)(iVar1 + 0x505e24) = 0;
        *(u32 *)(iVar1 + 0x505e28) = 0;
        *(f32 *)(iVar1 + 0x505e2c) = fStack_54;
      } while ((s32)uVar6 < 0x20);
      puVar5[1] = 1;
LAB_00225e20:
      FUN_00227560(puVar5);
      return 1;
    }
    iVar2 = puVar5[0x111];
    puVar5 = puVar5 + 0x110;
  }
  puVar5[8] = *param_3;
  puVar5[9] = param_3[1];
  puVar5[10] = param_3[2];
  uVar7 = param_3[3];
  puVar5[0x88] = 0;
  puVar5[0xb] = uVar7;
  puVar5[0x8a] = 0;
  *(f32*)&puVar5[0x8b] = fStack_54;
  puVar5[2] = 1;
  puVar5[0x89] = 0;
  goto LAB_00225e20;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225c20);
#endif
#ifdef NON_MATCHING
void FUN_00225e70(s32 param_1, u32 * param_2)
{
  s32 iVar1;
  u32 *puVar2;
  
  puVar2 = D_00505C00;
  iVar1 = D_00505C04;
  while ((iVar1 == 0 || (puVar2[4] != param_1))) {
    if (0x507dff < (s32)(puVar2 + 0x110)) {
      return;
    }
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  puVar2[0x88] = *param_2;
  puVar2[0x89] = param_2[1];
  puVar2[0x8a] = param_2[2];
  puVar2[0x8b] = param_2[3];
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225e70);
#endif
#ifdef NON_MATCHING
u32 FUN_00225ed0(f32 param_1, s32 param_2, f32 * param_3)
{
  u32 *puVar1;
  s32 iVar2;
  s32 iVar3;
  f32 fVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fStack_24;
  
  puVar1 = D_00505C00;
  iVar3 = 0;
  while ((puVar1[1] == 0 || (puVar1[4] != param_2))) {
    puVar1 = puVar1 + 0x110;
    iVar3 = iVar3 + 0x440;
    if (0x507dff < (s32)puVar1) {
      return 0;
    }
  }
  param_1 = (f32)((s32)param_1 * (u32)(0.0f < param_1));
  fVar8 = (f32)((s32)param_1 * (u32)(param_1 < 0.999f) | (u32)(param_1 >= 0.999f) * 0x3f7fbe77) *
          31.0f;
  iVar5 = (s32)fVar8;
  iVar2 = iVar5 * 0x10 + iVar3;
  fVar8 = fVar8 - (f32)iVar5;
  fVar10 = *(f32 *)((s32)&D_00505C28 + iVar2);
  fVar11 = *(f32 *)((s32)&D_00505C20 + iVar2);
  iVar3 = (iVar5 + 1) * 0x10 + iVar3;
  fVar6 = *(f32 *)((s32)&D_00505C24 + iVar2);
  fVar4 = 1.0f - fVar8;
  fVar7 = *(f32 *)((s32)&D_00505C28 + iVar3);
  fVar9 = *(f32 *)((s32)&D_00505C20 + iVar3);
  fVar12 = *(f32 *)((s32)&D_00505C24 + iVar3);
  param_3[3] = fStack_24;
  param_3[2] = fVar4 * fVar10 + fVar8 * fVar7;
  *param_3 = fVar4 * fVar11 + fVar8 * fVar9;
  param_3[1] = fVar4 * fVar6 + fVar8 * fVar12;
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225ed0);
#endif
#ifdef NON_MATCHING
u64 FUN_00226000(u64 param_1)
{
  bool bVar1;
  s32 iVar2;
  
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  *(u32 *)((s32)param_1 + 0x424) = 0;
  *(u32 *)((s32)param_1 + 0x428) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226000);
#endif
#ifdef NON_MATCHING
void FUN_00226060(u64 param_1)
{
  f32 *pfVar1;
  s32 *piVar2;
  s32 iVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fStack_74;
  
  if (0.0f < D_004CD110) {
    fVar5 = (f32)FUN_0044aa28(0.85f);
    piVar2 = (s32 *)param_1;
    if ((piVar2[2] == 0) && ((u32)piVar2[5] < D_004CD104)) {
      piVar2[0x8a] = (s32)((f32)piVar2[0x8a] - D_004CD110 * 0.0015f);
      fVar6 = D_004CD110 * (f32)piVar2[0x8a];
      fVar4 = D_004CD110 * (f32)piVar2[0x89];
      piVar2[8] = (s32)((f32)piVar2[8] + D_004CD110 * (f32)piVar2[0x88]);
      piVar2[9] = (s32)((f32)piVar2[9] + fVar4);
      piVar2[10] = (s32)((f32)piVar2[10] + fVar6);
    }
    pfVar1 = (f32 *)(piVar2 + 0xc);
    iVar3 = 0x1e;
    do {
      iVar3 = iVar3 + -1;
      fVar4 = *pfVar1;
      fVar9 = D_004CD110 * pfVar1[0x81];
      fVar11 = pfVar1[2];
      fVar10 = pfVar1[1];
      fVar6 = fVar11 + fVar5 * D_004CD110 * pfVar1[0x82];
      *pfVar1 = fVar4 + fVar5 * D_004CD110 * pfVar1[0x80];
      pfVar1[1] = fVar10 + fVar5 * fVar9;
      pfVar1[2] = fVar6;
      pfVar1[2] = fVar6 - D_004CD110 * 0.05f;
      fVar9 = (f32)FUN_00225af0(*piVar2);
      fVar8 = *pfVar1 - pfVar1[-4];
      fVar7 = pfVar1[1] - pfVar1[-3];
      fVar6 = pfVar1[2] - pfVar1[-2];
      pfVar1[3] = fStack_74;
      fVar9 = (fVar9 * 0.03125f) / sqrtf(fVar8 * fVar8 + fVar7 * fVar7 + fVar6 * fVar6);
      fVar6 = pfVar1[-2] + fVar9 * fVar6;
      fVar8 = pfVar1[-4] + fVar9 * fVar8;
      fVar7 = pfVar1[-3] + fVar9 * fVar7;
      pfVar1[2] = fVar6;
      *pfVar1 = fVar8;
      pfVar1[1] = fVar7;
      fVar9 = 1.0f / D_004CD110;
      pfVar1[0x83] = fStack_74;
      pfVar1[0x82] = fVar9 * (fVar6 - fVar11);
      pfVar1[0x80] = fVar9 * (fVar8 - fVar4);
      pfVar1[0x81] = fVar9 * (fVar7 - fVar10);
      pfVar1 = pfVar1 + 4;
    } while (-1 < iVar3);
    if (*piVar2 < 2) {
      iVar3 = piVar2[2];
    }
    else {
      FUN_00226360(param_1);
      iVar3 = piVar2[2];
    }
    if (iVar3 == 0) {
      if ((f32)piVar2[10] < 0.0f) {
        FUN_00227700((u32*)param_1);
        piVar2[2] = 0;
      }
      else {
        piVar2[2] = 0;
      }
    }
    else {
      piVar2[2] = 0;
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226060);
#endif
#ifdef NON_MATCHING
void FUN_00226360(u64 param_1)
{
  s64 lVar1;
  s32 iVar2;
  u64 uVar3;
  f32 *pfVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fStack_190;
  f32 fStack_18c;
  f32 fStack_188;
  f32 fStack_184;
  f32 fStack_180;
  f32 fStack_17c;
  f32 fStack_178;
  f32 fStack_174;
  f32 fStack_170;
  f32 fStack_16c;
  f32 fStack_168;
  f32 fStack_164;
  f32 fStack_160;
  f32 fStack_15c;
  f32 fStack_158;
  f32 fStack_154;
  f32 fStack_150;
  f32 fStack_14c;
  f32 fStack_148;
  f32 fStack_144;
  f32 fStack_140;
  f32 fStack_13c;
  f32 fStack_138;
  f32 fStack_134;
  f32 fStack_130;
  f32 fStack_12c;
  u64 uStack_128;
  f32 fStack_120;
  f32 fStack_11c;
  f32 fStack_118;
  f32 fStack_114;
  f32 fStack_110;
  f32 fStack_10c;
  f32 fStack_108;
  u32 uStack_104;
  f32 fStack_100;
  f32 fStack_fc;
  f32 fStack_f8;
  f32 fStack_f4;
  f32 fStack_f0;
  f32 fStack_ec;
  f32 fStack_e8;
  f32 fStack_e0;
  f32 fStack_dc;
  f32 fStack_d8;
  u32 uStack_d4;
  f32 fStack_d0;
  f32 fStack_cc;
  f32 fStack_c8;
  f32 fStack_c4;
  f32 fStack_c0;
  f32 fStack_bc;
  f32 fStack_b8;
  f32 fStack_b4;
  f32 fStack_b0;
  f32 fStack_ac;
  f32 fStack_a8;
  f32 fStack_a4;
  f32 fStack_a0;
  f32 fStack_9c;
  f32 fStack_98;
  f32 fStack_94;
  u32 uStack_90;
  u64 uStack_88;
  f32 fStack_80;
  f32 fStack_7c;
  f32 fStack_78;
  f32 fStack_74;
  f32 fStack_70;
  f32 fStack_6c;
  f32 fStack_68;
  f32 fStack_64;
  f32 fStack_60;
  f32 fStack_5c;
  f32 fStack_58;
  f32 fStack_54;
  f32 fStack_50;
  f32 fStack_4c;
  f32 fStack_48;
  f32 fStack_44;
  u32 uStack_40;
  u64 uStack_38;
  
  iVar5 = (s32)param_1;
  fVar6 = *(f32 *)(iVar5 + 0x430);
  pfVar4 = *(f32 **)(iVar5 + 0x428);
  fVar6 = (f32)((s32)fVar6 * (u32)(0.01f < fVar6) | (u32)(0.01f >= fVar6) * 0x3c23d70a);
  *(u32 *)(iVar5 + 0x430) = (s32)fVar6 * (u32)(fVar6 < 0.9f) | (u32)(fVar6 >= 0.9f) * 0x3f666666;
  fVar8 = D_00486ECC;
  fVar6 = D_00486EC8;
  if (pfVar4 == (f32 *)0x0) {
    pfVar4 = *(f32 **)(iVar5 + 0x424);
    *(u64 *)(pfVar4 + 0x12) = *(u64 *)(pfVar4 + 0x12) & 0xfffffffffffffdffULL | 0x200;
  }
  else {
    *(u8 *)((s32)pfVar4 + 0x135) = 0;
    fVar7 = pfVar4[0x34];
    *(u64 *)(*(s32 *)(iVar5 + 0x428) + 0x48) =
         *(u64 *)(*(s32 *)(iVar5 + 0x428) + 0x48) & 0xfffffffffffffdffULL | 0x200;
    fVar6 = fVar6 + fVar7 * 0.00083333335f * fVar8;
    fVar6 = (f32)((s32)fVar6 * (u32)(fVar6 < 0.5f) | (u32)(fVar6 >= 0.5f) * 0x3f000000);
    *(u64 *)(*(s32 *)(iVar5 + 0x424) + 0x48) =
         *(u64 *)(*(s32 *)(iVar5 + 0x424) + 0x48) & 0xfffffffffffffdffULL;
  }
  if (pfVar4 != (f32 *)0x0) {
    fStack_180 = pfVar4[0xc];
    fStack_17c = pfVar4[0xd];
    fStack_178 = pfVar4[0xe];
    fStack_174 = pfVar4[0xf];
    if (*(f32 **)(iVar5 + 0x428) == pfVar4) {
      fVar8 = (f32)FUN_002277d8((s32)pfVar4);
      fStack_158 = (f32)FUN_00227800(*(u32 *)(iVar5 + 0x424));
      fStack_158 = fVar8 - fStack_158;
      fStack_160 = 0.0f;
      fStack_15c = 0.0f;
      fStack_180 = pfVar4[8] * fStack_158 + pfVar4[0xc];
      fStack_17c = pfVar4[9] * fStack_158 + pfVar4[0xd];
      fStack_174 = fStack_144;
      fStack_178 = pfVar4[10] * fStack_158 + pfVar4[0xe];
      fStack_150 = fStack_180;
      fStack_14c = fStack_17c;
      fStack_148 = fStack_178;
    }
    fStack_170 = fStack_180;
    fStack_16c = fStack_17c;
    fStack_168 = fStack_178;
    fStack_164 = fStack_174;
    lVar1 = FUN_00227828((u32*)param_1,&fStack_170,&fStack_190);
    if (lVar1 != 0) {
      fStack_170 = fStack_190 - fStack_180;
      fStack_16c = fStack_18c - fStack_17c;
      fStack_168 = fStack_188 - fStack_178;
      fStack_158 = pfVar4[0xe] + fStack_168;
      fStack_160 = pfVar4[0xc] + fStack_170;
      fStack_15c = pfVar4[0xd] + fStack_16c;
      FUN_00472688(fStack_160,fStack_15c,fStack_158,(u64)pfVar4);
      fStack_120 = fStack_190 - *(f32 *)(iVar5 + 0x20);
      fStack_154 = pfVar4[0x53];
      fStack_140 = *(f32 *)(iVar5 + 0x20) - fStack_190;
      iVar2 = *(s32 *)(iVar5 + 0x420);
      fStack_14c = fStack_18c;
      fStack_144 = fStack_184;
      fStack_150 = fStack_190;
      fStack_148 = fStack_188;
      fStack_13c = *(f32 *)(iVar5 + 0x24) - fStack_18c;
      fStack_138 = *(f32 *)(iVar5 + 0x28) - fStack_188;
      fVar8 = *(f32 *)(iVar2 + 0x70) + *(f32 *)(iVar2 + 0x90);
      fVar7 = *(f32 *)(iVar2 + 0x74) + *(f32 *)(iVar2 + 0x94);
      fVar9 = *(f32 *)(iVar2 + 0x78) + *(f32 *)(iVar2 + 0x98);
      uStack_104 = uStack_d4;
      fStack_d8 = fVar8 * fStack_13c - fVar7 * fStack_140;
      fStack_dc = -fVar8 * fStack_138 + fVar9 * fStack_140;
      fStack_e0 = fVar7 * fStack_138 - fVar9 * fStack_13c;
      fStack_130 = fStack_e0 + *(f32 *)(iVar2 + 0x140) + *(f32 *)(iVar2 + 0x80);
      fVar8 = fStack_d8 + *(f32 *)(iVar2 + 0x148) + *(f32 *)(iVar2 + 0x88);
      fStack_12c = fStack_dc + *(f32 *)(iVar2 + 0x144) + *(f32 *)(iVar2 + 0x84);
      fStack_160 = pfVar4[0x50] - fStack_130;
      fStack_158 = pfVar4[0x52] - fVar8;
      uStack_128 = ((u64)*(u32*)&fVar8);
      fStack_15c = pfVar4[0x51] - fStack_12c;
      fStack_11c = fStack_18c - *(f32 *)(iVar5 + 0x24);
      fStack_118 = fStack_188 - *(f32 *)(iVar5 + 0x28);
      fVar7 = fStack_120 * fStack_120 + fStack_11c * fStack_11c + fStack_118 * fStack_118;
      if (fVar7 <= 0.0f) {
        fStack_120 = 1.0f;
      }
      else {
        fVar7 = 1.0f / sqrtf(fVar7);
        fStack_118 = fStack_118 * fVar7;
        fStack_120 = fStack_120 * fVar7;
        fStack_11c = fStack_11c * fVar7;
      }
      fVar7 = fStack_120 * fStack_160 + fStack_11c * fStack_15c + fStack_118 * fStack_158;
      if (0.0f < fVar7) {
        fStack_158 = fStack_158 - fVar7 * fStack_118;
        fStack_160 = fStack_160 - fVar7 * fStack_120;
        fStack_15c = fStack_15c - fVar7 * fStack_11c;
      }
      fStack_160 = fStack_160 + fStack_130;
      fStack_15c = fStack_15c + fStack_12c;
      fStack_158 = fStack_158 + fVar8;
      fStack_e8 = 1.0f - fVar6;
      fStack_10c = fStack_15c - pfVar4[0x51];
      fStack_110 = fStack_160 - pfVar4[0x50];
      fStack_108 = fStack_158 - pfVar4[0x52];
      fStack_ec = fStack_e8 * fStack_10c;
      fStack_f0 = fStack_e8 * fStack_110;
      fStack_e8 = fStack_e8 * fStack_108;
      fStack_f8 = pfVar4[0x52] + fStack_e8;
      fStack_fc = pfVar4[0x51] + fStack_ec;
      fStack_100 = pfVar4[0x50] + fStack_f0;
      FUN_003562c0(pfVar4,&fStack_100);
      fStack_f0 = fVar6 * fStack_110;
      fStack_ec = fVar6 * fStack_10c;
      iVar2 = *(s32 *)(iVar5 + 0x420);
      fStack_e8 = fVar6 * fStack_108;
      fStack_100 = *(f32 *)(iVar2 + 0x140) - fStack_f0;
      fStack_f8 = *(f32 *)(iVar2 + 0x148) - fStack_e8;
      fStack_fc = *(f32 *)(iVar2 + 0x144) - fStack_ec;
      FUN_003562c0(iVar2,&fStack_100);
      if (*(s32 *)(iVar5 + 0x428) == 0) {
        fVar8 = -fStack_120;
        fVar7 = -fStack_11c;
        fVar6 = -fStack_118;
        fStack_f0 = fStack_11c * pfVar4[6] + fVar6 * pfVar4[5];
        fStack_ec = fVar8 * pfVar4[6] - fVar6 * pfVar4[4];
        fStack_d8 = fVar8 * fStack_ec - fVar7 * fStack_f0;
        fStack_e8 = fStack_120 * pfVar4[5] + fVar7 * pfVar4[4];
        fStack_dc = fStack_120 * fStack_e8 + fVar6 * fStack_f0;
        fStack_e0 = fVar7 * fStack_e8 - fVar6 * fStack_ec;
        *pfVar4 = fStack_f0;
        pfVar4[1] = fStack_ec;
        pfVar4[2] = fStack_e8;
        pfVar4[4] = fStack_e0;
        pfVar4[5] = fStack_dc;
        pfVar4[6] = fStack_d8;
        pfVar4[8] = fVar8;
        pfVar4[9] = fVar7;
        pfVar4[10] = fVar6;
      }
      else {
        uStack_88 = uStack_88 & 0xfffffffffffffffeULL;
        fVar6 = -fStack_120;
        fStack_d0 = *pfVar4;
        fStack_cc = pfVar4[1];
        fStack_c8 = pfVar4[2];
        fStack_c4 = pfVar4[3];
        fVar7 = -fStack_11c;
        fVar8 = -fStack_118;
        fStack_c0 = pfVar4[4];
        fStack_bc = pfVar4[5];
        fStack_b8 = pfVar4[6];
        fStack_b4 = pfVar4[7];
        fStack_b0 = pfVar4[8];
        fStack_ac = pfVar4[9];
        fStack_a8 = pfVar4[10];
        fStack_a4 = pfVar4[0xb];
        fStack_a0 = pfVar4[0xc];
        fStack_9c = pfVar4[0xd];
        fStack_98 = pfVar4[0xe];
        fStack_94 = pfVar4[0xf];
        fStack_f0 = fStack_11c * pfVar4[6] + fVar8 * pfVar4[5];
        fStack_ec = fVar6 * pfVar4[6] - fVar8 * pfVar4[4];
        fStack_d8 = fVar6 * fStack_ec - fVar7 * fStack_f0;
        fStack_e8 = fStack_120 * pfVar4[5] + fVar7 * pfVar4[4];
        fStack_dc = fStack_120 * fStack_e8 + fVar8 * fStack_f0;
        fStack_e0 = fVar7 * fStack_e8 - fVar8 * fStack_ec;
        *pfVar4 = fStack_f0;
        pfVar4[1] = fStack_ec;
        pfVar4[2] = fStack_e8;
        pfVar4[4] = fStack_e0;
        pfVar4[5] = fStack_dc;
        pfVar4[6] = fStack_d8;
        pfVar4[8] = fVar6;
        pfVar4[9] = fVar7;
        pfVar4[10] = fVar8;
        uStack_38 = uStack_38 & 0xfffffffffffffffeULL;
        fStack_80 = *pfVar4;
        fStack_7c = pfVar4[1];
        fStack_78 = pfVar4[2];
        fStack_74 = pfVar4[3];
        fStack_70 = pfVar4[4];
        fStack_6c = pfVar4[5];
        fStack_68 = pfVar4[6];
        fStack_64 = pfVar4[7];
        fStack_60 = pfVar4[8];
        fStack_5c = pfVar4[9];
        fStack_58 = pfVar4[10];
        fStack_54 = pfVar4[0xb];
        fStack_50 = pfVar4[0xc];
        fStack_4c = pfVar4[0xd];
        fStack_48 = pfVar4[0xe];
        fStack_44 = pfVar4[0xf];
        *pfVar4 = fStack_80 * 0.1f + fStack_d0 * 0.9f;
        pfVar4[1] = fStack_7c * 0.1f + fStack_cc * 0.9f;
        pfVar4[2] = fStack_78 * 0.1f + fStack_c8 * 0.9f;
        pfVar4[4] = fStack_70 * 0.1f + fStack_c0 * 0.9f;
        pfVar4[5] = fStack_6c * 0.1f + fStack_bc * 0.9f;
        pfVar4[6] = fStack_68 * 0.1f + fStack_b8 * 0.9f;
        pfVar4[8] = fStack_60 * 0.1f + fStack_b0 * 0.9f;
        pfVar4[9] = fStack_5c * 0.1f + fStack_ac * 0.9f;
        pfVar4[10] = fStack_58 * 0.1f + fStack_a8 * 0.9f;
        uStack_40 = 0;
        uStack_90 = 0;
      }
      fStack_f8 = -fStack_118;
      fStack_fc = -fStack_11c;
      fStack_100 = -fStack_120;
      if ((f32 *)((u32*)pfVar4)[0x10] == (f32 *)0x0) {
        uVar3 = *(u64 *)(pfVar4 + 0x12);
      }
      else {
        *(f32 *)((u32*)pfVar4)[0x10] = *pfVar4;
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 4) = pfVar4[1];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 8) = pfVar4[2];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x10) = pfVar4[4];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x14) = pfVar4[5];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x18) = pfVar4[6];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x20) = pfVar4[8];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x24) = pfVar4[9];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x28) = pfVar4[10];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x30) = pfVar4[0xc];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x34) = pfVar4[0xd];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x38) = pfVar4[0xe];
        uVar3 = *(u64 *)(pfVar4 + 0x12);
      }
      if ((uVar3 & 0x80000000800ULL) != 0) {
        *(u64 *)(pfVar4 + 0x12) = uVar3 & 0xfffffffffffff7ffULL;
        FUN_00347c28(pfVar4);
      }
    }
    pfVar4 = *(f32 **)(iVar5 + 0x428);
    if (pfVar4 == (f32 *)0x0) {
LAB_00226ee4:
      iVar2 = *(s32 *)(iVar5 + 0x424);
    }
    else {
      fStack_130 = 0.0f;
      uStack_128 = uStack_128 & 0xfffffffffffffffeULL;
      fStack_170 = *pfVar4;
      fStack_16c = pfVar4[1];
      fStack_168 = pfVar4[2];
      fStack_164 = pfVar4[3];
      fStack_160 = pfVar4[4];
      fStack_15c = pfVar4[5];
      fStack_158 = pfVar4[6];
      fStack_154 = pfVar4[7];
      fStack_150 = pfVar4[8];
      fStack_14c = pfVar4[9];
      fStack_148 = pfVar4[10];
      fStack_144 = pfVar4[0xb];
      fStack_140 = pfVar4[0xc];
      fStack_13c = pfVar4[0xd];
      fStack_138 = pfVar4[0xe];
      fStack_134 = pfVar4[0xf];
      FUN_003562c0(*(u32 *)(iVar5 + 0x424),pfVar4 + 0x50);
      iVar2 = *(s32 *)(iVar5 + 0x428);
      fVar6 = (f32)FUN_002277d8(iVar2);
      fStack_108 = (f32)FUN_00227800(*(u32 *)(iVar5 + 0x424));
      fStack_108 = fVar6 - fStack_108;
      pfVar4 = *(f32 **)(iVar5 + 0x424);
      fStack_110 = 0.0f;
      fStack_10c = 0.0f;
      fStack_140 = *(f32 *)(iVar2 + 0x20) * fStack_108 + *(f32 *)(iVar2 + 0x30);
      fStack_13c = *(f32 *)(iVar2 + 0x24) * fStack_108 + *(f32 *)(iVar2 + 0x34);
      fStack_114 = fStack_f4;
      fStack_138 = *(f32 *)(iVar2 + 0x28) * fStack_108 + *(f32 *)(iVar2 + 0x38);
      fStack_134 = fStack_f4;
      *pfVar4 = fStack_170;
      pfVar4[1] = fStack_16c;
      pfVar4[2] = fStack_168;
      pfVar4[3] = fStack_164;
      pfVar4[4] = fStack_160;
      pfVar4[5] = fStack_15c;
      pfVar4[6] = fStack_158;
      pfVar4[7] = fStack_154;
      pfVar4[8] = fStack_150;
      pfVar4[9] = fStack_14c;
      pfVar4[10] = fStack_148;
      pfVar4[0xb] = fStack_144;
      pfVar4[0xc] = fStack_140;
      pfVar4[0xd] = fStack_13c;
      pfVar4[0xe] = fStack_138;
      pfVar4[0xf] = fStack_f4;
      if ((f32 *)((u32*)pfVar4)[0x10] != (f32 *)0x0) {
        *(f32 *)((u32*)pfVar4)[0x10] = *pfVar4;
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 4) = pfVar4[1];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 8) = pfVar4[2];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x10) = pfVar4[4];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x14) = pfVar4[5];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x18) = pfVar4[6];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x20) = pfVar4[8];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x24) = pfVar4[9];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x28) = pfVar4[10];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x30) = pfVar4[0xc];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x34) = pfVar4[0xd];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x38) = pfVar4[0xe];
      }
      fStack_120 = fStack_140;
      fStack_11c = fStack_13c;
      fStack_118 = fStack_138;
      fStack_100 = fStack_140;
      fStack_fc = fStack_13c;
      fStack_f8 = fStack_138;
      if ((uStack_128 & 1) == 0) goto LAB_00226ee4;
      if (fStack_130 != 0.0f) {
        FUN_002c04c8();
        goto LAB_00226ee4;
      }
      iVar2 = *(s32 *)(iVar5 + 0x424);
    }
    if (iVar2 == 0) {
      iVar2 = *(s32 *)(iVar5 + 0x428);
      goto LAB_00226f2c;
    }
    if ((*(u64 *)(iVar2 + 0x48) & 0x80000000800ULL) != 0) {
      *(u64 *)(iVar2 + 0x48) = *(u64 *)(iVar2 + 0x48) & 0xfffffffffffff7ffULL;
      FUN_00347c28(*(u32 *)(iVar5 + 0x424));
    }
  }
  iVar2 = *(s32 *)(iVar5 + 0x428);
LAB_00226f2c:
  if (iVar2 == 0) {
    if (*(s32 *)(iVar5 + 0x42c) == 0) {
      FUN_00227008((u32*)param_1);
      FUN_00227e80((u32*)param_1);
    }
    else {
      *(s32 *)(iVar5 + 0x42c) = *(s32 *)(iVar5 + 0x42c) + -1;
    }
  }
  else {
    if ((*(u64 *)(iVar2 + 0x48) >> 0x35 & 1) == 0) {
      FUN_00227770(param_1);
      iVar2 = *(s32 *)(iVar5 + 0x428);
    }
    else {
      iVar2 = *(s32 *)(iVar5 + 0x428);
    }
    if (iVar2 != 0) {
      if ((*(u64 *)(iVar2 + 0x48) & 0x200000) == 0) {
        iVar5 = *(s32 *)(iVar5 + 0x428);
      }
      else {
        FUN_00227770(param_1);
        iVar5 = *(s32 *)(iVar5 + 0x428);
      }
      if ((((iVar5 != 0) && ((*(u64 *)(iVar5 + 0x48) & 0xe) == 4)) &&
          (*(s32 *)(iVar5 + 0x354) == 6)) && (*(s32 *)(iVar5 + 900) != 0)) {
        FUN_00227770(param_1);
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226360);
#endif
#ifdef NON_MATCHING
void FUN_00227008(u32 * param_1)
{
  s32 *piVar1;
  s32 iVar2;
  s32 iVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  
  piVar1 = D_00487A98;
  iVar2 = ((s32*)D_00487A98)[2];
  do {
    do {
      iVar2 = iVar2 + -1;
      if (iVar2 == -1) {
        return;
      }
      iVar3 = 0;
      if (((-1 < iVar2) && (iVar2 < piVar1[2])) && ((*(u8 *)(piVar1[1] + iVar2) & 0x80) == 0)) {
        iVar3 = *piVar1 + iVar2 * 0x8c0;
      }
    } while ((((iVar3 == 0) || ((*(u64 *)(iVar3 + 0x48) >> 0x35 & 1) == 0)) ||
             ((*(s32 *)(iVar3 + 0x354) != 0 && (*(s32 *)(iVar3 + 0x354) != 6)))) ||
            ((*(u64 *)(iVar3 + 0x48) & 0x200000) != 0));
    fVar4 = (f32)param_1[0x84];
    fVar6 = (f32)param_1[0x85];
    fVar5 = (f32)param_1[0x86];
    fVar7 = (f32)FUN_002277d8(iVar3);
    fVar9 = 0.0f;
    fVar4 = (*(f32 *)(iVar3 + 0x20) * fVar7 + *(f32 *)(iVar3 + 0x30)) - fVar4;
    fVar6 = (*(f32 *)(iVar3 + 0x24) * fVar7 + *(f32 *)(iVar3 + 0x34)) - fVar6;
    fVar7 = *(f32 *)(iVar3 + 0x28) * fVar7 + *(f32 *)(iVar3 + 0x38);
    fVar8 = fVar7 - fVar5;
  } while (1.5f <= sqrtf(fVar4 * fVar4 + fVar6 * fVar6 + fVar8 * fVar8));
  param_1[0x10a] = iVar3;
  FUN_0036d480(iVar3,param_1 + 0x10a);
  *(u64 *)(param_1[0x10a] + 0xe8) = *(u64 *)(param_1[0x10a] + 0xe8) | 0x2000000000000000ULL;
  if (((s64)(*(u64 *)(iVar3 + 0x48) << 0x1c) >> 0x20 & 0x1fU) == 2) {
    *(u64 *)(iVar3 + 0x48) = *(u64 *)(iVar3 + 0x48) & 0xfffffffffffffe0fULL | 0x30;
    iVar2 = param_1[0x10a];
  }
  else {
    iVar2 = param_1[0x10a];
  }
  fVar4 = (f32)FUN_002277d8(iVar3);
  FUN_00472688(*(f32 *)(iVar2 + 0x20) * fVar4 + *(f32 *)(iVar2 + 0x30),
               *(f32 *)(iVar2 + 0x24) * fVar4 + *(f32 *)(iVar2 + 0x34),
               *(f32 *)(iVar2 + 0x28) * fVar4 + *(f32 *)(iVar2 + 0x38),param_1[0x109]);
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL;
  fVar5 = fVar5 - fVar7;
  if (fVar9 < fVar5) {
    fVar4 = (f32)FUN_00225af0(*param_1);
    fVar4 = ((f32)param_1[0x10c] - fVar5 / fVar4) - (fVar4 * 0.03125f) / fVar4;
    param_1[0x10c] = (u32)(fVar4 < 0.01f) * 0x3c23d70a | (s32)fVar4 * (u32)(fVar4 >= 0.01f);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227008);
#endif
#ifdef NON_MATCHING
void FUN_00227348(s32 param_1)
{
  u32 *puVar1;
  s64 lVar2;
  s32 iVar3;
  u32 uVar4;
  u32 uVar5;
  
  lVar2 = FUN_003816f8(20.0f,0x6f44d0,param_1 + 0x120,0x6f4f70);
  if (lVar2 != 0) {
    puVar1 = D_00709650;
    iVar3 = 0x1f;
    do {
      *(u8 *)(puVar1 + 5) = 0x80;
      iVar3 = iVar3 + -1;
      *(u8 *)((s32)puVar1 + 0x15) = 0x80;
      *(u8 *)((s32)puVar1 + 0x16) = 0x80;
      *(u8 *)((s32)puVar1 + 0x17) = 100;
      uVar4 = *(u32 *)(param_1 + 0x24);
      uVar5 = *(u32 *)(param_1 + 0x28);
      *puVar1 = *(u32 *)(param_1 + 0x20);
      param_1 = param_1 + 0x10;
      puVar1[1] = uVar4;
      puVar1[2] = uVar5;
      puVar1 = puVar1 + 6;
    } while (-1 < iVar3);
    FUN_00175198(10,1);
    FUN_00175198(8,5);
    FUN_00175198(9,6);
    FUN_00175198(1,0);
    lVar2 = FUN_002fbfa8(0x709650,0x20,0,0x18);
    if (lVar2 != 0) {
      FUN_002fc2e8(2,0x486ed0,0x3e);
      FUN_002fc1f0();
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227348);
#endif
#ifdef NON_MATCHING
u32 FUN_00227448(u64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  u32 *puVar3;
  f32 uStack_30;
  f32 uStack_2c;
  f32 uStack_28;
  u32 uStack_24;
  
  lVar2 = FUN_003cba78(9);
  if (lVar2 != 0) {
    puVar3 = (u32 *)param_1;
    uStack_30 = *puVar3;
    uStack_2c = puVar3[1];
    uStack_28 = puVar3[2];
    uStack_24 = puVar3[3];
    lVar2 = FUN_00225c20(D_00486F50 + 100,1,(u32*)&uStack_30,0,1);
    if (lVar2 != 0) {
      iVar1 = FUN_002b2908(6,3,param_1,0,1);
      *(u32 *)(iVar1 + 0x930) = 1;
      *(u64 *)(iVar1 + 0x48) = *(u64 *)(iVar1 + 0x48) & 0xfffffffffffffdffULL;
      *(u32 *)(iVar1 + 0x934) = D_00486F50 + 100;
      if (D_0048F048 == 0) {
        FUN_0046fe00(0);
      }
      FUN_00225148(4.0f,D_0048F048,*(u32 *)(iVar1 + 0x50),0,0xa7);
      D_00486F50 = D_00486F50 + 1 & 0xff;
      return 1;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227448);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00227558);
#endif
#ifdef NON_MATCHING
void FUN_00227560(u32 * param_1)
{
  s32 iVar1;
  u64 uVar2;
  s64 lVar3;
  u16 uVar4;
  
  if (param_1[0x109] != 0) {
    return;
  }
  iVar1 = *param_1;
  if (iVar1 == 3) {
    uVar4 = *(u16 *)(D_0048A040 + 0x8c);
  }
  else if (iVar1 < 4) {
    if (iVar1 != 2) {
      return;
    }
    uVar4 = *(u16 *)(D_0048A040 + 0x90);
  }
  else {
    if (iVar1 != 4) {
      return;
    }
    uVar4 = *(u16 *)(D_0048A040 + 0x8e);
  }
  uVar2 = FUN_00131380(0x1f0);
  lVar3 = FUN_00130f40(uVar2,uVar4,1);
  param_1[0x109] = (s32)lVar3;
  if (lVar3 != 0) {
    FUN_0036d480(lVar3,param_1 + 0x109);
  }
  FUN_00472688(param_1[0x84],param_1[0x85],param_1[0x86],param_1[0x109]);
  *(u8 *)(param_1[0x109] + 0x1dc) = 5;
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL | 0x200
  ;
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffe0fULL | 0x30;
  FUN_0018f8f8(param_1[0x109]);
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffff7ffULL;
  FUN_00347c28(param_1[0x109]);
  param_1[0x10b] = 0;
  param_1[0x10a] = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227560);
#endif
#ifdef NON_MATCHING
void FUN_002276a8(s32 param_1)
{
  u32 uStack_4;
  
  *(u32 *)(param_1 + 0x220) = 0;
  *(u32 *)(param_1 + 0x224) = 0;
  *(u32 *)(param_1 + 0x228) = 0;
  *(u32 *)(param_1 + 0x22c) = uStack_4;
  *(u32 *)(param_1 + 0x430) = 0x3f000000;
  *(u32 *)(param_1 + 8) = 1;
  *(u32 *)(param_1 + 0xc) = 0;
  *(u32 *)(param_1 + 0x424) = 0;
  *(u32 *)(param_1 + 0x428) = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002276a8);
#endif
#ifdef NON_MATCHING
void FUN_00227700(u32 * param_1)
{
  s32 iVar1;
  
  *param_1 = 0;
  if (param_1[0x10a] == 0) {
    iVar1 = param_1[0x109];
  }
  else {
    FUN_00227770();
    iVar1 = param_1[0x109];
  }
  if (iVar1 == 0) {
    param_1[1] = 0;
  }
  else {
    FUN_0018fa50(iVar1,1);
    iVar1 = param_1[0x109];
    if (iVar1 == 0) {
      param_1[0x109] = 0;
    }
    else {
      (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x5c) + 0x10))(iVar1,3);
      param_1[0x109] = 0;
    }
    param_1[1] = 0;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227700);
#endif
#ifdef NON_MATCHING
void FUN_00227770(s32 param_1)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(param_1 + 0x428);
  if (iVar1 == 0) {
    iVar1 = *(s32 *)(param_1 + 0x424);
  }
  else {
    *(u64 *)(iVar1 + 0xe8) = *(u64 *)(iVar1 + 0xe8) & 0xdfffffffffffffffULL;
    *(u32 *)(param_1 + 0x428) = 0;
    iVar1 = *(s32 *)(param_1 + 0x424);
  }
  *(u64 *)(iVar1 + 0x48) = *(u64 *)(iVar1 + 0x48) & 0xfffffffffffffdffULL | 0x200;
  *(u32 *)(param_1 + 0x42c) = 0x3c;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227770);
#endif
f32 FUN_002277d8(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + D_00486518) + 0x14) + 0x28);
}
f32 FUN_00227800(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + D_00486518) + 0x14) + 0x18);
}
#ifdef NON_MATCHING
u32 FUN_00227828(u32 * param_1, f32 * param_2, f32 * param_3)
{
  bool bVar1;
  u32 uVar2;
  f32 *pfVar3;
  s32 iVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fStack_80;
  f32 fStack_7c;
  f32 fStack_78;
  f32 fStack_64;
  f32 fStack_54;
  
  fVar8 = (f32)FUN_00225af0(*param_1);
  fVar10 = (f32)param_1[8];
  fStack_80 = *param_2 - fVar10;
  fVar6 = (f32)param_1[9];
  fVar8 = fVar8 * 0.03125f;
  fStack_7c = param_2[1] - fVar6;
  fVar7 = (f32)param_1[10];
  fStack_78 = param_2[2] - fVar7;
  *(f32*)&param_1[0x84] = *param_2;
  fVar9 = sqrtf(fStack_80 * fStack_80 + fStack_7c * fStack_7c + fStack_78 * fStack_78);
  *(f32*)&param_1[0x85] = param_2[1];
  *(f32*)&param_1[0x86] = param_2[2];
  *(f32*)&param_1[0x87] = param_2[3];
  if (fVar9 < fVar8 * 31.0f) {
    iVar5 = 1;
    do {
      iVar4 = 0x1f;
      pfVar3 = (f32 *)(param_1 + 0x80);
      do {
        fVar7 = *pfVar3;
        fVar6 = pfVar3[1];
        fVar9 = pfVar3[2];
        if (fVar8 < sqrtf((pfVar3[4] - *pfVar3) * (pfVar3[4] - *pfVar3) +
                         (pfVar3[5] - pfVar3[1]) * (pfVar3[5] - pfVar3[1]) +
                         (pfVar3[6] - pfVar3[2]) * (pfVar3[6] - pfVar3[2]))) {
          fVar10 = fVar8 / sqrtf((pfVar3[4] - *pfVar3) * (pfVar3[4] - *pfVar3) +
                                (pfVar3[5] - pfVar3[1]) * (pfVar3[5] - pfVar3[1]) +
                                (pfVar3[6] - pfVar3[2]) * (pfVar3[6] - pfVar3[2]));
          fVar13 = pfVar3[4] + fVar10 * (*pfVar3 - pfVar3[4]);
          fVar11 = pfVar3[5] + fVar10 * (pfVar3[1] - pfVar3[5]);
          fVar10 = pfVar3[6] + fVar10 * (pfVar3[2] - pfVar3[6]);
          *pfVar3 = fVar13;
          pfVar3[1] = fVar11;
          pfVar3[2] = fVar10;
          pfVar3[3] = fStack_54;
          fVar12 = 1.0f / D_004CD110;
          pfVar3[0x80] = fVar12 * (fVar13 - fVar7);
          pfVar3[0x81] = fVar12 * (fVar11 - fVar6);
          pfVar3[0x82] = fVar12 * (fVar10 - fVar9);
          pfVar3[0x83] = fStack_54;
        }
        else {
          pfVar3 = (f32 *)(param_1 + 4);
          iVar4 = 0;
        }
        iVar4 = iVar4 + -1;
        pfVar3 = pfVar3 + -4;
      } while (1 < iVar4);
      pfVar3 = (f32 *)(param_1 + 0xc);
      iVar4 = 0x1d;
      do {
        fVar9 = *pfVar3 - pfVar3[-4];
        fVar10 = pfVar3[1] - pfVar3[-3];
        fVar7 = pfVar3[2] - pfVar3[-2];
        fVar6 = sqrtf(fVar9 * fVar9 + fVar10 * fVar10 + fVar7 * fVar7);
        if (fVar8 < fVar6) {
          fVar6 = fVar8 / fVar6;
          pfVar3[3] = fStack_54;
          pfVar3[2] = pfVar3[-2] + fVar6 * fVar7;
          *pfVar3 = pfVar3[-4] + fVar6 * fVar9;
          pfVar3[1] = pfVar3[-3] + fVar6 * fVar10;
        }
        iVar4 = iVar4 + -1;
        pfVar3 = pfVar3 + 4;
      } while (-1 < iVar4);
      bVar1 = iVar5 < 6;
      iVar5 = iVar5 + 1;
    } while (bVar1);
    pfVar3 = (f32 *)(param_1 + 0x80);
    iVar5 = 0x1f;
    do {
      fVar13 = pfVar3[4];
      fVar12 = pfVar3[5];
      fVar6 = fVar13 - *pfVar3;
      fVar10 = fVar12 - pfVar3[1];
      fVar7 = pfVar3[6];
      fVar9 = fVar7 - pfVar3[2];
      fVar6 = sqrtf(fVar6 * fVar6 + fVar10 * fVar10 + fVar9 * fVar9);
      if (fVar6 <= fVar8) break;
      fVar6 = fVar8 / fVar6;
      pfVar3[3] = fStack_54;
      iVar5 = iVar5 + -1;
      pfVar3[2] = fVar7 + fVar6 * (pfVar3[2] - fVar7);
      *pfVar3 = fVar13 + fVar6 * (*pfVar3 - fVar13);
      pfVar3[1] = fVar12 + fVar6 * (pfVar3[1] - fVar12);
      pfVar3 = pfVar3 + -4;
    } while (1 < iVar5);
    uVar2 = 0;
  }
  else {
    fVar9 = (fVar8 * 31.0f) / fVar9;
    pfVar3 = (f32 *)(param_1 + 0xc);
    iVar5 = 1;
    param_3[3] = fStack_64;
    *param_3 = fVar10 + fVar9 * fStack_80;
    param_3[2] = fVar7 + fVar9 * fStack_78;
    param_3[1] = fVar6 + fVar9 * fStack_7c;
    do {
      fVar9 = fStack_80 * fStack_80 + fStack_7c * fStack_7c + fStack_78 * fStack_78;
      if (fVar9 <= 0.0f) {
        fStack_80 = 1.0f;
      }
      else {
        fVar9 = 1.0f / sqrtf(fVar9);
        fStack_78 = fStack_78 * fVar9;
        fStack_80 = fStack_80 * fVar9;
        fStack_7c = fStack_7c * fVar9;
      }
      fVar9 = (f32)iVar5;
      iVar5 = iVar5 + 1;
      fStack_80 = fStack_80 * fVar8;
      fStack_7c = fStack_7c * fVar8;
      pfVar3[3] = fStack_64;
      fStack_78 = fStack_78 * fVar8;
      *pfVar3 = fVar10 + fVar9 * fStack_80;
      pfVar3[1] = fVar6 + fVar9 * fStack_7c;
      pfVar3[2] = fVar7 + fVar9 * fStack_78;
      pfVar3 = pfVar3 + 4;
    } while (iVar5 < 0x20);
    uVar2 = 1;
  }
  return uVar2;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227828);
#endif
#ifdef NON_MATCHING
void FUN_00227e80(u32 * param_1)
{
  s32 iVar1;
  f32 *pfVar2;
  s32 *piVar3;
  u64 uVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fVar14;
  f32 fVar15;
  
  piVar3 = D_00487AA4;
  if (param_1[0x10a] == 0) {
    iVar1 = D_00487AA4[2];
    do {
      do {
        iVar1 = iVar1 + -1;
        if (iVar1 == -1) {
          return;
        }
        iVar5 = 0;
        if (((-1 < iVar1) && (iVar1 < piVar3[2])) && ((*(u8 *)(piVar3[1] + iVar1) & 0x80) == 0)) {
          iVar5 = *piVar3 + iVar1 * 0x220;
        }
      } while (((iVar5 == 0) || ((*(u64 *)(iVar5 + 0x48) >> 0x35 & 1) == 0)) ||
              (iVar5 == param_1[0x109]));
      fVar9 = (f32)FUN_002277d8(iVar5);
      fVar12 = *(f32 *)(iVar5 + 0x20);
      fVar6 = *(f32 *)(iVar5 + 0x30);
      fVar15 = (f32)param_1[0x84];
      fVar7 = *(f32 *)(iVar5 + 0x24);
      fVar13 = *(f32 *)(iVar5 + 0x34);
      fVar14 = *(f32 *)(iVar5 + 0x28) * fVar9 + *(f32 *)(iVar5 + 0x38);
      fVar10 = (f32)param_1[0x85];
      fVar8 = (f32)param_1[0x86];
      fVar11 = (f32)FUN_00227800(param_1[0x109]);
      pfVar2 = (f32 *)param_1[0x109];
      fVar8 = fVar8 + pfVar2[2] * 0.0f + pfVar2[6] * 0.0f + pfVar2[10] * fVar11;
      fVar6 = (fVar12 * fVar9 + fVar6) -
              (fVar15 + *pfVar2 * 0.0f + pfVar2[4] * 0.0f + pfVar2[8] * fVar11);
      fVar7 = (fVar7 * fVar9 + fVar13) -
              (fVar10 + pfVar2[1] * 0.0f + pfVar2[5] * 0.0f + pfVar2[9] * fVar11);
      fVar9 = fVar14 - fVar8;
    } while (1.5f <= sqrtf(fVar6 * fVar6 + fVar7 * fVar7 + fVar9 * fVar9));
    param_1[0x10a] = iVar5;
    if (iVar5 != 0) {
      FUN_0036d480(iVar5,param_1 + 0x10a);
    }
    *(u64 *)(param_1[0x10a] + 0xe8) = *(u64 *)(param_1[0x10a] + 0xe8) | 0x2000000000000000ULL;
    iVar1 = param_1[0x10a];
    fVar6 = (f32)FUN_002277d8(iVar5);
    fVar7 = (f32)FUN_00227800(param_1[0x109]);
    fVar6 = fVar6 - fVar7;
    FUN_00472688(*(f32 *)(iVar1 + 0x20) * fVar6 + *(f32 *)(iVar1 + 0x30),
                 *(f32 *)(iVar1 + 0x24) * fVar6 + *(f32 *)(iVar1 + 0x34),
                 *(f32 *)(iVar1 + 0x28) * fVar6 + *(f32 *)(iVar1 + 0x38),param_1[0x109]);
    *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL;
    uVar4 = *(u64 *)(param_1[0x10a] + 0x48);
    if ((uVar4 & 0x80000000800ULL) != 0) {
      *(u64 *)(param_1[0x10a] + 0x48) = uVar4 & 0xfffffffffffff7ffULL;
      FUN_00347c28(param_1[0x10a]);
    }
    *(u64 *)(param_1[0x10a] + 0x48) =
         *(u64 *)(param_1[0x10a] + 0x48) & 0xfffffffffffffe0fULL | 0x30;
    *(u64 *)(param_1[0x10a] + 0x48) =
         *(u64 *)(param_1[0x10a] + 0x48) & 0xfffffffffffffdffULL | 0x200;
    FUN_00132318(iVar5);
    fVar8 = fVar8 - fVar14;
    if (0.0f < fVar8) {
      fVar6 = (f32)FUN_00225af0(*param_1);
      fVar7 = (f32)FUN_00225af0(*param_1);
      fVar6 = ((f32)param_1[0x10c] - fVar8 / fVar6) - (fVar7 * 0.03125f) / fVar6;
      param_1[0x10c] = (u32)(fVar6 < 0.01f) * 0x3c23d70a | (s32)fVar6 * (u32)(fVar6 >= 0.01f);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227e80);
#endif
void FUN_00228328(s64 param_1, s64 param_2)
{
  u32 *puVar1;
  s32 iVar2;
  
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    iVar2 = 7;
    puVar1 = D_00505C00;
    do {
      iVar2 = iVar2 + -1;
      FUN_00226000((u64)puVar1);
      puVar1 = puVar1 + 0x110;
    } while (iVar2 != -1);
  }
  return;
}
void FUN_00228388(u64 _a0, u64 _a1)
{
  FUN_00228328(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_002283a8(u64 param_1)
{
  u16 *puVar1;
  
  puVar1 = (u16 *)param_1;
  *puVar1 = 0;
  *(u32 *)(puVar1 + 2) = 0;
  *(u32 *)(puVar1 + 4) = 0;
  *(u32 *)(puVar1 + 8) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283a8);
#endif
#ifdef NON_MATCHING
u16 FUN_002283c8(u32 param_1, u16 * param_2, u64 param_3, u64 param_4, u64 param_5)
{
  u16 uVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 *puVar5;
  s32 iVar6;
  u64 uVar7;
  s32 *piVar8;
  u32 *puVar9;
  u16 *puVar10;
  s32 iStack_5c;
  s32 aiStack_58 [2];
  
  puVar10 = param_2 + 2;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1 & 0x7fff;
  uVar7 = FUN_002bd148(0x40);
  uVar3 = FUN_00228648(param_1,uVar7,uVar1,(u32*)param_3,(u32*)param_4,param_5);
  puVar9 = *(u32 **)(param_2 + 4);
  if (puVar9 == *(u32 **)(param_2 + 8)) {
    aiStack_58[0] = 1;
    iStack_5c = *(s32 *)(param_2 + 4) - *(s32 *)(param_2 + 2) >> 2;
    piVar8 = aiStack_58;
    if (iStack_5c != 0) {
      piVar8 = &iStack_5c;
    }
    uVar4 = (iStack_5c + *piVar8) * 4;
    if (iStack_5c + *piVar8 == 0) {
      puVar5 = (u32 *)0x0;
      uVar4 = 0;
    }
    else if (uVar4 < 0x101) {
      puVar5 = (u32 *)FUN_0046fc98(uVar4);
    }
    else {
      puVar5 = (u32 *)FUN_002bd148(uVar4);
    }
    puVar2 = *(u32 **)puVar10;
    if (puVar9 == puVar2) {
      puVar9 = puVar5;
    }
    else {
      iVar6 = FUN_0045cebc(puVar5,puVar2,(s32)puVar9 - (s32)puVar2);
      puVar9 = (u32 *)(iVar6 + ((s32)puVar9 - (s32)puVar2));
    }
    iVar6 = aiStack_58[0];
    if (aiStack_58[0] == 0) {
      iVar6 = *(s32 *)(param_2 + 8);
    }
    else {
      do {
        iVar6 = iVar6 + -1;
        *puVar9 = uVar3;
        puVar9 = puVar9 + 1;
      } while (iVar6 != 0);
      iVar6 = *(s32 *)(param_2 + 8);
    }
    if (*(s32 *)puVar10 != 0) {
      if ((u32)((iVar6 - *(s32 *)puVar10 >> 2) << 2) < 0x101) {
        FUN_0046fcf0();
      }
      else {
        FUN_002bd1a8();
      }
    }
    *(u32 **)puVar10 = puVar5;
    *(u32 *)(param_2 + 8) = uVar4 + (s32)puVar5;
    *(u32 **)(param_2 + 4) = puVar9;
  }
  else {
    if (puVar9 != (u32 *)0x0) {
      *puVar9 = uVar3;
    }
    *(s32 *)(param_2 + 4) = *(s32 *)(param_2 + 4) + 4;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283c8);
#endif
#ifdef NON_MATCHING
void FUN_002285a8(s32 param_1, u64 param_2)
{
  u16 *puVar1;
  u32 *puVar2;
  s32 iVar3;
  u32 *puVar4;
  u32 *puVar5;
  
  puVar5 = *(u32 **)(param_1 + 4);
  if (puVar5 != *(u32 **)(param_1 + 8)) {
    puVar1 = (u16 *)*puVar5;
    while (*puVar1 != param_2) {
      puVar5 = puVar5 + 1;
      if (puVar5 == *(u32 **)(param_1 + 8)) {
        return;
      }
      puVar1 = (u16 *)*puVar5;
    }
    FUN_002bd1a8();
    puVar2 = *(u32 **)(param_1 + 8);
    puVar4 = puVar5 + 1;
    if (puVar4 == puVar2) {
      iVar3 = *(s32 *)(param_1 + 8);
    }
    else {
      if (puVar2 != puVar4) {
        FUN_0045cebc(puVar5,puVar4,(s32)puVar2 - (s32)puVar4);
      }
      iVar3 = *(s32 *)(param_1 + 8);
    }
    *(s32 *)(param_1 + 8) = iVar3 + -4;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002285a8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00228640);
#endif
#ifdef NON_MATCHING
u64 FUN_00228648(u32 param_1, u64 param_2, u16 param_3, u32 * param_4, u32 * param_5, u32 param_6)
{
  u16 *puVar1;
  u32 uVar2;
  
  puVar1 = (u16 *)param_2;
  *puVar1 = param_3;
  *(u32 *)(puVar1 + 8) = *param_4;
  *(u32 *)(puVar1 + 10) = param_4[1];
  *(u32 *)(puVar1 + 0xc) = param_4[2];
  *(u32 *)(puVar1 + 0xe) = param_4[3];
  *(u32 *)(puVar1 + 0x10) = *param_5;
  *(u32 *)(puVar1 + 0x12) = param_5[1];
  *(u32 *)(puVar1 + 0x14) = param_5[2];
  *(u32 *)(puVar1 + 0x16) = param_5[3];
  *(u32 *)(puVar1 + 0x18) = param_1;
  *(char *)(puVar1 + 0x1a) = (char)((u32)param_6 >> 0x10);
  *(char *)((s32)puVar1 + 0x35) = (char)((u32)param_6 >> 8);
  *(char *)(puVar1 + 0x1b) = (char)param_6;
  if (*(f32 *)(puVar1 + 0xc) <= -100.0f) {
    uVar2 = FUN_00196778(*(u32 *)(puVar1 + 8),*(u32 *)(puVar1 + 10));
    *(u32 *)(puVar1 + 0xc) = uVar2;
  }
  return param_2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00228648);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002286F8);
#endif
/* Draws the way a Direct3D 9 game does and reads the pictures back.   d3d9-test.exe [seconds to stay on screen] */
#define COBJMACROS
#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
#include <stdlib.h>
#include "shaders.h"
#define N 64
static IDirect3DDevice9 *dev; static IDirect3DSurface9 *target, *mem; static int bad;
static const DWORD code_old[] = { 0xffff0101, 0x42, 0xb00f0000, 1, 0x800f0000, 0xb0e40000, 0xffff }; /* ps_1_1: tex t0; mov r0, t0 */
static int fail(const char *what, HRESULT hr) { printf("FAILED %s %08lx\n", what, (unsigned long)hr); fflush(stdout); exit(1); }
#define TRY(call) do { HRESULT hr_ = (call); if (FAILED(hr_)) fail(#call, hr_); } while (0)
static void state(void) {
    int i; IDirect3DDevice9_SetRenderState(dev, D3DRS_LIGHTING, FALSE); IDirect3DDevice9_SetRenderState(dev, D3DRS_ZENABLE, FALSE); IDirect3DDevice9_SetRenderState(dev, D3DRS_CULLMODE, D3DCULL_NONE);
    IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1); IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    for (i = 0; i < 4; i++) { IDirect3DDevice9_SetSamplerState(dev, i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); IDirect3DDevice9_SetSamplerState(dev, i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); { float bias = -0.5f; IDirect3DDevice9_SetSamplerState(dev, i, D3DSAMP_MIPMAPLODBIAS, *(DWORD *)&bias); } }
}
static void fill(D3DLOCKED_RECT r, DWORD c) { int x, y; for (y = 0; y < 4; y++) for (x = 0; x < 4; x++) ((DWORD *)((char *)r.pBits + y * r.Pitch))[x] = c; }
static IDirect3DTexture9 *picture(DWORD c) {
    IDirect3DTexture9 *t; D3DLOCKED_RECT r; TRY(IDirect3DDevice9_CreateTexture(dev, 4, 4, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &t, NULL));
    TRY(IDirect3DTexture9_LockRect(t, 0, &r, NULL, 0)); fill(r, c); IDirect3DTexture9_UnlockRect(t, 0); return t;
}
static void quad(int shader) { /* with a vertex shader: positions as 16-bit whole numbers, like the game's interface */
    static const float plain[4][6] = {{0,0,.5f,1,0,0},{N,0,.5f,1,1,0},{N,N,.5f,1,1,1},{0,N,.5f,1,0,1}};
    static const struct { short x, y; BYTE c[4]; } whole[4] = {{0,0,{1,2,3,4}},{N,0,{1,2,3,4}},{N,N,{1,2,3,4}},{0,N,{1,2,3,4}}};
    if (shader) TRY(IDirect3DDevice9_DrawPrimitiveUP(dev, D3DPT_TRIANGLEFAN, 2, whole, sizeof whole[0]));
    else { IDirect3DDevice9_SetFVF(dev, D3DFVF_XYZRHW | D3DFVF_TEX1); TRY(IDirect3DDevice9_DrawPrimitiveUP(dev, D3DPT_TRIANGLEFAN, 2, plain, sizeof plain[0])); }
}
static void check(const char *name, const DWORD *ps, int shader, DWORD want) {
    IDirect3DPixelShader9 *p = NULL; D3DLOCKED_RECT r; DWORD got; int i, off = 0;
    if (ps) TRY(IDirect3DDevice9_CreatePixelShader(dev, ps, &p));
    TRY(IDirect3DDevice9_SetRenderTarget(dev, 0, target)); TRY(IDirect3DDevice9_Clear(dev, 0, NULL, D3DCLEAR_TARGET, 0xff000000, 1.f, 0));
    TRY(IDirect3DDevice9_BeginScene(dev)); IDirect3DDevice9_SetPixelShader(dev, p); quad(shader); TRY(IDirect3DDevice9_EndScene(dev));
    TRY(IDirect3DDevice9_GetRenderTargetData(dev, target, mem)); TRY(IDirect3DSurface9_LockRect(mem, &r, NULL, D3DLOCK_READONLY));
    got = ((DWORD *)((char *)r.pBits + N / 2 * r.Pitch))[N / 2] & 0xffffff; IDirect3DSurface9_UnlockRect(mem);
    for (i = 0; i < 24; i += 8) if (abs((int)(got >> i & 255) - (int)(want >> i & 255)) > 3) off = 1;
    printf("%-22s %06lx, wanted %06lx  %s\n", name, (unsigned long)got, (unsigned long)want, off ? "WRONG" : "ok"); fflush(stdout); bad |= off;
    IDirect3DDevice9_SetPixelShader(dev, NULL); if (p) IDirect3DPixelShader9_Release(p);
}
int main(int argc, char **argv) {
    D3DADAPTER_IDENTIFIER9 id; IDirect3DSurface9 *back, *depth; IDirect3DTexture9 *green, *red, *shadow; IDirect3DCubeTexture9 *cube; IDirect3DVolumeTexture9 *vol; IDirect3DVertexShader9 *vs; IDirect3DVertexDeclaration9 *decl;
    static const D3DVERTEXELEMENT9 layout[] = {{0,0,D3DDECLTYPE_SHORT2,0,D3DDECLUSAGE_POSITION,0},{0,4,D3DDECLTYPE_UBYTE4,0,D3DDECLUSAGE_COLOR,0},D3DDECL_END()};
    D3DPRESENT_PARAMETERS pp = {0}; D3DLOCKED_RECT r; D3DLOCKED_BOX box; float size[4] = {N, N, 0, 0}; int i, z; DWORD end; MSG m;
    HWND w = CreateWindowA("STATIC", "d3d9 test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 50, 50, 640, 480, NULL, NULL, NULL, NULL);
    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION); if (!d3d) fail("Direct3DCreate9", 0);
    TRY(IDirect3D9_GetAdapterIdentifier(d3d, 0, 0, &id)); printf("%s\n", id.Description);
    pp.Windowed = TRUE; pp.SwapEffect = D3DSWAPEFFECT_DISCARD; pp.BackBufferFormat = D3DFMT_X8R8G8B8; pp.BackBufferWidth = 640; pp.BackBufferHeight = 480;
    pp.EnableAutoDepthStencil = TRUE; pp.AutoDepthStencilFormat = D3DFMT_D24S8; pp.hDeviceWindow = w;
    TRY(IDirect3D9_CreateDevice(d3d, 0, D3DDEVTYPE_HAL, w, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &pp, &dev));
    TRY(IDirect3DDevice9_GetRenderTarget(dev, 0, &back));
    TRY(IDirect3DDevice9_CreateRenderTarget(dev, N, N, D3DFMT_X8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &target, NULL));
    TRY(IDirect3DDevice9_CreateOffscreenPlainSurface(dev, N, N, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &mem, NULL));
    green = picture(0xff20c040); red = picture(0xff800010); state();
    TRY(IDirect3DDevice9_CreateCubeTexture(dev, 4, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cube, NULL));
    for (i = 0; i < 6; i++) { TRY(IDirect3DCubeTexture9_LockRect(cube, i, 0, &r, NULL, 0)); fill(r, 0xff0000ff); IDirect3DCubeTexture9_UnlockRect(cube, i, 0); }
    TRY(IDirect3DDevice9_CreateVolumeTexture(dev, 4, 4, 4, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &vol, NULL));
    TRY(IDirect3DVolumeTexture9_LockBox(vol, 0, &box, NULL, 0));
    for (z = 0; z < 4; z++) { r.Pitch = box.RowPitch; r.pBits = (char *)box.pBits + z * box.SlicePitch; fill(r, 0xffff0000); } IDirect3DVolumeTexture9_UnlockBox(vol, 0);

    IDirect3DDevice9_SetTexture(dev, 0, (IDirect3DBaseTexture9 *)green); IDirect3DDevice9_SetTexture(dev, 1, (IDirect3DBaseTexture9 *)red);
    check("fixed function", NULL, 0, 0x20c040); check("shader model 1", code_old, 0, 0x20c040); check("two pictures", (const DWORD *)code_two, 0, 0xa0c050);
    TRY(IDirect3DDevice9_CreateVertexShader(dev, (const DWORD *)code_vs, &vs)); TRY(IDirect3DDevice9_CreateVertexDeclaration(dev, layout, &decl));
    IDirect3DDevice9_SetTexture(dev, 2, (IDirect3DBaseTexture9 *)cube); IDirect3DDevice9_SetTexture(dev, 3, (IDirect3DBaseTexture9 *)vol);
    IDirect3DDevice9_SetVertexDeclaration(dev, decl); IDirect3DDevice9_SetVertexShader(dev, vs); IDirect3DDevice9_SetVertexShaderConstantF(dev, 0, size, 1);
    check("2D, cube and volume", (const DWORD *)code_many, 1, 0x506060);
    TRY(IDirect3DDevice9_CreateTexture(dev, N, N, 1, D3DUSAGE_DEPTHSTENCIL, D3DFMT_D24S8, D3DPOOL_DEFAULT, &shadow, NULL));
    TRY(IDirect3DTexture9_GetSurfaceLevel(shadow, 0, &depth)); TRY(IDirect3DDevice9_SetRenderTarget(dev, 0, target)); TRY(IDirect3DDevice9_SetDepthStencilSurface(dev, depth));
    TRY(IDirect3DDevice9_Clear(dev, 0, NULL, D3DCLEAR_ZBUFFER, 0, .5f, 0)); TRY(IDirect3DDevice9_SetDepthStencilSurface(dev, NULL));
    IDirect3DDevice9_SetTexture(dev, 0, (IDirect3DBaseTexture9 *)shadow); check("shadow", (const DWORD *)code_shade, 1, 0xff0000);
    if (bad) { puts("D3D9_WRONG"); return 1; }

    IDirect3DDevice9_SetVertexShader(dev, NULL); IDirect3DDevice9_SetTexture(dev, 0, (IDirect3DBaseTexture9 *)green); /* now in the window, for a screenshot */
    end = GetTickCount() + (argc > 1 ? atoi(argv[1]) * 1000 : 500);
    while (GetTickCount() < end) {
        while (PeekMessageA(&m, NULL, 0, 0, PM_REMOVE)) DispatchMessageA(&m);
        TRY(IDirect3DDevice9_SetRenderTarget(dev, 0, back)); TRY(IDirect3DDevice9_Clear(dev, 0, NULL, D3DCLEAR_TARGET, 0xff0000ff, 1.f, 0));
        TRY(IDirect3DDevice9_BeginScene(dev)); { static const float big[4][6] = {{160,120,.5f,1,0,0},{480,120,.5f,1,1,0},{480,360,.5f,1,1,1},{160,360,.5f,1,0,1}};
        IDirect3DDevice9_SetFVF(dev, D3DFVF_XYZRHW | D3DFVF_TEX1); IDirect3DDevice9_DrawPrimitiveUP(dev, D3DPT_TRIANGLEFAN, 2, big, sizeof big[0]); }
        TRY(IDirect3DDevice9_EndScene(dev)); TRY(IDirect3DDevice9_Present(dev, NULL, NULL, NULL, NULL)); Sleep(10);
    }
    puts("D3D9_OK"); return 0;
}

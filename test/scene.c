/* The steps with which a Direct3D 9 game builds its 3D picture, one by one. Prints which of them goes wrong. */
#define COBJMACROS
#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
#include <stdlib.h>
#include "scene.h"
#define N 64
#define D(m) IDirect3DDevice9_##m
#define PS(n) shader((const DWORD *)code_##n)
typedef IDirect3DTexture9 Tex; typedef IDirect3DSurface9 Surf;
static IDirect3DDevice9 *dev; static Surf *mem, *out; static int bad;
static const char *step = "start";
#define TRY(c) do { HRESULT h_ = (c); if (FAILED(h_)) { printf("%-28s FAILED %s %08lx\n", step, #c, (unsigned long)h_); fflush(stdout); bad = 1; } } while (0)
static void shader(const DWORD *code) { IDirect3DPixelShader9 *p = NULL; TRY(D(CreatePixelShader)(dev, code, &p)); D(SetPixelShader)(dev, p); if (p) IDirect3DPixelShader9_Release(p); }
static void quad(float z) { float v[4][5] = {{-1,1,z,0,0},{1,1,z,1,0},{1,-1,z,1,1},{-1,-1,z,0,1}}; TRY(D(DrawPrimitiveUP)(dev, D3DPT_TRIANGLEFAN, 2, v, sizeof v[0])); }
static Tex *target(D3DFORMAT f, DWORD use, Surf **s) { Tex *t = NULL; TRY(D(CreateTexture)(dev, N, N, 1, use, f, D3DPOOL_DEFAULT, &t, NULL)); if (t && s) TRY(IDirect3DTexture9_GetSurfaceLevel(t, 0, s)); return t; }
static void on(Surf *s, DWORD c) { TRY(D(SetRenderTarget)(dev, 0, s)); TRY(D(Clear)(dev, 0, NULL, D3DCLEAR_TARGET, c, 1.f, 0)); }
static void tex(int i, Tex *t) { TRY(D(SetTexture)(dev, i, (IDirect3DBaseTexture9 *)t)); }
static void col(float r, float g, float b, float a) { float c[4] = {r, g, b, a}; D(SetPixelShaderConstantF)(dev, 0, c, 1); }
static void rs(D3DRENDERSTATETYPE s, DWORD v) { D(SetRenderState)(dev, s, v); }
static void see(DWORD want) {
    D3DLOCKED_RECT r; DWORD got; int i, off = 0; TRY(D(GetRenderTargetData)(dev, out, mem)); if (FAILED(IDirect3DSurface9_LockRect(mem, &r, NULL, D3DLOCK_READONLY))) { bad = 1; return; }
    got = ((DWORD *)((char *)r.pBits + N / 2 * r.Pitch))[N / 2] & 0xffffff; IDirect3DSurface9_UnlockRect(mem);
    for (i = 0; i < 24; i += 8) if (abs((int)(got >> i & 255) - (int)(want >> i & 255)) > 4) off = 1;
    printf("%-28s %06lx, wanted %06lx  %s\n", step, (unsigned long)got, (unsigned long)want, off ? "WRONG" : "ok"); fflush(stdout); bad |= off;
}
static void show(Tex *t, DWORD want) { on(out, 0xff000000); tex(0, t); PS(copy); quad(.5f); tex(0, NULL); see(want); }
int main(void) {
    static const D3DVERTEXELEMENT9 layout[] = {{0,0,D3DDECLTYPE_FLOAT3,0,D3DDECLUSAGE_POSITION,0},{0,12,D3DDECLTYPE_FLOAT2,0,D3DDECLUSAGE_TEXCOORD,0},D3DDECL_END()};
    float zero[4] = {0}, four[4][4] = {{1,0,0,1},{0,1,0,1},{0,0,1,1},{1,1,1,1}}; int i;
    D3DPRESENT_PARAMETERS pp = {0}; IDirect3DVertexShader9 *vs; IDirect3DVertexDeclaration9 *decl; Tex *t, *t1, *t2; Surf *s, *s1, *s2, *ds, *depth, *ms; HRESULT hr; IDirect3DQuery9 *q; DWORD count = 0;
    HWND w = CreateWindowA("STATIC", "scene test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 50, 50, 320, 240, NULL, NULL, NULL, NULL);
    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
    pp.Windowed = TRUE; pp.SwapEffect = D3DSWAPEFFECT_DISCARD; pp.BackBufferFormat = D3DFMT_X8R8G8B8; pp.BackBufferWidth = N; pp.BackBufferHeight = N; pp.EnableAutoDepthStencil = TRUE; pp.AutoDepthStencilFormat = D3DFMT_D24S8; pp.hDeviceWindow = w;
    hr = IDirect3D9_CreateDevice(d3d, 0, D3DDEVTYPE_HAL, w, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &pp, &dev); if (FAILED(hr)) { printf("FAILED device %08lx\n", (unsigned long)hr); return 1; }
    TRY(D(CreateRenderTarget)(dev, N, N, D3DFMT_X8R8G8B8, 0, 0, FALSE, &out, NULL)); TRY(D(CreateOffscreenPlainSurface)(dev, N, N, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &mem, NULL));
    TRY(D(CreateVertexShader)(dev, (const DWORD *)code_vs, &vs)); TRY(D(CreateVertexDeclaration)(dev, layout, &decl)); D(SetVertexShader)(dev, vs); D(SetVertexDeclaration)(dev, decl);
    TRY(D(GetDepthStencilSurface)(dev, &ds)); rs(D3DRS_CULLMODE, D3DCULL_NONE); rs(D3DRS_ZENABLE, FALSE);
    for (i = 0; i < 2; i++) { D(SetSamplerState)(dev, i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); D(SetSamplerState)(dev, i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); }
    D(SetPixelShaderConstantF)(dev, 1, zero, 1); D(SetPixelShaderConstantF)(dev, 2, four[0], 4); TRY(D(BeginScene)(dev));

    step = "constant colour"; on(out, 0xff000000); col(1, .5f, 0, 1); PS(plain); quad(.5f); see(0xff8000);
    step = "loop over constants"; on(out, 0xff000000); PS(loopy); quad(.5f); see(0x808080);
    step = "discard"; on(out, 0xff000000); col(0, 0, 0, 0); PS(cut); quad(.5f); see(0x00ff00);
    step = "normalize(0)"; on(out, 0xff000000); PS(norm0); quad(.5f); see(0x808080);
    step = "0 times infinity"; on(out, 0xff000000); PS(zeroinf); quad(.5f); see(0x808080);
    step = "pow(0, 0.45)"; on(out, 0xff000000); col(.45f, 2, 0, 0); PS(pow0); quad(.5f); see(0x808080);
    step = "exp2(log2(0))"; on(out, 0xff000000); PS(log0); quad(.5f); see(0x808080);

    { static const struct { const char *n; D3DFORMAT f; } f[] = {{"through A8R8G8B8", D3DFMT_A8R8G8B8}, {"through X8R8G8B8", D3DFMT_X8R8G8B8}, {"through A16B16G16R16F", D3DFMT_A16B16G16R16F}, {"through A32B32G32R32F", D3DFMT_A32B32G32R32F}, {"through A2R10G10B10", D3DFMT_A2R10G10B10}, {"through A16B16G16R16", D3DFMT_A16B16G16R16}};
      for (i = 0; i < 6; i++) { step = f[i].n; t = target(f[i].f, D3DUSAGE_RENDERTARGET, &s); on(s, 0xff000000); col(1, .5f, .25f, 1); PS(plain); quad(.5f); show(t, 0xff8040); } }
    { static const struct { const char *n; D3DFORMAT f; } f[] = {{"through R32F", D3DFMT_R32F}, {"through R16F", D3DFMT_R16F}, {"through G16R16F", D3DFMT_G16R16F}, {"through G32R32F", D3DFMT_G32R32F}, {"through G16R16", D3DFMT_G16R16}, {"through L8", D3DFMT_L8}};
      for (i = 0; i < 6; i++) { step = f[i].n; if (FAILED(IDirect3D9_CheckDeviceFormat(d3d, 0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, f[i].f))) { printf("%-28s not offered\n", step); continue; }
        t = target(f[i].f, D3DUSAGE_RENDERTARGET, &s); on(s, 0); col(.5f, .5f, 0, 1); PS(plain); quad(.5f); on(out, 0xff000000); tex(0, t); PS(red1); quad(.5f); tex(0, NULL); see(0x808080); } }
    step = "blending on 16F"; t = target(D3DFMT_A16B16G16R16F, D3DUSAGE_RENDERTARGET, &s); on(s, 0xff000080); rs(D3DRS_ALPHABLENDENABLE, TRUE); rs(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA); rs(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA); col(1, 0, 0, .5f); PS(plain); quad(.5f); rs(D3DRS_ALPHABLENDENABLE, FALSE); show(t, 0x800040);
    step = "alpha test"; on(out, 0xff000000); PS(plain); rs(D3DRS_ALPHATESTENABLE, TRUE); rs(D3DRS_ALPHAREF, 100); rs(D3DRS_ALPHAFUNC, D3DCMP_GREATER); col(0, 1, 0, .5f); quad(.5f); col(1, 0, 0, .2f); quad(.5f); rs(D3DRS_ALPHATESTENABLE, FALSE); see(0x00ff00);

    step = "depth test"; on(out, 0xff000000); TRY(D(SetDepthStencilSurface)(dev, ds)); TRY(D(Clear)(dev, 0, NULL, D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.f, 0)); rs(D3DRS_ZENABLE, TRUE); rs(D3DRS_ZWRITEENABLE, TRUE); rs(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    col(0, 1, 0, 1); quad(.4f); col(1, 0, 0, 1); quad(.6f); see(0x00ff00);
    step = "depth first, then equal"; TRY(D(Clear)(dev, 0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xff000000, 1.f, 0)); rs(D3DRS_COLORWRITEENABLE, 0); quad(.3f); rs(D3DRS_COLORWRITEENABLE, 15); rs(D3DRS_ZFUNC, D3DCMP_EQUAL); col(0, 0, 1, 1); quad(.3f); rs(D3DRS_ZFUNC, D3DCMP_LESSEQUAL); see(0x0000ff);
    step = "stencil"; TRY(D(Clear)(dev, 0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0xff000000, 1.f, 0)); rs(D3DRS_STENCILENABLE, TRUE); rs(D3DRS_STENCILREF, 3); rs(D3DRS_STENCILFUNC, D3DCMP_ALWAYS); rs(D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE); col(1, 0, 0, 1); quad(.5f); rs(D3DRS_STENCILFUNC, D3DCMP_EQUAL); rs(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP); col(0, 1, 1, 1); quad(.5f); rs(D3DRS_STENCILENABLE, FALSE); see(0x00ffff);
    for (i = 0; i < 2; i++) { D3DFORMAT f = i ? MAKEFOURCC('D','F','2','4') : MAKEFOURCC('I','N','T','Z'); step = i ? "read depth (DF24)" : "read depth (INTZ)";
      if (FAILED(IDirect3D9_CheckDeviceFormat(d3d, 0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, f))) { printf("%-28s not offered\n", step); continue; }
      t = target(f, D3DUSAGE_DEPTHSTENCIL, &depth); on(out, 0xff000000); TRY(D(SetDepthStencilSurface)(dev, depth)); TRY(D(Clear)(dev, 0, NULL, D3DCLEAR_ZBUFFER, 0, 1.f, 0)); quad(.5f); TRY(D(SetDepthStencilSurface)(dev, NULL)); rs(D3DRS_ZENABLE, FALSE);
      on(out, 0xff000000); tex(0, t); D(SetSamplerState)(dev, 0, D3DSAMP_MAGFILTER, D3DTEXF_POINT); D(SetSamplerState)(dev, 0, D3DSAMP_MINFILTER, D3DTEXF_POINT); PS(red1); quad(.5f); tex(0, NULL); see(0x808080);
      step = "depth in use while read"; TRY(D(SetDepthStencilSurface)(dev, depth)); rs(D3DRS_ZENABLE, TRUE); rs(D3DRS_ZWRITEENABLE, FALSE); on(out, 0xff000000); tex(0, t); PS(red1); quad(.5f); tex(0, NULL); see(0x808080); rs(D3DRS_ZWRITEENABLE, TRUE); }
    rs(D3DRS_ZENABLE, FALSE); TRY(D(SetDepthStencilSurface)(dev, NULL)); D(SetSamplerState)(dev, 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); D(SetSamplerState)(dev, 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);

    step = "three targets at once"; t = target(D3DFMT_A8R8G8B8, D3DUSAGE_RENDERTARGET, &s); t1 = target(D3DFMT_A8R8G8B8, D3DUSAGE_RENDERTARGET, &s1); t2 = target(D3DFMT_A16B16G16R16F, D3DUSAGE_RENDERTARGET, &s2);
    on(s, 0); TRY(D(SetRenderTarget)(dev, 1, s1)); TRY(D(SetRenderTarget)(dev, 2, s2)); PS(three); quad(.5f); D(SetRenderTarget)(dev, 1, NULL); D(SetRenderTarget)(dev, 2, NULL); show(t, 0xff0000); step = "... the second"; show(t1, 0x00ff00); step = "... the third (16F)"; show(t2, 0x0000ff);
    step = "one shader, fewer targets"; on(out, 0xff000000); PS(three); quad(.5f); see(0xff0000);
    step = "copy with StretchRect"; on(out, 0xff20c040); TRY(D(StretchRect)(dev, out, NULL, s, NULL, D3DTEXF_NONE)); show(t, 0x20c040);
    step = "copy, smaller"; on(out, 0xff20c040); { RECT r = {0, 0, N / 2, N / 2}; TRY(D(ColorFill)(dev, s, NULL, 0)); TRY(D(StretchRect)(dev, out, NULL, s, &r, D3DTEXF_LINEAR)); TRY(D(StretchRect)(dev, s, &r, s1, NULL, D3DTEXF_LINEAR)); } show(t1, 0x20c040);
    step = "4x edge smoothing"; hr = D(CreateRenderTarget)(dev, N, N, D3DFMT_A8R8G8B8, D3DMULTISAMPLE_4_SAMPLES, 0, FALSE, &ms, NULL); if (FAILED(hr)) printf("%-28s not offered\n", step); else { on(ms, 0xff000000); col(1, 0, 1, 1); PS(plain); quad(.5f); TRY(D(StretchRect)(dev, ms, NULL, s, NULL, D3DTEXF_NONE)); show(t, 0xff00ff); }
    step = "sRGB writing"; on(out, 0xff000000); on(s, 0); rs(D3DRS_SRGBWRITEENABLE, TRUE); col(.2140f, .2140f, .2140f, 1); PS(plain); quad(.5f); rs(D3DRS_SRGBWRITEENABLE, FALSE); show(t, 0x808080);
    step = "sRGB reading"; D(SetSamplerState)(dev, 0, D3DSAMP_SRGBTEXTURE, TRUE); show(t, 0x373737); D(SetSamplerState)(dev, 0, D3DSAMP_SRGBTEXTURE, FALSE);
    step = "nothing bound"; on(out, 0xffffffff); tex(0, NULL); PS(copy); quad(.5f); see(0x000000);
    step = "fog"; on(out, 0xff000000); { float a = 1.f, z = 0.f; D3DCAPS9 caps; D(GetDeviceCaps)(dev, &caps); rs(D3DRS_FOGENABLE, FALSE); (void)a; (void)z; } col(0, 1, 0, 1); PS(plain); quad(.5f); see(0x00ff00);
    step = "clip plane"; PS(plain); { float p[4] = {0, 0, 1, 0}; D(SetClipPlane)(dev, 0, p); } rs(D3DRS_CLIPPLANEENABLE, 1); on(out, 0xff000000); quad(.5f); rs(D3DRS_CLIPPLANEENABLE, 0); see(0x00ff00);
    step = "visible pixels"; hr = D(CreateQuery)(dev, D3DQUERYTYPE_OCCLUSION, &q); if (SUCCEEDED(hr)) { on(out, 0xff000000); IDirect3DQuery9_Issue(q, D3DISSUE_BEGIN); quad(.5f); IDirect3DQuery9_Issue(q, D3DISSUE_END); for (i = 0; i < 2000 && IDirect3DQuery9_GetData(q, &count, 4, D3DGETDATA_FLUSH) == S_FALSE; i++) Sleep(1); printf("%-28s %lu, wanted %d  %s\n", step, (unsigned long)count, N * N, count == N * N ? "ok" : "WRONG"); bad |= count != N * N; }
    TRY(D(EndScene)(dev)); TRY(D(Present)(dev, NULL, NULL, NULL, NULL));
    puts(bad ? "SCENE_WRONG" : "SCENE_OK"); return bad;
}

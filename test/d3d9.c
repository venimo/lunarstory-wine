/* Creates a Direct3D 9 device the way a game does, draws a triangle and reads the picture back. */
#define COBJMACROS
#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
static int fail(const char *what, HRESULT hr) { printf("FAILED %s %08lx\n", what, (unsigned long)hr); fflush(stdout); return 1; }
#define TRY(call) do { hr = (call); if (FAILED(hr)) return fail(#call, hr); } while (0)
int main(void) {
    HRESULT hr; D3DADAPTER_IDENTIFIER9 id; D3DCAPS9 caps; IDirect3DDevice9 *dev; IDirect3DSurface9 *back, *mem; D3DLOCKED_RECT r;
    HWND w = CreateWindowA("STATIC", "d3d9 test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 50, 50, 640, 480, NULL, NULL, NULL, NULL);
    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
    D3DPRESENT_PARAMETERS pp = {0};
    struct { float x, y, z, rhw; DWORD c; } v[4] = {{0,0,.5f,1,0xffff0000},{640,0,.5f,1,0xffff0000},{640,480,.5f,1,0xffff0000},{0,480,.5f,1,0xffff0000}};
    DWORD edge, middle; int i;
    if (!d3d) return fail("Direct3DCreate9", 0);
    TRY(IDirect3D9_GetAdapterIdentifier(d3d, 0, 0, &id)); TRY(IDirect3D9_GetDeviceCaps(d3d, 0, D3DDEVTYPE_HAL, &caps));
    printf("%s, vs %lx ps %lx\n", id.Description, (unsigned long)caps.VertexShaderVersion, (unsigned long)caps.PixelShaderVersion); fflush(stdout);
    pp.Windowed = TRUE; pp.SwapEffect = D3DSWAPEFFECT_DISCARD; pp.BackBufferFormat = D3DFMT_X8R8G8B8; pp.BackBufferWidth = 640; pp.BackBufferHeight = 480;
    pp.EnableAutoDepthStencil = TRUE; pp.AutoDepthStencilFormat = D3DFMT_D24S8; pp.hDeviceWindow = w;
    TRY(IDirect3D9_CreateDevice(d3d, 0, D3DDEVTYPE_HAL, w, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &pp, &dev));
    TRY(IDirect3DDevice9_CreateOffscreenPlainSurface(dev, 640, 480, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &mem, NULL));
    for (i = 0; i < 30; i++) {
        TRY(IDirect3DDevice9_Clear(dev, 0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0xff0000ff, 1.f, 0));
        TRY(IDirect3DDevice9_BeginScene(dev));
        IDirect3DDevice9_SetRenderState(dev, D3DRS_LIGHTING, FALSE); IDirect3DDevice9_SetFVF(dev, D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        TRY(IDirect3DDevice9_DrawPrimitiveUP(dev, D3DPT_TRIANGLEFAN, 1, v, sizeof v[0]));
        TRY(IDirect3DDevice9_EndScene(dev));
        if (i == 29) { TRY(IDirect3DDevice9_GetBackBuffer(dev, 0, 0, D3DBACKBUFFER_TYPE_MONO, &back)); TRY(IDirect3DDevice9_GetRenderTargetData(dev, back, mem)); }
        TRY(IDirect3DDevice9_Present(dev, NULL, NULL, NULL, NULL));
    }
    TRY(IDirect3DSurface9_LockRect(mem, &r, NULL, D3DLOCK_READONLY));
    edge = ((DWORD *)((char *)r.pBits + 400 * r.Pitch))[100] & 0xffffff; middle = ((DWORD *)((char *)r.pBits + 100 * r.Pitch))[500] & 0xffffff;
    printf("background %06lx, triangle %06lx\n", (unsigned long)edge, (unsigned long)middle);
    if (edge != 0x0000ff || middle != 0xff0000) return fail("colours", 0);
    puts("D3D9_OK"); return 0;
}

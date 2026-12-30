// shaders.h is made from this file with fxc (Windows SDK): vs_3_0 vs, ps_2_0 two, ps_3_0 many, ps_2_0 shade
sampler2D a : register(s0); sampler2D b : register(s1); samplerCUBE cube : register(s2); sampler3D vol : register(s3);
float4 size : register(c0);
struct V { float4 pos : POSITION; float2 uv : TEXCOORD0; };
V vs(float4 p : POSITION, float4 c : COLOR0) { V o; o.pos = float4(p.x / size.x * 2 - 1, 1 - p.y / size.y * 2, 0.5, 1); o.uv = p.xy / size.xy + c.xy * 0.0001; return o; }
float4 two(float2 uv : TEXCOORD0) : COLOR { return tex2D(a, uv) + tex2D(b, uv); }
float4 many(float2 uv : TEXCOORD0) : COLOR { return tex2D(a, uv) * 0.5 + texCUBE(cube, float3(uv, 1)) * 0.25 + tex3D(vol, float3(uv, 0.5)) * 0.25; }
float4 shade(float2 uv : TEXCOORD0) : COLOR { return float4(tex2Dproj(a, float4(uv, 0.25, 1)).r, tex2Dproj(a, float4(uv, 0.75, 1)).r, 0, 1); }

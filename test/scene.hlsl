// scene.h is made from this file with fxc (Windows SDK): vs_3_0 vs, and ps_3_0 for the rest
sampler2D a : register(s0); sampler2D b : register(s1);
float4 k[8] : register(c0);
struct V { float4 pos : POSITION; float2 uv : TEXCOORD0; };
V vs(float4 p : POSITION, float2 uv : TEXCOORD0) { V o; o.pos = float4(p.xyz, 1); o.uv = uv; return o; }
float4 copy(float2 uv : TEXCOORD0) : COLOR { return tex2D(a, uv); }
float4 plain() : COLOR { return k[0]; }
float4 red1(float2 uv : TEXCOORD0) : COLOR { return float4(tex2D(a, uv).rrr, 1); }
struct M { float4 c0 : COLOR0; float4 c1 : COLOR1; float4 c2 : COLOR2; };
M three() { M o; o.c0 = float4(1, 0, 0, 1); o.c1 = float4(0, 1, 0, 1); o.c2 = float4(0, 0, 1, 1); return o; }
// what a game shader does with awkward numbers; k[1] is all zero, unknown to the compiler
float4 norm0() : COLOR { float3 n = normalize(k[1].xyz); return float4(0.5 + 0.5 * saturate(dot(n, float3(1, 1, 1))), 0.5, 0.5, 1); }
float4 zeroinf() : COLOR { float v = (1 / k[1].x) * k[1].y; return float4(0.5 + saturate(v), 0.5, 0.5, 1); }
float4 pow0() : COLOR { return float4(0.5 + 0.5 * saturate(pow(k[1].x, k[0].x)), 0.5 + 0.0 * k[0].x, 0.5, 1); }
float4 log0() : COLOR { return float4(0.5 + saturate(exp2(log2(k[1].x) * k[0].y)), 0.5, 0.5, 1); }
float4 cut(float2 uv : TEXCOORD0) : COLOR { clip(uv.x - 2 * k[0].w); return float4(0, 1, 0, 1); }
float4 loopy() : COLOR { float4 s = 0; for (int i = 0; i < 4; i++) s += k[i + 2] * 0.25; return s; }

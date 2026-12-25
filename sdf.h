// Shared types: maths, SDF primitives, materials and the item record.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <thread>
#include <vector>
using std::max;
using std::min;
const float PI = M_PI;
struct V
{
	float x, y, z;
};
V operator+(V a, V b)
{
	return {a.x + b.x, a.y + b.y, a.z + b.z};
}
V operator-(V a, V b)
{
	return {a.x - b.x, a.y - b.y, a.z - b.z};
}
V operator*(V a, float s)
{
	return {a.x * s, a.y * s, a.z * s};
}
V operator*(V a, V b)
{
	return {a.x * b.x, a.y * b.y, a.z * b.z};
}
float dot(V a, V b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
float len(V a)
{
	return sqrtf(dot(a, a));
}
float len2(float a, float b)
{
	return sqrtf(a * a + b * b);
}
V norm(V a)
{
	return a * (1 / max(len(a), 1e-9f));
}
float cl(float x, float a = 0, float b = 1)
{
	return min(max(x, a), b);
}
float mix(float a, float b, float t)
{
	return a + (b - a) * t;
}
V mix(V a, V b, float t)
{
	return a + (b - a) * t;
}
float ss(float a, float b, float x)
{
	x = cl((x - a) / (b - a));
	return x * x * (3 - 2 * x);
}
V rx(V p, float a)
{
	float c = cosf(a), s = sinf(a);
	return {p.x, c * p.y - s * p.z, s * p.y + c * p.z};
}
V ry(V p, float a)
{
	float c = cosf(a), s = sinf(a);
	return {c * p.x + s * p.z, p.y, -s * p.x + c * p.z};
}
V rz(V p, float a)
{
	float c = cosf(a), s = sinf(a);
	return {c * p.x - s * p.y, s * p.x + c * p.y, p.z};
}
float h3(int x, int y, int z)
{
	unsigned n = x * 374761393u + y * 668265263u + z * 2147483647u;
	n		   = (n ^ (n >> 13)) * 1274126177u;
	return ((n ^ (n >> 16)) & 0xffff) / 65535.f;
}
float ns(V p)
{
	int x = floorf(p.x), y = floorf(p.y), z = floorf(p.z);
	float fx = p.x - x, fy = p.y - y, fz = p.z - z;
	fx	   = fx * fx * (3 - 2 * fx);
	fy	   = fy * fy * (3 - 2 * fy);
	fz	   = fz * fz * (3 - 2 * fz);
	auto L = [&](int k) {
		return mix(
			mix(h3(x, y, z + k), h3(x + 1, y, z + k), fx), mix(h3(x, y + 1, z + k), h3(x + 1, y + 1, z + k), fx), fy);
	};
	return mix(L(0), L(1), fz);
}
float fbm(V p)
{
	return .5f * ns(p) + .3f * ns(p * 2.1f) + .2f * ns(p * 4.3f);
}
// primitives (y is the long axis)
float sph(V p, float r)
{
	return len(p) - r;
}
float ell(V p, V r)
{
	V a{p.x / r.x, p.y / r.y, p.z / r.z};
	V b{a.x / r.x, a.y / r.y, a.z / r.z};
	float k = len(a);
	return k * (k - 1) / max(len(b), 1e-6f);
}
float box(V p, V b, float r = 0)
{
	V q{fabsf(p.x) - b.x + r, fabsf(p.y) - b.y + r, fabsf(p.z) - b.z + r};
	return len({max(q.x, 0.f), max(q.y, 0.f), max(q.z, 0.f)}) + min(max(q.x, max(q.y, q.z)), 0.f) - r;
}
float cyl(V p, float h, float r, float e = 0)
{
	float a = len2(p.x, p.z) - r + e, b = fabsf(p.y) - h + e;
	return min(max(a, b), 0.f) + len2(max(a, 0.f), max(b, 0.f)) - e;
}
float tor(V p, float R, float r)
{
	return len2(len2(p.x, p.z) - R, p.y) - r;
} // axis y
float torz(V p, float R, float r)
{
	return len2(len2(p.x, p.y) - R, p.z) - r;
}
float cap(V p, V a, V b, float r0, float r1)
{
	V pa = p - a, ba = b - a;
	float h = cl(dot(pa, ba) / dot(ba, ba));
	return len(pa - ba * h) - mix(r0, r1, h);
}
float smin(float a, float b, float k)
{
	float h = max(k - fabsf(a - b), 0.f) / k;
	return min(a, b) - h * h * k * .25f;
}
float gemcut(V p, float r, float h)
{ // brilliant cut, table faces +z
	float a = atan2f(p.y, p.x), s = PI / 4;
	a			= a - s * floorf(a / s + .5f);
	float R		= len2(p.x, p.y);
	float x		= R * cosf(a);
	float crown = (x - r) * .62f + (p.z) * .78f, pav = (x - r) * .7f - p.z * .7f;
	return max(max(crown, pav), p.z - h);
}

enum Mat
{
	STEEL,
	EDGE,
	DARK,
	SILVER,
	GOLD,
	COIN,
	MAIL,
	WOOD,
	PLANK,
	LEATHER,
	TINT,
	TINT2,
	CLOTH,
	ROPE,
	PARCH,
	PAGES,
	MAPP,
	ENVELOPE,
	WAX,
	WAXP,
	HORN,
	BONE,
	CORK,
	PAINT,
	VOID,
	GEMR,
	GEMG,
	GEMC,
	GEMX,
	GLASS,
	HOURGLASS,
	CRYSTAL,
	FLAME,
	GLOW,
	BREAD,
	CHEESE,
	APPLE,
	LEAF,
	MEAT,
	FOAM,
	SHROOM
};
struct H
{
	float d;
	int m;
};
void u(H& h, float d, int m)
{
	if (d < h.d)
		h = {d, m};
}

// Per-item colours, so one model can serve several variants.
struct Look
{
	V a{.24f, .05f, .05f}, b{.52f, .13f, .10f};		// TINT, dark to light
	V c{.62f, .09f, .08f};							// TINT2
	V gem{.12f, .35f, 1.0f};						// GEMC, GEMX
	V trim{1.0f, .72f, .27f};						// GOLD
	V liq{.88f, .05f, .06f}, hot{1.0f, .42f, .20f}; // GLASS: liquid and its glow
	float level = .02f;								// GLASS: height of the liquid
};
struct Item
{
	const char* name;
	V (*loc)(V); // screen space to model space
	void (*model)(V, H&);
	Look look = {};
};

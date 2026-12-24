// Tiny SDF raymarcher for pre-rendered-looking inventory icons.
// usage: render <item> <size> <out.rgba>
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
	float a = atan2f(p.y, p.x), s = (float)M_PI / 4;
	a			= a - s * floorf(a / s + .5f);
	float R		= len2(p.x, p.y);
	float x		= R * cosf(a);
	float crown = (x - r) * .62f + (p.z) * .78f, pav = (x - r) * .7f - p.z * .7f;
	return max(max(crown, pav), p.z - h);
}
enum
{
	STEEL,
	DARK,
	GOLD,
	WOOD,
	LEATHER,
	PARCH,
	RED,
	GEMR,
	GEMG,
	GEMB,
	GLASSR,
	GLASSB,
	CORK,
	CLOTH,
	HORN,
	PAINT,
	VOID,
	PAGES,
	WAX,
	COVER,
	COIN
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
const float PI = M_PI;
std::string item;
std::vector<V> CH;
std::vector<float> CA;
V loc(V p)
{ // world -> object space
	if (item == "sword")
		return ry(rz(p, PI / 4), .35f);
	if (item == "axe")
		return ry(rz(p, PI / 5), .3f);
	if (item == "morningstar")
		return ry(rz(p, PI / 4), .2f);
	if (item == "shield")
		return ry(rx(p, .12f), .38f);
	if (item == "helm")
		return ry(rx(p, .12f), .45f);
	if (item == "potion_red")
		return rx(rz(p, -.12f), .22f);
	if (item == "potion_blue")
		return rx(rz(p, .12f), .22f);
	if (item == "scroll")
		return ry(rz(p, PI / 3.4f), 0);
	if (item == "tome")
		return ry(rx(rz(p * 1.12f, -.10f), -.50f), .48f);
	if (item == "ring")
		return ry(rx(p, .5f), .45f);
	if (item == "amulet")
		return p;
	return rx(p, .25f);
}
H map(V w)
{
	V p = loc(w);
	H h{1e9, 0};
	if (item == "sword")
	{
		float y = p.y, wd = mix(.135f, .095f, cl((y + .5f) / 1.5f)), t = .045f;
		float L	  = len2(wd, t);
		float d	  = (fabsf(p.x) * t + fabsf(p.z) * wd - wd * t) / L;
		d		  = max(d, -(y + .55f));
		d		  = max(d, (fabsf(p.x) + (y - 1.27f) * .42f) * .9f);
		float ful = max(len2(p.x, fabsf(p.z) - .062f) - .036f, y - .55f);
		d		  = max(d, -ful);
		u(h, d, STEEL);
		V g = p;
		g.y += .58f - .55f * p.x * p.x;
		u(h, box(g, {.37f, .05f, .06f}, .03f), GOLD);
		u(h, sph({fabsf(p.x) - .38f, p.y + .50f, p.z}, .075f), GOLD);
		V k = p;
		k.y += .82f;
		u(h, cyl(k, .22f, .058f + .010f * sinf(p.y * 62 + atan2f(p.z, p.x)), .01f), LEATHER);
		V q = p;
		q.y += 1.11f;
		u(h, ell(q, {.115f, .115f, .08f}), GOLD);
		u(h, sph(q - V{0, 0, .07f}, .05f), GEMR);
	}
	else if (item == "axe")
	{
		u(h, cap(p, {0, -1.12f, 0}, {0, .92f, 0}, .062f, .055f), WOOD);
		V q = p;
		q.y -= .50f;
		float x	 = fabsf(q.x);
		float d	 = len2(x + .02f, q.y) - .70f;
		d		 = max(d, (fabsf(q.y) - (.12f + .95f * x * x)) * .62f);
		float th = mix(.085f, .004f, cl(x / .69f));
		d		 = max(d, (fabsf(q.z) - th) * .95f);
		u(h, d, STEEL);
		u(h, cyl(q, .19f, .105f, .02f), DARK);
		V a = p;
		a.y -= .90f;
		u(h, cap(a, {0, 0, 0}, {0, .24f, 0}, .075f, .005f), DARK);
		V g = p;
		g.y += .78f;
		u(h, cyl(g, .24f, .074f + .008f * sinf(p.y * 55 + atan2f(p.z, p.x)), .01f), LEATHER);
		V e = p;
		e.y += 1.13f;
		u(h, cyl(e, .06f, .085f, .02f), DARK);
		for (float yy : {.24f, .76f})
		{
			V b = p;
			b.y -= yy;
			u(h, tor(b, .075f, .03f), GOLD);
		}
	}
	else if (item == "morningstar")
	{
		u(h, cap(p, {0, -1.1f, 0}, {0, .7f, 0}, .058f, .058f), DARK);
		V q = p;
		q.y -= .72f;
		u(h, sph(q, .27f), STEEL); // spiked ball: spikes on the icosahedron's vertices
		const float A = .5257f, B = .8507f;
		V k = rx(q, .55f);
		for (int i = 0; i < 12; i++)
		{
			float s1 = i & 1 ? 1 : -1, s2 = i & 2 ? 1 : -1;
			V d = i < 4 ? V{0, s1 * A, s2 * B} : i < 8 ? V{s1 * A, s2 * B, 0} : V{s2 * B, 0, s1 * A};
			u(h, cap(k, d * .22f, d * .47f, .085f, .004f) * .85f, STEEL);
		}
		V c = q;
		c.y += .29f;
		u(h, tor(c, .075f, .045f), GOLD);
		V g = p;
		g.y += .76f;
		u(h, cyl(g, .27f, .075f + .010f * sinf(p.y * 52 + atan2f(p.z, p.x)), .01f), LEATHER);
		V e = p;
		e.y += 1.1f;
		u(h, sph(e, .105f), GOLD);
		V e2 = p;
		e2.y += .47f;
		u(h, tor(e2, .065f, .035f), GOLD);
	}
	else if (item == "shield")
	{
		V q = p;
		q.z += .38f * p.x * p.x + .06f * p.y * p.y;
		q		= q * (1 / .98f);
		float x = fabsf(q.x), y = q.y - .02f;
		float R = 1.5f, W = .74f;
		float s	   = y < .32f ? len2(x + R - W, y - .32f) - R : x - W;
		s		   = max(s, y - .82f - .10f * x * x * 0);
		float face = max(s, fabsf(q.z) - .05f) * .75f;
		u(h, face, PAINT);
		float rim = (len2(max(fabsf(s + .03f) - .045f, 0.f), max(fabsf(q.z - .02f) - .05f, 0.f)) - .022f) * .7f;
		u(h, rim, STEEL);
		V b = q - V{0, .12f, .03f};
		u(h, ell(b, {.2f, .2f, .15f}), GOLD);
		u(h, torz(b - V{0, 0, .03f}, .215f, .03f), DARK);
		for (int i = 0; i < 8; i++)
		{
			V r		= rz(b, i * PI / 4 + PI / 8);
			float d = max((fabsf(r.x) + (r.y - .46f) * .24f) * .95f, max(.15f - r.y, fabsf(r.z - .02f) - .02f));
			u(h, d * .7f, GOLD);
		}
		float sx[] = {-.60f, 0, .60f};
		for (float X : sx)
			u(h, sph(q - V{X, .77f, .075f}, .035f), GOLD);
		for (float X : {-.70f, .70f})
			u(h, sph(q - V{X, .2f, .075f}, .035f), GOLD);
		for (float X : {-.40f, .40f})
			u(h, sph(q - V{X, -.52f, .075f}, .035f), GOLD);
	}
	else if (item == "helm")
	{
		V q		   = p + V{0, .12f, 0};
		V c		   = q - V{0, .12f, 0};
		float dome = ell(c, {.52f, .68f, .58f});
		dome	   = max(dome, -c.y);
		u(h, dome, STEEL);
		u(h,
		  box(c - V{0, .36f, 0}, {.045f, .38f, .62f}, .02f) > 0
			  ? max(ell(c, {.56f, .73f, .63f}), max(fabsf(c.x) - .05f, -c.y))
			  : max(ell(c, {.56f, .73f, .63f}), max(fabsf(c.x) - .05f, -c.y)),
		  GOLD);
		float R	   = len2(c.x / .52f, c.z / .58f);
		float band = max((R - 1.08f) * .5f, fabsf(c.y) - .085f);
		u(h, band, GOLD);
		// skirt / cheeks, open at the front
		float sk = max((fabsf(R - 1.0f) - .05f) * .5f, max(c.y, -(c.y + .62f)));
		float fa = atan2f(c.x, c.z);
		sk		 = max(sk, (.40f + .25f * (c.y + .3f) - fabsf(fa)) * .45f);
		u(h, sk, STEEL);
		u(h, max(max(ell(c + V{0, .2f, 0}, {.46f, .7f, .44f}), c.y), -(c.y + .50f)), VOID);
		V n = c - V{0, -.2f, .60f};
		u(h, box(n, {.05f + .05f * cl(-n.y * 2), .22f, .03f}, .02f), GOLD);
		V k		 = c;
		k.x		 = fabsf(k.x);
		float ho = cap(k, {.48f, .18f, 0}, {.80f, .26f, 0}, .145f, .12f);
		ho		 = smin(ho, cap(k, {.80f, .26f, 0}, {.98f, .52f, .02f}, .12f, .08f), .06f);
		ho		 = smin(ho, cap(k, {.98f, .52f, .02f}, {.95f, .90f, .05f}, .08f, .008f), .05f);
		u(h, ho, HORN);
		u(h, cap(k, {.47f, .18f, 0}, {.56f, .2f, 0}, .17f, .165f), GOLD);
	}
	else if (item == "potion_red")
	{
		V b		= p + V{0, .28f, 0};
		float d = sph(b, .62f);
		d		= smin(d, cyl(p - V{0, .42f, 0}, .24f, .17f, .02f), .18f);
		d		= max(d, -(b.y + .55f));
		u(h, d, GLASSR);
		u(h, tor(p - V{0, .66f, 0}, .18f, .055f), GLASSR);
		u(h, cyl(p - V{0, .80f, 0}, .15f, .145f, .03f), CORK);
		u(h, tor(p - V{0, .36f, 0}, .185f, .035f), LEATHER);
	}
	else if (item == "potion_blue")
	{
		V b		= p + V{0, .1f, 0};
		float r = mix(.50f, .15f, ss(-.75f, .62f, b.y));
		float d = max((len2(b.x, b.z) - r) * .85f, fabsf(b.y) - .80f);
		d		= smin(d, tor(b + V{0, .72f, 0}, .40f, .09f), .08f);
		u(h, d, GLASSB);
		u(h, tor(b - V{0, .70f, 0}, .16f, .055f), GOLD);
		u(h, cyl(b - V{0, .80f, 0}, .07f, .13f, .02f), GOLD);
		u(h, sph(b - V{0, .95f, 0}, .13f), GEMB);
		u(h, tor(b + V{0, .80f, 0}, .45f, .055f), GOLD);
		u(h, tor(b - V{0, .26f, 0}, .235f, .035f), GOLD);
	}
	else if (item == "scroll")
	{
		p		= rx(p, -.42f);
		float R = len2(p.x, p.z), a = atan2f(p.z, p.x);
		float r	 = .27f + .012f * sinf(a * 3 + p.y * 2) + .02f * p.y * p.y;
		float d	 = max((R - r) * .8f, fabsf(p.y) - 1.02f - .02f * sinf(a * 5));
		float sp = R * 26 - a;
		float gr = (sp - 2 * PI * floorf(sp / (2 * PI))) / (2 * PI);
		if (R < .25f)
			d = max(d, -(max((.17f - fabsf(gr - .5f)) * -1.f / 26 * 2.5f, .90f - fabsf(p.y))));
		u(h, d * .8f, PARCH);
		V f = p - V{.18f, 0, .20f};
		u(h, box(ry(f, -.75f), {.13f, 1.0f, .015f}, .01f), PARCH);
		u(h, cyl(p, .10f, .305f, .02f), CLOTH);
		V s = ry(p, -.15f) - V{0, 0, .315f};
		u(h, ell(s, {.17f + .012f * sinf(atan2f(s.y, s.x) * 7), .17f, .055f}), WAX);
		V t = ry(p, -.15f) - V{.0f, 0, .29f};
		u(h, box(rz(t - V{.10f, -.28f, 0}, .3f), {.05f, .20f, .012f}, .005f), CLOTH);
		u(h, box(rz(t - V{-.08f, -.26f, 0}, -.35f), {.05f, .17f, .012f}, .005f), CLOTH);
	}
	else if (item == "tome")
	{
		u(h, box(p - V{.03f, 0, 0}, {.60f, .77f, .17f}, .01f), PAGES);
		for (float z : {-.2f, .2f})
			u(h, box(p - V{0, 0, z}, {.68f, .84f, .045f}, .03f), COVER);
		V s = p + V{.62f, 0, 0};
		s.x *= 1.3f;
		u(h, cyl(s, .84f, .235f, .03f) * .77f, COVER);
		for (float y : {-.5f, 0.f, .5f})
		{
			V r = s - V{0, y, 0};
			u(h, cyl(r, .045f, .265f, .02f) * .77f, GOLD);
		}
		V k{fabsf(p.x - .02f), fabsf(p.y), fabsf(p.z)};
		float c = max(box(k - V{.52f, .70f, .2f}, {.175f, .165f, .060f}, .02f), (1.22f - k.x - k.y) * .7f);
		if (p.x < 0)
			c = 1e9;
		u(h, c, GOLD);
		V g = p - V{.08f, 0, .24f};
		u(h, torz(g, .26f, .035f), GOLD);
		u(h, gemcut(g - V{0, 0, .02f}, .20f, .10f), GEMB);
		for (int i = 0; i < 4; i++)
		{
			V r = rz(g, i * PI / 2);
			u(h, ell(r - V{0, .38f, 0}, {.045f, .11f, .03f}), GOLD);
		}
		u(h, box(p - V{.68f, 0, 0}, {.035f, .10f, .25f}, .02f), GOLD);
	}
	else if (item == "ring")
	{
		V q		= p + V{0, .25f, 0};
		float R = len2(q.x, q.y);
		float d = len2((R - .62f) * 1.25f, q.z * .72f) - .105f - .03f * ss(-.1f, .6f, q.y);
		u(h, d * .75f, GOLD);
		V t = p - V{0, .46f, 0};
		V g = rx(t - V{0, .06f, .05f}, .85f); // stone leans toward the viewer
		u(h, cyl(t + V{0, .03f, 0}, .08f, .20f + .10f * cl(t.y * 4 + .5f), .02f) * .8f, GOLD);
		u(h, gemcut(g - V{0, 0, .10f}, .36f, .17f), GEMR);
		for (int i = 0; i < 4; i++)
		{
			V r = rz(g, i * PI / 2 + PI / 4);
			u(h, cap(r, {.24f, 0, -.12f}, {.33f, 0, .15f}, .04f, .05f), GOLD);
		}
		for (float s : {-1.f, 1.f})
		{
			V b = q - V{s * .33f, .56f, 0};
			u(h, sph(b, .13f), GOLD);
			u(h, sph(b - V{0, .03f, .08f}, .07f), GEMG);
		}
	}
	else if (item == "amulet")
	{
		// chain: links along a teardrop loop

		for (size_t i = 0; i < CH.size(); i++)
		{
			V q = rz(p - CH[i], -CA[i]);
			if (dot(q, q) > .05f)
			{
				u(h, len(q) - .09f, GOLD);
				continue;
			}
			if (i & 1)
			{
				V e{q.x * .68f, q.y, q.z};
				u(h, torz(e, .036f, .017f), GOLD);
			}
			else
			{
				V e{q.x * .68f, q.z, q.y};
				u(h, torz(e, .036f, .017f), GOLD);
			}
		}
		V b = ry(rx(p + V{0, .48f, 0}, .05f), .2f);
		u(h, torz(b - V{0, .46f, 0}, .07f, .028f), GOLD);
		u(h, max(ell(b, {.42f, .42f, .13f}), -b.z - .03f), GOLD);
		u(h, torz(b - V{0, 0, .03f}, .385f, .042f), GOLD);
		for (int i = 0; i < 8; i++)
		{
			V r = rz(b, i * PI / 4 + PI / 8);
			u(h, sph(r - V{0, .31f, .095f}, .05f), i & 1 ? GEMR : GOLD);
		}
		u(h, torz(b - V{0, 0, .12f}, .215f, .03f), GOLD);
		u(h, gemcut(b - V{0, 0, .12f}, .20f, .09f), GEMG);
	}
	else
	{ // pouch
		V q		   = p - V{-.1f, .08f, 0};
		float a	   = atan2f(q.z, q.x);
		float fold = .022f * sinf(a * 9) * ss(-.1f, .45f, q.y);
		float d	   = ell(q + V{0, .32f, 0}, {.62f, .52f, .48f}) - fold;
		d		   = smin(d, cyl(q - V{0, .22f, 0}, .22f, .17f) - fold, .32f);
		float fl   = (fabsf(len2(q.x, q.z) - (.15f + .75f * cl(q.y - .36f))) - .025f) * .6f - fold;
		fl		   = max(fl, max(.34f - q.y, q.y - .66f - .03f * sinf(a * 5)));
		d		   = smin(d, fl, .04f);
		u(h, d * .7f, LEATHER);
		u(h, tor(q - V{0, .36f, 0}, .20f, .042f), CLOTH);
		u(h, cap(q, {.08f, .36f, .2f}, {.2f, .08f, .40f}, .03f, .03f), CLOTH);
		u(h, sph(q - V{.2f, .07f, .41f}, .05f), GOLD);
		struct C
		{
			V c;
			float ax, az;
		};
		static const C cs[] = {{{.42f, -.72f, .42f}, 0, 0},
							   {{.46f, -.64f, .40f}, .06f, .05f},
							   {{.40f, -.56f, .42f}, -.05f, -.06f},
							   {{.72f, -.70f, .18f}, .1f, -.15f},
							   {{.02f, -.74f, .62f}, .1f, .05f},
							   {{.70f, -.46f, .34f}, 1.1f, .5f},
							   {{-.38f, -.74f, .56f}, .12f, -.1f}};
		for (auto& c : cs)
		{
			V r = rx(rz(p - c.c, c.az), c.ax);
			u(h, cyl(r, .036f, .19f, .012f), COIN);
		}
	}
	return h;
}

V nrm(V p)
{
	float e = .0012f;
	return norm({map(p + V{e, 0, 0}).d - map(p - V{e, 0, 0}).d,
				 map(p + V{0, e, 0}).d - map(p - V{0, e, 0}).d,
				 map(p + V{0, 0, e}).d - map(p - V{0, 0, e}).d});
}
V env(V r)
{
	float t = r.y * .75f - r.x * .45f + r.z * .25f;
	V c		= mix(V{.05f, .045f, .05f}, V{.30f, .28f, .30f}, ss(-.8f, .05f, t));
	c		= mix(c, V{1.0f, .97f, .92f}, ss(.12f, .75f, t));
	c		= c + V{.30f, .20f, .12f} * (ss(.35f, .95f, r.x) * .6f);
	return c;
}
const V Ldir = norm({-.55f, .75f, .62f});
V shade(V p, int m, float px, float py)
{
	V n = nrm(p), v{0, 0, 1}, o = loc(p);
	V al{.5f, .5f, .5f};
	float metal = 0, gl = 30, sp = .3f;
	bool glass = false, gem = false;
	float f = fbm(o * 7), ff = fbm(o * 22);
	switch (m)
	{
	case STEEL:
		al	  = {.78f, .81f, .88f};
		al	  = al * (.72f + .4f * fbm({o.x * 26, o.y * 4, o.z * 26}));
		metal = 1;
		gl	  = 50;
		sp	  = .9f;
		if (item == "axe")
		{
			float e = len2(fabsf(o.x) + .02f, o.y - .5f);
			al		= al * mix(.40f + .22f * f, .92f, ss(.55f, .585f, e + .02f * ff));
			sp		= .4f;
		}
		break;
	case DARK:
		al	  = {.42f, .41f, .44f};
		al	  = al * (.65f + .6f * ff);
		metal = .9f;
		gl	  = 30;
		sp	  = .5f;
		break;
	case GOLD:
		al	  = {1.0f, .72f, .27f};
		al	  = al * (.72f + .42f * ff);
		metal = 1;
		gl	  = 45;
		sp	  = .9f;
		break;
	case COIN:
		al	  = {1.0f, .76f, .26f};
		al	  = al * (.7f + .5f * ff);
		metal = .9f;
		gl	  = 30;
		sp	  = .8f;
		break;
	case WOOD:
	{
		float g = fbm({o.x * 28, o.y * 3, o.z * 28});
		al		= mix({.22f, .11f, .05f}, {.60f, .36f, .17f}, g);
		sp		= .2f;
		break;
	}
	case LEATHER:
		al = mix({.20f, .10f, .055f}, {.56f, .32f, .17f}, f * .6f + ff * .4f);
		sp = .18f;
		gl = 14;
		break;
	case COVER:
		al = mix({.24f, .05f, .05f}, {.52f, .13f, .10f}, f * .5f + ff * .5f);
		sp = .28f;
		gl = 18;
		break;
	case PARCH:
		al = mix({.62f, .46f, .26f}, {.98f, .87f, .62f}, ss(.2f, .65f, f));
		al = al * (1 - .35f * ss(.75f, 1.05f, fabsf(rx(o, -.42f).y)));
		sp = .05f;
		break;
	case PAGES:
	{
		al = V{.90f, .80f, .58f} * (.72f + .35f * (sinf(o.z * 150) * .5f + .5f));
		sp = .02f;
		break;
	}
	case CLOTH:
		al = {.62f, .09f, .08f};
		sp = .15f;
		gl = 12;
		break;
	case WAX:
	{
		al		= {.70f, .07f, .06f};
		V s		= ry(rx(o, -.42f), -.15f);
		float r = len2(s.x, s.y);
		if (r < .105f && r > .08f)
			al = al * .45f;
		if (r < .06f && (fabsf(s.x) < .015f || fabsf(s.y) < .015f))
			al = al * .45f;
		sp = .6f;
		gl = 30;
		break;
	}
	case CORK:
		al = mix({.40f, .25f, .13f}, {.76f, .55f, .33f}, ff);
		sp = .05f;
		break;
	case HORN:
	{
		float t = ss(.45f, 1.0f, fabsf(o.x) * .6f + o.y * .6f);
		al		= mix({.90f, .80f, .60f}, {.26f, .17f, .11f}, t);
		al		= al * (.75f + .4f * fbm({o.x * 24, o.y * 6, o.z * 9}));
		sp		= .4f;
		gl		= 30;
		break;
	}
	case PAINT:
	{
		bool q = (o.x > 0) != (o.y > .14f);
		al	   = q ? V{.11f, .20f, .52f} : V{.60f, .08f, .08f};
		al	   = al * (.72f + .5f * f);
		if (ff > .66f)
			al = mix(al, V{.45f, .40f, .36f}, .55f);
		sp = .35f;
		gl = 22;
		break;
	}
	case VOID:
		al = {.06f, .05f, .055f};
		sp = 0;
		break;
	case GEMR:
		al	= {.95f, .05f, .10f};
		gem = true;
		break;
	case GEMG:
		al	= {.05f, .80f, .28f};
		gem = true;
		break;
	case GEMB:
		al	= {.12f, .35f, 1.0f};
		gem = true;
		break;
	case GLASSR:
		al	  = {.88f, .05f, .06f};
		glass = true;
		break;
	case GLASSB:
		al	  = {.08f, .32f, .95f};
		glass = true;
		break;
	}
	// occlusion + shadow
	float ao = 0, s = 1;
	for (int i = 1; i <= 5; i++)
	{
		float hh = .035f * i * i * .6f;
		ao += (hh - map(p + n * hh).d) * s;
		s *= .6f;
	}
	ao		 = cl(1 - 2.0f * ao, .15f, 1);
	float sh = 1, t = .03f;
	for (int i = 0; i < 50 && t < 2; i++)
	{
		float d = map(p + Ldir * t + n * .01f).d;
		sh		= min(sh, 10 * d / t);
		if (sh < .01f)
			break;
		t += max(d * .8f, .012f);
	}
	sh		 = cl(sh);
	sh		 = mix(.22f, 1.f, sh);
	V r		 = n * (2 * dot(n, v)) - v;
	V hv	 = norm(Ldir + v);
	float nl = max(dot(n, Ldir), 0.f), nh = max(dot(n, hv), 0.f), fr = powf(1 - cl(n.z), 3);
	if (glass)
	{
		float lv   = m == GLASSR ? .02f : .28f;
		float y	   = p.y + .02f * sinf(p.x * 9);
		bool liq   = y < lv;
		float deep = cl(n.z);
		V L2	   = norm({.5f, -.65f, .55f});
		float ca   = powf(max(dot(n, L2), 0.f), 2.2f);
		V hot	   = m == GLASSR ? V{1.0f, .42f, .20f} : V{.35f, .85f, 1.0f};
		V c		   = liq ? al * (.20f + .42f * (1 - deep) + .25f * nl) + hot * (ca * .85f)
						 : mix(V{.20f, .23f, .25f}, V{.62f, .68f, .70f}, fr + .2f * nl);
		if (liq && lv - y < .045f)
			c = c * .6f + hot * .38f;
		if (liq)
		{
			float b = ns({p.x * 13, p.y * 13, 3});
			if (b > .80f)
				c = c + hot * .35f;
		}
		c = c * (1 - .55f * ss(.72f, 1.f, 1 - n.z));
		c = c + V{1, 1, 1} * (powf(nh, 120) * 1.3f + .35f * ss(.93f, .965f, dot(n, norm({-.62f, .42f, .66f})))) +
			env(r) * (.10f + .35f * fr);
		return c * mix(.55f, 1.f, ao);
	}
	if (gem)
	{
		float k		  = ss(-.4f, 1.f, dot(n, norm({.45f, -.55f, .7f})));
		V c			  = al * (.30f + .75f * k * k) + al * (.30f * nl);
		float sparkle = ns(o * 14 + n * 5);
		c			  = c * (.65f + .8f * sparkle) + V{1, 1, 1} * (powf(nh, 40) * .9f) + env(r) * .28f;
		return c * mix(.5f, 1.f, ao);
	}
	V dif = al * (V{1.18f, 1.10f, .98f} * (nl * sh) + V{.20f, .21f, .27f} * (ao * (.6f + .4f * n.y)) +
				  V{.16f, .10f, .07f} * (ao * max(n.x, 0.f)));
	V met = al * env(r) * (1.15f * ao * mix(.6f, 1.f, sh)) + al * (.28f * nl * sh) + al * (.05f);
	V c	  = mix(dif, met, metal);
	V sc  = metal > 0 ? mix(V{1, 1, 1}, al, .35f) : V{1, 1, 1};
	return c + sc * (sp * powf(nh, gl) * sh);
}
int main(int c, char** a)
{
	item  = a[1];
	int N = atoi(a[2]);
	if (item == "amulet")
	{
		auto P = [](float t) {
			float s = sinf(t);
			return V{.60f * s * (.72f - .28f * cosf(t + PI)), .44f + .50f * cosf(t) - .0f, 0};
		};
		// even arc-length spacing
		float acc = 0, st = .082f;
		V prev = P(PI * 0);
		int M  = 8000;
		for (int i = 0; i < M; i++)
		{
			float t = 2 * PI * i / M;
			V q		= P(t);
			acc += len(q - prev);
			prev = q;
			if (acc >= st)
			{
				acc = 0;
				V d = P(t + .01f) - P(t - .01f);
				CH.push_back(q);
				CA.push_back(atan2f(d.y, d.x));
			}
		}
	}
	std::vector<unsigned char> img(N * N * 4, 0);
	int T = 8;
	std::vector<std::thread> th;
	const float S = 1.06f;
	for (int k = 0; k < T; k++)
		th.emplace_back([&, k] {
			for (int y = k; y < N; y += T)
				for (int x = 0; x < N; x++)
				{
					V p{((x + .5f) / N * 2 - 1) * S, (1 - (y + .5f) / N * 2) * S, 2.2f};
					H h{};
					bool hit = false;
					for (int i = 0; i < 260 && p.z > -2.2f; i++)
					{
						h = map(p);
						if (h.d < .0008f)
						{
							hit = true;
							break;
						}
						p.z -= max(h.d * .7f, .0006f);
					}
					if (!hit)
						continue;
					V q			= shade(p, h.m, p.x, p.y);
					float cc[3] = {q.x, q.y, q.z};
					for (int i = 0; i < 3; i++)
					{
						float z					 = max(cc[i], 0.f);
						z						 = z < .75f ? z : .75f + .25f * (1 - expf(-(z - .75f) * 4));
						img[(y * N + x) * 4 + i] = 255 * powf(cl(z), .80f);
					}
					img[(y * N + x) * 4 + 3] = 255;
				}
		});
	for (auto& t : th)
		t.join();
	FILE* f = fopen(a[3], "wb");
	fwrite(img.data(), 1, img.size(), f);
	fclose(f);
}

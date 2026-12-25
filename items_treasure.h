// Jewellery, gems, coin and containers.
#pragma once
#include "sdf.h"
V ringplain_at(V p)
{
	return ry(rx(p, .55f), .5f);
}
void ringplain(V p, H& h)
{
	float R = len2(p.x, p.y);
	u(h, len2((R - .70f) * 1.2f, max(fabsf(p.z) - .13f, 0.f)) - .075f, GOLD);
	float a = atan2f(p.y, p.x) * 9;
	float g = fabsf(sinf(a)) * .06f - .03f;
	u(h, max(fabsf(p.z - g) - .022f, fabsf(R - .767f) - .012f) * .8f, FLAME);
}
V crown_at(V p)
{
	return rx(p, -.30f);
}
void crown(V p, H& h)
{
	float R = len2(p.x, p.z), a = atan2f(p.x, p.z), s = 2 * PI / 8, k = a - s * floorf(a / s + .5f),
		  r	  = .68f + .10f * cl(p.y + .4f);
	float top = -.05f + .52f * powf(1 - fabsf(k) / (s / 2), 1.3f);
	u(h, max(fabsf(R - r) - .035f, max((p.y - top) * .55f, -(p.y + .52f))) * .7f, GOLD);
	V q{sinf(k) * R, p.y, cosf(k) * R};
	u(h, sph(q - V{0, .52f, .775f}, .075f), GOLD);
	u(h, ell(q - V{0, -.30f, .74f}, {.085f, .10f, .06f}), int(floorf(a / s + .5f)) & 1 ? GEMC : GEMR);
	V q2	 = q;
	float k2 = s / 2 - fabsf(k);
	q2		 = {sinf(k2) * R, p.y, cosf(k2) * R};
	u(h, sph(q2 - V{0, -.30f, .73f}, .04f), FOAM);
	for (float y : {-.12f, -.48f})
	{
		V t = p;
		t.y -= y;
		u(h, tor(t, .72f, .045f), GOLD);
	}
	u(h, ell(p + V{0, .12f, 0}, {.62f, .42f, .62f}), CLOTH);
}
V gem_at(V p)
{
	return ry(rx(p, .45f), .35f);
}
void gem_round(V p, H& h)
{
	u(h, gemcut(p, .84f, .28f), GEMX);
}
void gem_step(V p, H& h)
{ // emerald cut
	float x = fabsf(p.x), y = fabsf(p.y), e = max(max(x - .58f, y - .80f), (x + y - 1.16f) * .707f), d = p.z - .24f;
	d = max(d, e * .55f + p.z * .83f - .05f);
	d = max(d, e * .82f + p.z * .57f);
	d = max(d, e * .75f - p.z * .66f);
	u(h, d, GEMX);
}
V gem_side_at(V p)
{
	return ry(rx(p, -.30f), .2f);
}
void gem_side(V p, H& h)
{
	u(h, gemcut(V{p.x, -p.z, p.y - .22f}, .92f, .32f), GEMX);
}
void crystals(V p, H& h)
{
	auto pr = [&](V b, float az, float ax, float r, float len) {
		V q		= rx(rz(p - b, az), ax);
		float a = atan2f(q.z, q.x) + az * 3, s = PI / 3;
		a -= s * floorf(a / s + .5f);
		float R = len2(q.x, q.z) * cosf(a);
		u(h, max(max(R - r, R * .8f + (q.y - len) * .6f), -q.y) * .9f, GEMX);
	};
	pr({0, -.55f, 0}, 0, .1f, .24f, 1.45f);
	pr({.18f, -.55f, .12f}, .42f, .1f, .18f, 1.12f);
	pr({-.2f, -.55f, .1f}, -.45f, .1f, .19f, 1.05f);
	pr({.3f, -.55f, .2f}, .95f, -.1f, .13f, .72f);
	pr({-.3f, -.55f, .2f}, -1.0f, .1f, .13f, .70f);
	pr({.03f, -.55f, .3f}, .1f, -.35f, .15f, .72f);
	u(h, (ell(p + V{0, .66f, 0}, {.66f, .24f, .45f}) + .07f * ns(p * 7.f)) * .8f, DARK);
}
V pile_at(V p)
{
	return rx(p, -.45f);
}
void coins(V p, H& h)
{
	for (int i = 0; i < 34; i++)
	{
		float lay = i < 15	 ? 0
					: i < 26 ? 1
					: i < 32 ? 2
							 : 3,
			  n	  = lay == 0   ? 15
					: lay == 1 ? 11
					: lay == 2 ? 6
							   : 2,
			  a = i * 2 * PI / n + lay, R = (.72f - .21f * lay) * (.85f + .25f * h3(i, 1, 2));
		V c{cosf(a) * R, -.50f + .19f * lay + .06f * h3(i, 5, 2), sinf(a) * R * .8f}, q = p - c;
		if (dot(q, q) > .16f)
		{
			u(h, len(q) - .27f, COIN);
			continue;
		}
		q = rx(rz(q, (h3(i, 2, 7) - .5f) * 1.1f + cosf(a) * .3f), (h3(i, 4, 4) - .5f) * 1.0f - sinf(a) * .3f);
		u(h, max(cyl(q, .034f, .20f, .012f), -(cyl(q - V{0, .034f, 0}, .012f, .145f))), COIN);
	}
	u(h, ell(p + V{0, .55f, 0}, {.66f, .42f, .52f}), COIN);
	u(h, gemcut(ry(rx(p - V{.30f, -.12f, .50f}, -.3f), .3f), .13f, .06f), GEMR);
	u(h, gemcut(rx(p - V{-.36f, -.18f, .52f}, -.4f), .12f, .05f), GEMG);
}
V ingots_at(V p)
{
	return ry(rx(p, -.50f), .55f);
}
void ingots(V p, H& h)
{
	for (int i = 0; i < 3; i++)
	{
		V q = p - (i == 0 ? V{-.36f, -.32f, 0} : i == 1 ? V{.36f, -.32f, 0} : V{0, .11f, 0});
		if (i == 2)
			q = ry(q, .12f);
		float s = 1 + .55f * (q.y + .2f);
		V k{q.x * s, q.y, q.z * (1 + .22f * (q.y + .2f))};
		float d = box(k, {.33f, .20f, .78f}, .035f);
		d		= max(d, -box(q - V{0, .20f, 0}, {.13f, .025f, .48f}, .01f));
		u(h, d * .8f, GOLD);
	}
}
V chest_at(V p)
{
	return ry(rx(p, -.38f), .50f);
}
void chest(V p, H& h)
{
	float x = fabsf(p.x);
	u(h, box(p + V{0, .34f, 0}, {.74f, .30f, .46f}, .02f), PLANK);
	V q		= p + V{0, .0f, 0};
	float l = max(max(len2(q.y * 1.15f, q.z) - .47f, x - .74f), -q.y);
	u(h, l * .85f, PLANK);
	for (float X : {.0f, .64f})
	{
		float bx = fabsf(x - X) - .065f;
		u(h, max(max(len2(q.y * 1.15f, q.z) - .50f, bx), -q.y) * .85f, DARK);
		u(h, box(V{x - X, p.y + .34f, p.z}, {.065f, .32f, .49f}, .02f), DARK);
	}
	u(h, box(p + V{0, .03f, 0}, {.76f, .035f, .49f}, .015f), DARK);
	u(h, box(p + V{0, .62f, 0}, {.76f, .04f, .49f}, .015f), DARK);
	u(h, box(p - V{0, -.08f, .50f}, {.13f, .16f, .04f}, .03f), GOLD);
	u(h, max(sph(p - V{0, -.06f, .55f}, .045f), -1.f), VOID);
	u(h, box(p - V{0, -.14f, .545f}, {.016f, .06f, .02f}), VOID);
	for (float X : {-.64f, .64f})
		for (float y : {-.16f, -.50f})
			u(h, sph(p - V{X, y, .50f}, .038f), GOLD);
}
V egg_at(V p)
{
	return rz(p, .16f);
}
void dragon_egg(V p, H& h)
{
	V q		= p;
	float s = 1 - .16f * p.y;
	q.x /= s;
	q.z /= s;
	float d = ell(q, {.62f, .86f, .62f});
	if (d > .12f)
	{
		u(h, d * .8f, TINT);
		return;
	}
	float v = asinf(cl(p.y / .87f, -1, 1)) * 5.2f, row = floorf(v),
		  a = atan2f(p.x, p.z) * 14 / (2 * PI) + .5f * fmodf(row + 20, 2.f), fx = a - floorf(a) - .5f, fy = v - row;
	float e = 1 - cl(len2(fx * 1.7f, fy * .9f));
	u(h, (d - .075f * e) * .55f, e > .10f ? TINT : GOLD);
}
V key_at(V p)
{
	return ry(rz(p, PI / 4), .15f);
}
void key(V p, H& h)
{
	V b = p - V{0, .72f, 0};
	for (int i = 0; i < 3; i++)
	{
		V r = rz(b, (i - 1) * 1.75f);
		u(h, torz(r - V{0, .22f, 0}, .19f, .062f), GOLD);
	}
	u(h, sph(b, .11f), GOLD);
	u(h, cap(p, {0, .7f, 0}, {0, -1.1f, 0}, .072f, .066f), GOLD);
	for (float y : {.42f, .30f, -1.10f})
	{
		V t = p;
		t.y -= y;
		u(h, tor(t, .07f, .045f), GOLD);
	}
	V t		= p + V{-.18f, .82f, 0};
	float d = box(t, {.20f, .20f, .045f}, .015f);
	d		= max(d, -box(t - V{.08f, .0f, 0}, {.16f, .045f, .2f}));
	d		= max(d, -box(t - V{-.02f, .12f, 0}, {.03f, .05f, .2f}));
	u(h, d, GOLD);
}

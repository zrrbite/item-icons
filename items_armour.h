// Armour and clothing.
#pragma once
#include "sdf.h"
V front(V p)
{
	return ry(rx(p, -.15f), .35f);
}
V straight(V p)
{
	return rx(p, -.12f);
}
void buckler(V p, H& h)
{
	float r = len2(p.x, p.y);
	V q		= p;
	q.z += .28f * r * r;
	u(h, max(r - .82f, fabsf(q.z) - .05f) * .8f, PLANK);
	u(h, (len2(max(fabsf(r - .83f) - .05f, 0.f), max(fabsf(q.z) - .06f, 0.f)) - .03f) * .8f, DARK);
	u(h, ell(q, {.25f, .25f, .22f}), STEEL);
	u(h, torz(q - V{0, 0, .05f}, .27f, .045f), DARK);
	for (int i = 0; i < 4; i++)
	{
		V k = rz(q, i * PI / 2 + PI / 4);
		u(h, box(k - V{0, .53f, .05f}, {.055f, .27f, .025f}, .015f) * .8f, DARK);
		for (float y : {.42f, .66f})
			u(h, sph(k - V{0, y, .085f}, .032f), GOLD);
	}
	for (int i = 0; i < 12; i++)
	{
		V k = rz(q, i * PI / 6);
		u(h, sph(k - V{0, .83f, .09f}, .032f), GOLD);
	}
}
void great_helm(V p, H& h)
{
	float R = len2(p.x, p.z * .92f), r = .56f - .10f * cl(p.y - .1f) - .03f * cl(-p.y), a = atan2f(p.x, p.z), s = a * r;
	float body = max(R - r, fabsf(p.y + .02f) - .74f);
	body	   = max(body, (R * .5f + p.y - .92f) * .85f);
	u(h, body * .9f, STEEL);
	auto band = [&](float region, float t) {
		return max(max(R - r - t, r - R), region) * .8f;
	};
	u(h, band(max(fabsf(s) - .055f, fabsf(p.y + .02f) - .72f), .045f), GOLD);
	u(h, band(max(fabsf(p.y - .20f) - .10f, fabsf(s) - .74f), .035f), GOLD);
	u(h, band(max(fabsf(p.y - .20f) - .032f, fabsf(fabsf(s) - .32f) - .22f), .05f), VOID);
	u(h, band(fabsf(p.y + .72f) - .04f, .04f), DARK);
	u(h, band(fabsf(p.y - .62f) - .03f, .035f), DARK);
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			u(h, band(len2(fabsf(s) - .18f - .13f * i, p.y + .16f + .15f * j) - .034f, .012f), VOID);
}
void cuirass(V p, H& h)
{
	float x = fabsf(p.x);
	float d = smin(ell(p - V{0, .20f, 0}, {.60f, .56f, .40f}), ell(p + V{0, .35f, 0}, {.46f, .55f, .34f}), .18f);
	d		= smin(d, ell(V{x, p.y, p.z} - V{.23f, .22f, .16f}, {.30f, .28f, .26f}), .12f);
	d		= max(d, -sph(p - V{0, .78f, .10f}, .27f));
	d		= max(d, -(p.y + .62f));
	u(h, d * .9f, STEEL);
	u(h, sph(p - V{0, .62f, -.05f}, .22f), VOID);
	u(h, box(V{p.x, p.y, p.z} - V{0, -.05f, .40f}, {.025f, .42f, .06f}, .02f), GOLD);
	V n		 = p - V{0, .74f, .12f};
	float nk = max(fabsf(len(n) - .29f) - .03f, d - .05f);
	u(h, nk * .8f, GOLD);
	for (int i = 0; i < 3; i++)
	{
		V q{x - .60f - .05f * i, p.y - .46f + .15f * i, p.z};
		float e = ell(q, {.25f, .20f, .27f});
		e		= max(e, -(q.y + .06f));
		u(h, e * .9f, i == 0 ? GOLD : STEEL);
		float w = .47f + .045f * i, y = p.y + .60f + .13f * i;
		float f = max(fabsf(len2(p.x, p.z * 1.3f) - w) - .035f, fabsf(y) - .075f);
		u(h, f * .7f, i % 2 ? STEEL : DARK);
	}
	u(h, max(fabsf(len2(p.x, p.z * 1.3f) - .49f) - .045f, fabsf(p.y + .53f) - .035f) * .7f, GOLD);
}
// One garment for mail, leather and robes.
void tunic(V p, H& h, int m, float bottom, float flare, float cuff)
{
	float x = fabsf(p.x), w = .43f + flare * cl((.1f - p.y) / 1.0f), dz = .27f + flare * .3f * cl((.1f - p.y));
	float fold = .02f * flare * 8 * sinf(p.x * 17) * cl(-p.y + .1f) * .5f;
	float d	   = (len2(p.x / w, p.z / dz) - 1) * dz * .85f - fold;
	d		   = max(d, fabsf(p.y - (.62f + bottom) / 2) - (.62f - bottom) / 2);
	V q{x, p.y, p.z};
	d		 = smin(d, cap(q, {.10f, .46f, 0}, {.40f, .42f, 0}, .20f, .20f), .12f);
	float sl = cap(q, {.44f, .40f, 0}, {.80f, -.02f - cuff * .5f, 0}, .19f, .16f + cuff * .4f);
	V e		 = q - V{.80f, -.02f - cuff * .5f, 0};
	V dir	 = norm({.36f, -.42f - cuff * .5f, 0});
	sl		 = max(sl, dot(e, dir));
	d		 = smin(d, sl, .05f);
	V n		 = p - V{0, .72f, .10f};
	d		 = max(d, -sph(n, .22f));
	u(h, d * .8f, m);
	u(h, sph(p - V{0, .52f, -.04f}, .20f), VOID);
	int trim = m == MAIL ? DARK : m == LEATHER ? TINT2 : GOLD;
	u(h, max(fabsf(len(n) - .235f) - .03f, d - .025f) * .8f, trim);
	u(h, max(sl - .022f, fabsf(dot(e, dir) + .035f) - .035f) * .8f, trim);
	if (m != MAIL)
		u(h, max(d - .022f, p.y - bottom - .065f) * .8f, trim);
	u(h, max(d - .03f, fabsf(p.y + .12f) - .055f) * .8f, m == LEATHER ? DARK : LEATHER);
	u(h, box(p - V{0, -.12f, dz * 1.0f + .04f}, {.09f, .085f, .03f}, .02f), GOLD);
	if (m == LEATHER)
		for (int i = -2; i <= 2; i++)
			for (int j = 0; j < 5; j++)
			{
				float X = i * .16f, Y = .32f - j * .2f;
				if (j == 2)
					continue;
				float k = 1 - X * X / (w * w);
				u(h, sph(p - V{X, Y, dz * sqrtf(max(k, 0.f))}, .034f), STEEL);
			}
	if (m == TINT)
		u(h, max(d - .02f, max(fabsf(p.x) - .05f, p.y + .16f)) * .8f, GOLD);
}
void chainmail(V p, H& h)
{
	tunic(p, h, MAIL, -.74f, .06f, 0);
}
void leather_armor(V p, H& h)
{
	tunic(p, h, LEATHER, -.66f, .08f, -.1f);
}
V robe_at(V p)
{
	return straight(p * 1.07f);
}
void robe(V p, H& h)
{
	tunic(p + V{0, -.22f, 0}, h, TINT, -1.14f, .24f, .28f);
}
void cloak(V p, H& h)
{
	float y = p.y, w = mix(.24f, .78f, ss(.62f, -1.0f, y)), k = p.x / w;
	float z = .30f * (1 - k * k) + .055f * sinf(k * 13) * ss(.6f, -.5f, y);
	float d =
		max(max(fabsf(p.z - z) - .045f, (fabsf(p.x) - w) * .9f), max(y - .55f, -(y + .90f + .03f * sinf(k * 13)))) *
		.55f;
	u(h, d, TINT);
	u(h, max(max(d - .012f, fabsf(fabsf(p.x) - .055f - .05f * cl(.4f - y)) - .022f), y - .42f) * .8f, GOLD);
	u(h, max(d - .012f, y + .83f) * .8f, GOLD);
	V q		 = p - V{0, .58f, .10f};
	float hd = ell(q, {.33f, .40f, .34f});
	hd		 = smin(hd, cap(p, {-.27f, .30f, .1f}, {.27f, .30f, .1f}, .16f, .16f), .15f);
	hd		 = max(hd, -ell(q - V{0, -.02f, .26f}, {.21f, .29f, .28f}));
	u(h, hd * .8f, TINT);
	u(h, ell(q - V{0, -.02f, .08f}, {.215f, .29f, .18f}), VOID);
	u(h, sph(p - V{0, .26f, .30f}, .075f), GOLD);
	u(h, sph(p - V{0, .26f, .36f}, .045f), GEMC);
}
V boots_at(V p)
{
	return ry(rx(p, -.22f), .35f);
}
void boots(V p, H& h)
{
	for (int i = 0; i < 2; i++)
	{
		V q		= p - (i ? V{-.38f, .10f, -.45f} : V{.02f, -.08f, .1f});
		float d = cap(q, {-.06f, .72f, 0}, {0, -.55f, 0}, .27f, .19f);
		d		= smin(d, cap(q, {.02f, -.58f, 0}, {.42f, -.64f, 0}, .20f, .16f), .14f);
		d		= max(max(d, q.y - .68f), -(q.y + .74f));
		u(h, d * .9f, LEATHER);
		u(h, max(max(d - .03f, q.y + .70f), -(q.y + .80f)) * .8f, DARK);
		u(h, max(d - .04f, fabsf(q.y - .58f) - .13f) * .8f, TINT);
		u(h, cyl(q - V{-.06f, .715f, 0}, .012f, .21f), VOID);
		for (float y : {-.34f, .10f})
		{
			u(h, max(d - .025f, fabsf(q.y - y) - .04f) * .8f, DARK);
			u(h, box(q - V{.10f, y, .20f}, {.055f, .06f, .05f}, .02f), GOLD);
		}
	}
}
V gauntlet_at(V p)
{
	return ry(rz(p, .35f), -.25f);
}
void gauntlet(V p, H& h)
{
	float R = len2(p.x, p.z * 1.25f), r = .22f + .24f * cl((-.22f - p.y) / .62f);
	u(h, max(R - r, fabsf(p.y + .54f) - .33f) * .75f, STEEL);
	u(h, max(R - r - .03f, fabsf(p.y + .83f) - .045f) * .75f, GOLD);
	u(h, max(R - r - .03f, fabsf(p.y + .24f) - .04f) * .75f, GOLD);
	u(h, box(p - V{0, .08f, 0}, {.29f, .27f, .15f}, .09f), STEEL);
	u(h, box(p - V{0, .02f, .12f}, {.21f, .17f, .07f}, .05f), DARK);
	const float L[] = {.72f, .86f, .90f, .76f};
	for (int i = 0; i < 4; i++)
	{
		float X = -.225f + .15f * i, X2 = X * 1.25f, m = mix(.34f, L[i], .5f);
		V a{X, .32f, .02f}, b{(X + X2) / 2, m, .07f}, c{X2, L[i], .02f};
		u(h, cap(p, a, b, .082f, .076f), STEEL);
		u(h, cap(p, b, c, .070f, .055f), STEEL);
		u(h, sph(p - a - V{0, 0, .05f}, .075f), GOLD);
		u(h, sph(p - b - V{0, 0, .02f}, .072f), DARK);
	}
	u(h, cap(p, {.24f, -.02f, .04f}, {.45f, .20f, .10f}, .10f, .085f), STEEL);
	u(h, cap(p, {.45f, .20f, .10f}, {.50f, .42f, .08f}, .078f, .06f), STEEL);
}
V bracers_at(V p)
{
	return rx(p, -.35f);
}
void bracers(V p, H& h)
{
	for (int i = 0; i < 2; i++)
	{
		V q		= rz(p - (i ? V{-.42f, .16f, -.35f} : V{.36f, -.12f, .2f}), i ? -.18f : .22f);
		float R = len2(q.x, q.z), r = .36f + .10f * q.y;
		u(h, max(R - r, fabsf(q.y) - .60f) * .9f, LEATHER);
		u(h, cyl(q - V{0, .60f, 0}, .012f, .35f), VOID);
		for (float y : {-.56f, .56f})
			u(h, max(max(R - r - .04f, r - .03f - R), fabsf(q.y - y) - .055f) * .8f, GOLD);
		float a = atan2f(q.x, q.z);
		u(h, max(max(R - r - .035f, r - R), (fabsf(a * r) * 1.0f + fabsf(q.y) * .55f - .27f)) * .8f, DARK);
		u(h, sph(q - V{0, 0, r + .02f}, .085f), GEMC);
	}
}
V belt_at(V p)
{
	return rx(p, -.62f);
}
void belt(V p, H& h)
{
	float R = len2(p.x, p.z * 1.15f), a = atan2f(p.x, p.z);
	u(h, max(fabsf(R - .84f) - .035f, fabsf(p.y) - .15f) * .85f, LEATHER);
	u(h, max(fabsf(R - .84f) - .045f, fabsf(fabsf(p.y) - .13f) - .018f) * .85f, TINT2);
	V q		= p - V{0, 0, .75f};
	float f = max(box(q, {.24f, .24f, .05f}, .04f), -box(q, {.13f, .13f, .2f}, .02f));
	u(h, f, GOLD);
	u(h, cap(q, {-.15f, 0, .04f}, {.18f, 0, .05f}, .03f, .025f), GOLD);
	float s = PI / 8, k = a - s * floorf(a / s + .5f);
	if (fabsf(a) > .35f)
		u(h, len({k * .84f, p.y, (R - .88f)}) - .042f, SILVER);
	u(h, cap(p, {-.60f, -.05f, .52f}, {-.68f, -.42f, .56f}, .045f, .04f), LEATHER);
	u(h, sph(p - V{-.69f, -.46f, .57f}, .06f), GOLD);
}

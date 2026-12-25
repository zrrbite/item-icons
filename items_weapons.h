// Weapons and tools. Long items lie along y, tip up.
#pragma once
#include "sdf.h"
V diag(V p)
{
	return ry(rz(p, PI / 4), .3f);
}
V diag_flat(V p)
{
	return rz(p, PI / 4);
}
// Diamond-section blade from y0 to a point at y1, w0 wide at the base and w1 near the tip.
float blade(V p, float y0, float y1, float w0, float w1, float t, float slope)
{
	float w = max(mix(w0, w1, cl((p.y - y0) / (y1 - y0))), .004f), L = len2(w, t);
	float d = (fabsf(p.x) * t + fabsf(p.z) * w - w * t) / L;
	d		= max(d, y0 - p.y);
	return max(d, (fabsf(p.x) + (p.y - y1) * slope) * .9f);
}
float grip(V p, float y, float h, float r)
{
	p.y -= y;
	return cyl(p, h, r + .009f * sinf(p.y * 56 + atan2f(p.z, p.x)), .01f);
}
float ringat(V p, float y, float R, float r)
{
	p.y -= y;
	return tor(p, R, r);
}
void dagger(V p, H& h)
{
	u(h, blade(p, -.22f, 1.02f, .17f, .11f, .055f, .30f), STEEL);
	V g = p + V{0, .26f, 0};
	u(h, box(g, {.30f, .055f, .075f}, .03f), GOLD);
	for (float s : {-1.f, 1.f})
		u(h, sph(g - V{s * .31f, 0, 0}, .085f), GOLD);
	u(h, grip(p, -.58f, .29f, .085f), LEATHER);
	u(h, ell(p + V{0, .95f, 0}, {.14f, .12f, .11f}), GOLD);
	u(h, sph(p + V{0, .95f, -.09f}, .06f), GEMC);
}
void greatsword(V p, H& h)
{
	V b		   = p;
	float wave = .022f * sinf(p.y * 17);
	b.x -= wave;
	u(h, blade(b, -.45f, 1.36f, .125f, .10f, .045f, .5f), STEEL);
	V g = p + V{0, .48f, 0};
	u(h, box(g, {.42f, .05f, .06f}, .03f), DARK);
	for (float s : {-1.f, 1.f})
	{
		u(h, torz(g - V{s * .44f, 0, 0}, .055f, .03f), DARK);
		u(h, cap(p, {s * .10f, -.24f, 0}, {s * .24f, -.14f, 0}, .035f, .01f), STEEL);
	}
	u(h, grip(p, -.84f, .33f, .058f), LEATHER);
	u(h, ringat(p, -.84f, .06f, .03f), GOLD);
	u(h, sph(p + V{0, 1.22f, 0}, .10f), DARK);
}
V scimitar_at(V p)
{
	return diag_flat(p * 1.2f + V{-.20f, .25f, 0}) + V{.12f, 0, 0};
}
V katana_at(V p)
{
	return diag(p * 1.07f + V{.03f, .05f, 0});
}
void scimitar(V p, H& h)
{
	V b		= p;
	float y = p.y + .5f;
	b.x += .30f * y * y - .16f * y;
	float w = .085f + .075f * ss(-.2f, .75f, p.y), L = len2(w, .04f);
	float d = (fabsf(b.x) * .04f + fabsf(b.z) * w - w * .04f) / L;
	d		= max(d, -(p.y + .5f));
	d		= max(d, (b.x * .75f + (p.y - 1.05f) * .55f + .0f) * .8f);
	d		= max(d, p.y - 1.2f);
	u(h, d * .75f, STEEL);
	V g = p + V{0, .53f, 0};
	u(h, box(g, {.25f, .05f, .06f}, .03f), GOLD);
	u(h, cap(g, {.25f, 0, 0}, {.33f, .12f, 0}, .05f, .03f), GOLD);
	u(h, cap(g, {-.25f, 0, 0}, {-.33f, -.12f, 0}, .05f, .03f), GOLD);
	V k = p;
	k.x -= .25f * (p.y + .55f) * (p.y + .55f);
	u(h, grip(k, -.80f, .25f, .066f), LEATHER);
	u(h, cap(p, {.07f, -1.07f, 0}, {.17f, -1.12f, 0}, .09f, .07f), GOLD);
}
void katana(V p, H& h)
{
	V b = p;
	b.x += .10f * (p.y + .5f) * (p.y + .5f) - .05f;
	u(h, blade(b - V{.05f, 0, 0}, -.42f, 1.34f, .075f, .062f, .035f, .8f) * .9f, STEEL);
	u(h, cyl(p + V{0, .45f, 0}, .03f, .17f, .015f), GOLD);
	V k = p + V{0, .84f, 0};
	u(h, cyl(k, .36f, .062f, .02f), DARK);
	float a = fabsf(sinf(p.y * 21));
	u(h, max(cyl(k, .35f, .076f, .02f), .25f - fabsf(fabsf(p.x) * 13 - a) > 0 ? -1.f : .012f), TINT2);
	u(h, cyl(p + V{0, 1.21f, 0}, .04f, .075f, .02f), GOLD);
}
void spear(V p, H& h)
{
	u(h, cap(p, {0, -1.36f, 0}, {0, .62f, 0}, .045f, .045f), WOOD);
	float s = cl((p.y - .60f) / .80f), w = max(.17f * sinf(PI * powf(s, .62f)), .02f), L = len2(w, .05f);
	float d = (fabsf(p.x) * .05f + fabsf(p.z) * w - w * .05f) / L;
	d		= max(d, fabsf(p.y - 1.0f) - .40f);
	u(h, d * .7f, STEEL);
	u(h, cap(p, {0, .42f, 0}, {0, .68f, 0}, .075f, .05f), DARK);
	u(h, ringat(p, .42f, .07f, .028f), GOLD);
	float a = atan2f(p.z, p.x);
	u(h, (ell(p - V{0, .27f, 0}, {.12f, .20f, .12f}) + .015f * sinf(a * 7)) * .8f, TINT2);
	u(h, grip(p, -.35f, .22f, .056f), LEATHER);
	u(h, cap(p, {0, -1.38f, 0}, {0, -1.25f, 0}, .03f, .06f), DARK);
}
void halberd(V p, H& h)
{
	u(h, cap(p, {0, -1.36f, 0}, {0, .8f, 0}, .046f, .046f), WOOD);
	u(h, blade(p, .70f, 1.40f, .075f, .06f, .045f, .28f), STEEL);
	V q		= p - V{0, .48f, 0};
	float x = q.x, d = len2(x + .02f, q.y) - .56f;
	d = max(d, (fabsf(q.y) - (.13f + 1.2f * x * x)) * .6f);
	d = max(d, -x);
	d = max(d, (fabsf(q.z) - mix(.075f, .004f, cl(x / .55f))) * .95f);
	u(h, d, EDGE);
	u(h, cap(q, {-.05f, .02f, 0}, {-.40f, -.10f, 0}, .085f, .006f) * .9f, STEEL);
	u(h, cyl(q, .24f, .08f, .02f), DARK);
	for (float y : {-.24f, .24f})
		u(h, ringat(q, y, .065f, .026f), GOLD);
	u(h, cap(p, {0, -1.38f, 0}, {0, -1.22f, 0}, .03f, .06f), DARK);
}
void warhammer(V p, H& h)
{
	u(h, cap(p, {0, -1.15f, 0}, {0, .85f, 0}, .062f, .055f), WOOD);
	V q = p - V{0, .60f, 0};
	u(h, box(q - V{.27f, 0, 0}, {.20f, .23f, .20f}, .05f), DARK);
	u(h, box(q, {.18f, .16f, .15f}, .03f), STEEL);
	u(h, box(q - V{.10f, 0, 0}, {.03f, .20f, .185f}, .02f), GOLD);
	float k = cap(q, {-.15f, .03f, 0}, {-.56f, -.06f, 0}, .14f, .01f);
	u(h, k, STEEL);
	u(h, cap(q, {0, .1f, 0}, {0, .36f, 0}, .08f, .008f), STEEL);
	u(h, grip(p, -.80f, .27f, .076f), LEATHER);
	u(h, sph(p + V{0, 1.16f, 0}, .10f), DARK);
	u(h, ringat(p, -.50f, .072f, .03f), GOLD);
}
void club(V p, H& h)
{
	float n = .035f * ns(p * 5.f);
	float d = cap(p, {0, -.95f, 0}, {0, .65f, 0}, .085f, .27f);
	u(h, (d + n) * .85f, WOOD);
	for (int i = 0; i < 15; i++)
	{
		float a = i * 2.4f, y = .02f + i * .055f, r = mix(.085f, .27f, (y + .95f) / 1.6f);
		V c{cosf(a) * r, y, sinf(a) * r}, n2 = norm({c.x, 0, c.z});
		u(h, cap(p, c - n2 * .03f, c + n2 * .10f, .05f, .006f), STEEL);
	}
	u(h, grip(p, -.72f, .22f, .125f), LEATHER);
}
void staff(V p, H& h)
{
	V q = p;
	q.x += .035f * sinf(p.y * 4.5f);
	u(h, (cap(q, {0, -1.36f, 0}, {0, .72f, 0}, .042f, .070f) - .02f * ns(p * 8.f)) * .8f, WOOD);
	V c = p - V{0, 1.0f, 0};
	u(h, sph(c, .185f), CRYSTAL);
	for (int i = 0; i < 4; i++)
	{
		V r		= ry(c, i * PI / 2 + .5f);
		float a = cap(r, {.03f, -.34f, 0}, {.23f, -.10f, 0}, .06f, .045f);
		a		= smin(a, cap(r, {.23f, -.10f, 0}, {.20f, .16f, 0}, .045f, .015f), .05f);
		u(h, a, WOOD);
	}
	u(h, ringat(p, .62f, .07f, .035f), GOLD);
	u(h, ringat(p, -.1f, .06f, .03f), GOLD);
	u(h, grip(p, -.38f, .22f, .062f), LEATHER);
}
void wand(V p, H& h)
{
	u(h, cap(p, {0, -.95f, 0}, {0, .62f, 0}, .095f, .05f) + .008f * sinf(p.y * 24 + 2 * atan2f(p.z, p.x)), DARK);
	u(h, grip(p, -.68f, .25f, .10f), LEATHER);
	for (float y : {-.40f, -.95f})
		u(h, ringat(p, y, .09f, .04f), GOLD);
	for (float y : {.18f, .60f})
		u(h, ringat(p, y, .06f, .03f), GOLD);
	V c		= ry(p - V{0, .84f, 0}, .4f);
	float k = (fabsf(c.x) + fabsf(c.z)) * .72f + fabsf(c.y) * .42f - .115f;
	u(h, k * .9f, GEMC);
	for (int i = 0; i < 3; i++)
	{
		V r = ry(p - V{0, .7f, 0}, i * 2.09f + .4f);
		u(h, cap(r, {.05f, -.1f, 0}, {.15f, .10f, 0}, .035f, .012f), GOLD);
	}
	u(h, sph(p + V{0, 1.04f, 0}, .09f), GEMC);
}
V longbow_at(V p)
{
	return diag_flat(p - V{.17f, -.17f, 0});
}
void longbow(V p, H& h)
{
	const float R = 1.4f, c = 1.05f;
	float y = fabsf(p.y), a = len2(len2(p.x + c, p.y) - R, p.z) - mix(.062f, .028f, cl(y / 1.1f));
	u(h, max(a, y - 1.12f) * .9f, WOOD);
	float tx = sqrtf(R * R - 1.12f * 1.12f) - c;
	V q{p.x, y, p.z};
	u(h, cap(q, {tx, 1.10f, 0}, {tx - .10f, 1.19f, 0}, .042f, .03f), GOLD);
	u(h, cap(q, {tx - .01f, 0, 0}, {tx - .01f, 1.12f, 0}, .014f, .014f), PARCH);
	u(h, max(len2(len2(p.x + c, p.y) - R, p.z) - .080f - .008f * sinf(p.y * 60), y - .18f), LEATHER);
	u(h, max(len2(len2(p.x + c, p.y) - R, p.z) - .088f, fabsf(y - .21f) - .025f), GOLD);
	u(h, max(len2(len2(p.x + c, p.y) - R, p.z) - .070f, fabsf(y - .66f) - .025f), GOLD);
}
V crossbow_at(V p)
{
	return ry(rx(rz(p, PI / 4), -.35f), .25f);
}
void crossbow(V p, H& h)
{
	u(h, box(p + V{0, .1f, .02f}, {.075f, .85f, .08f}, .03f), WOOD);
	u(h, box(p + V{0, .75f, .05f}, {.10f, .24f, .10f}, .05f), WOOD);
	const float R = .95f;
	V b			  = p - V{0, .62f - R, 0};
	float x		  = fabsf(p.x),
		  d		  = max(max(len2(b.x, b.y) - R - .045f, R - .045f - len2(b.x, b.y)), fabsf(p.z) - mix(.075f, .04f, x));
	d			  = max(max(d, x - .80f), -b.y);
	u(h, d * .9f, DARK);
	float ty = .62f - R + sqrtf(R * R - .79f * .79f);
	V q{x, p.y, p.z};
	u(h, cap(q, {.78f, ty, 0}, {.0f, -.02f, .09f}, .016f, .016f), PARCH);
	u(h, torz(p - V{0, .87f, 0}, .13f, .032f), DARK);
	u(h, cap(p, {0, -.02f, .11f}, {0, .72f, .11f}, .028f, .028f), WOOD);
	u(h, cap(p, {0, .72f, .11f}, {0, .90f, .11f}, .055f, .005f), STEEL);
	u(h, cyl(rx(p - V{0, -.05f, .09f}, PI / 2), .035f, .085f, .01f), GOLD);
	u(h, box(p - V{0, .55f, .02f}, {.10f, .05f, .10f}, .02f), GOLD);
	u(h, cap(p, {.05f, -.25f, -.05f}, {.24f, -.55f, -.10f}, .03f, .025f), DARK);
}
V arrows_at(V p)
{
	return diag_flat(p * 1.08f);
}
void arrows(V p, H& h)
{
	for (int i = 0; i < 5; i++)
	{
		V o = p - V{0, -.35f, 0};
		o	= rz(o, (i - 2) * .13f);
		V q = o - V{0, .35f, (i % 2) * .09f};
		q.y -= (i % 2) * -.10f;
		u(h, cap(q, {0, -1.05f, 0}, {0, .95f, 0}, .026f, .026f), WOOD);
		u(h, blade(q, .88f, 1.20f, .085f, .07f, .035f, .35f), STEEL);
		float a = max(fabsf(q.y + .82f) - .22f, fabsf(q.x) - .085f - .12f * cl(-q.y - .85f));
		a		= max(a + (q.y + .6f) * .2f * (q.y > -.65f), fabsf(q.z) - .012f);
		u(h, a * .8f, i % 2 ? TINT2 : FOAM);
	}
	u(h, box(p + V{0, .35f, -.04f}, {.13f, .06f, .12f}, .05f), LEATHER);
}
void pickaxe(V p, H& h)
{
	u(h, cap(p, {0, -1.15f, 0}, {0, .82f, 0}, .070f, .058f), WOOD);
	const float R = 1.05f;
	V q			  = p - V{0, .66f - R, 0};
	float x = fabsf(p.x), r = len2(q.x, q.y);
	float t = mix(.10f, .012f, cl(x / .80f));
	float d = max(max(fabsf(r - R) - t, fabsf(p.z) - t), max(x - .80f, -q.y));
	u(h, d * .8f, STEEL);
	u(h, box(p - V{0, .66f, 0}, {.11f, .14f, .115f}, .03f), DARK);
	u(h, grip(p, -.88f, .16f, .08f), LEATHER);
}

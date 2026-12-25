// Potions beyond the first two, papers, food, light and oddments.
#pragma once
#include "sdf.h"
V tube_at(V p)
{
	return ry(rz(p, PI / 5), 0);
}
void tube(V p, H& h)
{
	float d = cap(p, {0, -.72f, 0}, {0, .45f, 0}, .25f, .25f);
	d		= max(d, p.y - .52f);
	u(h, d, GLASS);
	V t = p - V{0, .54f, 0};
	u(h, tor(t, .24f, .05f), GLASS);
	u(h, cyl(p - V{0, .68f, 0}, .17f, .20f, .04f), CORK);
	for (float y : {.36f, -.52f})
	{
		V r = p;
		r.y -= y;
		u(h, tor(r, .255f, .035f), GOLD);
	}
}
V squat_at(V p)
{
	return rx(p, -.28f);
}
void squat(V p, H& h)
{
	float d = ell(p + V{0, .30f, 0}, {.74f, .46f, .60f});
	d		= smin(d, cyl(p - V{0, .32f, 0}, .30f, .14f, .02f), .22f);
	d		= max(d, -(p.y + .68f));
	u(h, d * .9f, GLASS);
	V t = p - V{0, .62f, 0};
	u(h, tor(t, .15f, .05f), GLASS);
	u(h, cyl(p - V{0, .74f, 0}, .13f, .115f, .03f), CORK);
	for (float s : {-1.f, 1.f})
	{
		V q = p - V{s * .24f, .28f, 0};
		u(h, torz(q, .14f, .038f), GOLD);
	}
	V n = p - V{0, .12f, 0};
	u(h, tor(n, .19f, .04f), GOLD);
	V l = p - V{0, -.34f, .58f};
	u(h, box(rx(l, -.15f), {.24f, .17f, .035f}, .02f), PARCH);
	for (float y : {.06f, -.01f, -.08f})
		u(h, box(rx(l, -.15f) - V{y < 0 ? -.04f : 0, y, .03f}, {y < -.05f ? .10f : .16f, .014f, .012f}), VOID);
}
V map_at(V p)
{
	return ry(rx(rz(p, -.12f), .2f), .2f);
}
void chart(V p, H& h)
{
	V q = p;
	q.z += .05f * sinf(p.y * 5) + .04f * sinf(p.x * 4);
	float e = .015f * sinf(p.y * 23) + .01f * sinf(p.y * 41);
	u(h, box(q, {.66f + e, .74f, .022f}, .01f) * .8f, MAPP);
	for (float s : {-1.f, 1.f})
	{
		V r = q - V{0, s * .78f, .07f};
		V k{r.y, r.x, r.z};
		float R = len2(k.x, k.z);
		u(h, max(cyl(k, .70f, .10f, .02f), -(max(fabsf(R - .055f) - .012f, .66f - fabsf(k.y)))), PARCH);
	}
}
V letter_at(V p)
{
	return ry(rx(rz(p, -.2f), -.2f), .25f);
}
void letter(V p, H& h)
{
	u(h, box(p, {.88f, .60f, .035f}, .02f), ENVELOPE);
	V s		= p - V{0, -.08f, .05f};
	float a = atan2f(s.y, s.x);
	float w = ell(s, {.19f + .014f * sinf(a * 7), .19f + .012f * sinf(a * 5), .06f});
	w		= max(w, -torz(s - V{0, 0, .06f}, .115f, .018f));
	u(h, w, WAXP);
	u(h, box(rz(s - V{0, 0, .055f}, PI / 4), {.022f, .07f, .02f}, .01f), WAXP);
	u(h, box(rz(s - V{0, 0, .055f}, -PI / 4), {.022f, .07f, .02f}, .01f), WAXP);
}
float flame(V p, float s)
{
	p = p * (1 / s);
	p.x += .06f * sinf(p.y * 6 + 1);
	float d = cap(p, {0, 0, 0}, {.02f, .85f, 0}, .30f, .01f);
	d		= smin(d, cap(p, {-.14f, .0f, 0}, {-.24f, .50f, 0}, .19f, .01f), .1f);
	d		= smin(d, cap(p, {.15f, 0, 0}, {.26f, .40f, .05f}, .18f, .01f), .1f);
	return d * s * .8f;
}
V torch_at(V p)
{
	return rz(p * 1.08f, .45f);
}
void torch(V p, H& h)
{
	u(h, cap(p, {0, -1.12f, 0}, {0, .1f, 0}, .065f, .10f), WOOD);
	float a = atan2f(p.z, p.x);
	u(h, (cap(p, {0, .02f, 0}, {0, .24f, 0}, .15f, .19f) - .015f * sinf(p.y * 40 + a * 2)) * .8f, LEATHER);
	V t = p;
	t.y += .06f;
	u(h, tor(t, .13f, .04f), DARK);
	V f = rz(p - V{0, .36f, 0}, -.45f);
	u(h, flame(f, .82f), FLAME);
	u(h, (cap(p, {0, -.95f, 0}, {0, -.62f, 0}, .085f, .085f) - .008f * sinf(p.y * 60)) * .9f, LEATHER);
}
V stand_at(V p)
{
	return ry(rx(p, -.25f), .4f);
}
void lantern(V p, H& h)
{
	u(h, cyl(p + V{0, .08f, 0}, .38f, .33f, .06f), GLOW);
	u(h, cyl(p + V{0, .60f, 0}, .11f, .47f, .04f), DARK);
	u(h, cyl(p + V{0, .74f, 0}, .06f, .53f, .03f), DARK);
	V q		= p - V{0, .42f, 0};
	float R = len2(p.x, p.z);
	u(h, max(R * .62f + q.y * .78f - .26f, -(q.y + .08f)), DARK);
	u(h, cyl(q + V{0, .08f, 0}, .035f, .48f, .02f), GOLD);
	u(h, cyl(q - V{0, .27f, 0}, .06f, .13f, .02f), GOLD);
	for (int i = 0; i < 6; i++)
	{
		V r = ry(p, i * PI / 3 + .3f);
		u(h, cap(r, {.40f, -.52f, 0}, {.40f, .36f, 0}, .032f, .032f), DARK);
	}
	V t = p;
	t.y += .10f;
	u(h, tor(t, .40f, .026f), DARK);
	u(h, torz(ry(p, -.4f) - V{0, .83f, 0}, .15f, .035f), DARK);
}
V rope_at(V p)
{
	return rx(p, -.75f);
}
void rope(V p, H& h)
{
	for (int i = 0; i < 4; i++)
	{
		V q = p - V{.03f * (i % 2), -.27f + .17f * i, .02f * (i % 3)};
		u(h, tor(q, .66f - .015f * i, .105f), ROPE);
		u(h, tor(q - V{0, .02f, 0}, .48f, .10f), ROPE);
	}
	for (float a : {-.9f, 2.2f})
		u(h, torz(ry(p, a) - V{.57f, 0, 0}, .33f, .06f), LEATHER);
	u(h, cap(p, {.45f, .30f, .52f}, {.86f, .05f, .74f}, .10f, .09f), ROPE);
}
V bread_at(V p)
{
	return ry(rx(rz(p, .35f), -.45f), .1f);
}
void bread(V p, H& h)
{
	float d = ell(p, {.96f, .40f, .48f});
	d		= smin(d, box(p + V{0, .20f, 0}, {.68f, .12f, .32f}, .1f), .2f);
	for (int i = -2; i <= 2; i++)
	{
		V q = ry(p - V{i * .30f, .42f - .05f * i * i, .0f}, .5f);
		d	= max(d, -ell(q, {.055f, .11f, .34f}));
	}
	u(h, d * .8f, BREAD);
}
V cheese_at(V p)
{
	return ry(rx(p, -.45f), -.55f);
}
void cheese(V p, H& h)
{
	V q			= p + V{.72f, .0f, .12f};
	float d		= cyl(q, .30f, 1.5f, .03f);
	d			= max(d, q.z * .92f - q.x * .39f - .02f);
	d			= max(d, -q.z * .92f - q.x * .39f - .02f);
	float rind	= d;
	const V o[] = {{.55f, .08f, .36f},
				   {.95f, -.10f, .52f},
				   {1.18f, .12f, .60f},
				   {.75f, -.18f, .42f},
				   {.75f, .31f, .05f},
				   {1.12f, .32f, -.18f},
				   {1.10f, .31f, .22f},
				   {.40f, -.08f, .28f}};
	int i		= 0;
	for (V c : o)
		d = max(d, -sph(q - c, i++ % 3 ? .10f : .14f));
	u(h, d * .9f, CHEESE);
	u(h, max(rind - .012f, 1.42f - len2(q.x, q.z)), MEAT);
}
V apple_at(V p)
{
	return rx(rz(p, -.12f), -.42f);
}
void apple(V p, H& h)
{
	V q		= p;
	float s = 1 + .10f * p.y;
	q.x /= s;
	q.z /= s;
	u(h, tor(q + V{0, .10f, 0}, .27f, .47f) * .85f, APPLE);
	u(h, cap(p, {0, .10f, 0}, {.08f, .68f, 0}, .04f, .05f), WOOD);
	V l = rz(p - V{.30f, .60f, .05f}, -.35f);
	l.y += .5f * l.x * l.x;
	u(h, max(ell(l, {.27f, .05f, .13f}), -1.f) * .7f, LEAF);
}
V mug_at(V p)
{
	return ry(rx(p + V{.12f, .05f, 0}, -.32f), -.25f);
}
void ale(V p, H& h)
{
	float R = len2(p.x, p.z), r = .52f - .06f * p.y;
	u(h, max(R - r, fabsf(p.y + .08f) - .62f) * .9f, PLANK);
	for (float y : {-.55f, .32f})
	{
		V t = p;
		t.y -= y;
		u(h, max(fabsf(R - (.52f - .06f * y)) - .04f, fabsf(t.y) - .055f), DARK);
	}
	V q		= p - V{.56f, -.10f, 0};
	float d = len2(max(fabsf(len2(q.x * 1.1f, q.y) - .29f) - .02f, 0.f), max(fabsf(q.z) - .04f, 0.f)) - .035f;
	u(h, max(d, .48f - p.x) * .85f, WOOD);
	float f = ell(p - V{0, .56f, 0}, {.48f, .15f, .48f});
	for (int i = 0; i < 8; i++)
	{
		float a = i * .785f;
		f		= smin(
			f, sph(p - V{cosf(a) * .36f, .60f + .05f * h3(i, 2, 3), sinf(a) * .36f}, .15f + .05f * h3(i, 1, 1)), .06f);
	}
	f = smin(f, cap(p, {-.30f, .55f, .42f}, {-.32f, .22f, .47f}, .09f, .07f), .08f);
	u(h, f * .9f, FOAM);
}
V drumstick_at(V p)
{
	return rz(p, PI / 4);
}
void drumstick(V p, H& h)
{
	float d = smin(ell(p - V{0, .42f, 0}, {.50f, .60f, .42f}), cap(p, {0, 0, 0}, {0, -.38f, 0}, .24f, .13f), .30f);
	u(h, (d + .03f * ns(p * 6.f)) * .85f, MEAT);
	float b = cap(p, {0, -.3f, 0}, {0, -1.0f, 0}, .085f, .08f);
	for (float s : {-1.f, 1.f})
		b = smin(b, sph(p - V{s * .09f, -1.08f, 0}, .115f), .05f);
	u(h, b, BONE);
}
void mushroom(V p, H& h)
{
	auto one = [&](V o, float s, float t) {
		V q		= rz(p - o, t) * (1 / s);
		float a = atan2f(q.z, q.x);
		u(h,
		  (smin(cap(q, {0, -.75f, 0}, {0, .1f, 0}, .20f, .13f), sph(q + V{0, .72f, 0}, .23f), .15f)) * s * .9f,
		  FOAM);
		float c = ell(q - V{0, .05f, 0}, {.66f, .55f, .66f});
		u(h, max(c, -q.y + .04f - .10f * len2(q.x, q.z)) * s * .85f, SHROOM);
		u(h, max(max(len2(q.x, q.z) - .58f, fabsf(q.y - .08f) - .03f), -1.f) * s + .003f * sinf(a * 30), PARCH);
		const V d[] = {{0, 1, .45f},
					   {.6f, .75f, .5f},
					   {-.55f, .8f, .45f},
					   {.15f, .42f, .9f},
					   {-.5f, .30f, .8f},
					   {.75f, .32f, .7f},
					   {-.95f, .35f, .3f}};
		for (V k : d)
		{
			V n = norm(k);
			V c0{n.x * .66f, .05f + n.y * .55f, n.z * .66f};
			u(h, sph(q - c0 * .985f, .085f) * s, FOAM);
		}
	};
	one({.12f, .10f, 0}, 1.02f, -.06f);
	one({-.55f, -.38f, .35f}, .52f, .28f);
}
V skull_at(V p)
{
	return ry(rx(p, .12f), .42f);
}
void skull(V p, H& h)
{
	float x = fabsf(p.x);
	V q{x, p.y, p.z};
	float d = ell(p - V{0, .25f, -.08f}, {.60f, .58f, .70f});
	d		= smin(d, box(p - V{0, -.22f, .24f}, {.35f, .26f, .28f}, .12f), .18f);
	d		= smin(d, ell(q - V{.36f, -.08f, .36f}, {.16f, .10f, .18f}), .08f);
	d		= smin(d, box(p - V{0, -.62f, .26f}, {.28f, .13f, .24f}, .08f), .06f);
	d		= max(d, -ell(q - V{.24f, .08f, .58f}, {.165f, .165f, .22f}));
	float n = max((x + (p.y + .13f) * .5f - .075f) * .85f, max(-(p.y + .27f), .3f - p.z));
	d		= max(d, -n);
	d		= max(d, -box(p - V{0, -.50f, .5f}, {.27f, .022f, .2f}));
	u(h, d * .85f, BONE);
	u(h, ell(q - V{.24f, .08f, .44f}, {.18f, .18f, .16f}), VOID);
	u(h, box(p - V{0, -.19f, .43f}, {.09f, .09f, .06f}), VOID);
	u(h, box(p - V{0, -.50f, .42f}, {.26f, .03f, .07f}), VOID);
	for (int i = -2; i <= 2; i++)
		u(h, box(p - V{i * .105f, -.50f, .50f}, {.008f, .10f, .055f}), VOID);
}
void warhorn(V p, H& h)
{
	V o = p + V{-.02f, -.22f, 0};
	V prev{};
	float pr = 0;
	for (int i = 0; i <= 12; i++)
	{
		float t = i / 12.f, a = mix(2.95f, 6.1f, t), R = mix(.86f, .74f, t);
		V c{cosf(a) * R, sinf(a) * R, 0};
		float r = .05f + .25f * powf(t, 1.5f);
		if (i)
		{
			float d = cap(o, prev, c, pr, r);
			u(h, i == 12 ? max(d, dot(o - c, norm(c - prev))) : d, i <= 1 || i == 6 || i >= 12 ? GOLD : TINT);
			if (i == 12)
			{
				V n		= norm(c - prev);
				V q		= o - c;
				float k = dot(q, n);
				V pl	= q - n * k;
				u(h, max(len(pl) - .235f, fabsf(k) - .012f), VOID);
			}
		}
		prev = c;
		pr	 = r;
	}
}
V lute_at(V p)
{
	return ry(rz(p * 1.08f, PI / 4), .35f);
}
void lute(V p, H& h)
{
	V b		= p + V{0, .55f, 0};
	float d = smin(ell(b, {.52f, .56f, .34f}), cap(b, {0, .3f, -.04f}, {0, .80f, -.02f}, .26f, .07f), .25f);
	d		= max(d, p.z - .06f);
	u(h, d * .9f, WOOD);
	u(h, max(max(d - .012f, .035f - p.z), p.z - .075f), CORK);
	u(h, box(p - V{0, .50f, .05f}, {.075f, .50f, .045f}, .02f), DARK);
	u(h, max(len2(b.x, b.y - .12f) - .15f, fabsf(p.z - .075f) - .012f), VOID);
	u(h, torz(b - V{0, .12f, .08f}, .165f, .022f), GOLD);
	V k = rx(p - V{0, 1.06f, .0f}, .5f);
	u(h, box(k - V{0, .10f, 0}, {.10f, .17f, .05f}, .02f), WOOD);
	for (float y : {.02f, .18f})
		for (float s : {-1.f, 1.f})
			u(h, cap(k, {s * .1f, y, 0}, {s * .22f, y, 0}, .025f, .04f), GOLD);
	u(h, box(b - V{0, -.30f, .09f}, {.17f, .03f, .03f}, .01f), DARK);
	for (float s : {-.045f, 0.f, .045f})
		u(h, cap(p, {s, -.85f, .115f}, {s, 1.0f, .11f}, .009f, .009f), FOAM);
	for (int i = 0; i < 5; i++)
		u(h, box(p - V{0, .20f + .16f * i, .095f}, {.078f, .010f, .012f}), GOLD);
}
V hourglass_at(V p)
{
	return ry(rx(rz(p, -.1f), -.22f), .4f);
}
void hourglass(V p, H& h)
{
	float y = fabsf(p.y), R = len2(p.x, p.z), r = .06f + .38f * ss(0, .42f, y);
	u(h, max((R - r) * .6f, y - .68f), HOURGLASS);
	for (float s : {-1.f, 1.f})
	{
		u(h, cyl(p - V{0, s * .76f, 0}, .085f, .60f, .04f), WOOD);
		V t = p;
		t.y -= s * .67f;
		u(h, tor(t, .48f, .035f), GOLD);
	}
	for (int i = 0; i < 4; i++)
	{
		V q = ry(p, i * PI / 2 + PI / 4);
		u(h, cap(q, {.50f, -.7f, 0}, {.50f, .7f, 0}, .042f, .042f), GOLD);
		u(h, sph(q - V{.50f, 0, 0}, .07f), GOLD);
	}
	V t = p;
	u(h, tor(t, .07f, .035f), GOLD);
}
void crystal_ball(V p, H& h)
{
	u(h, sph(p - V{0, .22f, 0}, .68f), CRYSTAL);
	V t = p + V{0, .32f, 0};
	u(h, tor(t, .46f, .07f), GOLD);
	float R = len2(p.x, p.z);
	u(h, max((R - .30f - 1.1f * (p.y + .62f) * (p.y + .62f)) * .7f, fabsf(p.y + .56f) - .24f), GOLD);
	u(h, cyl(p + V{0, .84f, 0}, .07f, .56f, .04f), GOLD);
	for (int i = 0; i < 5; i++)
	{
		V q = ry(p, i * 2 * PI / 5);
		u(h, cap(q, {.46f, -.32f, 0}, {.70f, .02f, 0}, .06f, .02f), GOLD);
		u(h, sph(q - V{.53f, -.80f, 0}, .06f), GOLD);
	}
}
void candle(V p, H& h)
{
	float n = .02f * sinf(atan2f(p.z, p.x) * 5 + p.y * 3);
	u(h, (cyl(p + V{0, .20f, 0}, .42f, .19f, .05f) - n) * .85f, FOAM);
	for (int i = 0; i < 4; i++)
	{
		V q = ry(p, i * 1.7f + .8f);
		u(h, cap(q, {.18f, .17f, 0}, {.21f, -.10f - .09f * i, 0}, .045f, .06f), FOAM);
	}
	float R = len2(p.x, p.z);
	u(h, max((fabsf(p.y + .70f - .5f * R * R) - .035f) * .75f, R - .66f), GOLD);
	u(h, cyl(p + V{0, .58f, 0}, .12f, .25f, .03f), GOLD);
	V t = p + V{0, .48f, 0};
	u(h, tor(t, .66f, .04f), GOLD);
	u(h, torz(p - V{.80f, -.50f, 0}, .15f, .045f), GOLD);
	u(h, cap(p, {0, .2f, 0}, {.01f, .34f, 0}, .02f, .02f), VOID);
	V f		= p - V{0, .42f, 0};
	float d = cap(f, {0, 0, 0}, {.01f, .42f, 0}, .125f, .008f);
	u(h, d, FLAME);
}
V quill_at(V p)
{
	return ry(rx(p, -.2f), .1f);
}
void quill(V p, H& h)
{
	V b		= p - V{-.30f, -.55f, 0};
	float d = smin(cyl(b, .24f, .40f, .10f), cyl(b - V{0, .30f, 0}, .10f, .20f, .03f), .08f);
	u(h, d, GLASS);
	V t = b - V{0, .40f, 0};
	u(h, tor(t, .19f, .055f), GOLD);
	u(h, cyl(b - V{0, .40f, 0}, .012f, .17f), VOID);
	V q = rz(p - V{-.26f, -.15f, .02f}, .62f);
	q.x += .20f * q.y * q.y - .1f * q.y;
	float s = cl((q.y - .28f) / 1.05f), w = .19f * powf(sinf(PI * powf(s, .7f)), .7f) + .003f;
	float cut = .02f * fabsf(sinf(q.y * 26 - fabsf(q.x) * 14));
	u(h,
	  max(max(fabsf(q.x) - w + cut, fabsf(q.z) - .02f - .05f * (.2f - fabsf(q.x))), fabsf(q.y - .76f) - .48f) * .7f,
	  FOAM);
	u(h, max(len2(q.x, q.z - .03f) - .02f, fabsf(q.y - .45f) - .62f) * .8f, HORN);
}
V horseshoe_at(V p)
{
	return ry(rx(rz(p, .25f), -.25f), .3f);
}
void horseshoe(V p, H& h)
{
	V q{p.x * 1.12f, p.y - .08f, p.z};
	float R = len2(q.x, q.y);
	float d = q.y > -.0f ? fabsf(R - .66f) - .15f : fabsf(fabsf(q.x) - .66f + .22f * q.y * q.y) - .15f;
	d		= max(max(d, fabsf(p.z) - .07f), -(p.y + .84f));
	d = max(d, -max(fabsf(fabsf(q.y > 0 ? R - .66f : fabsf(q.x) - .66f + .22f * q.y * q.y)) - .028f, .045f - p.z));
	u(h, d * .75f, DARK);
	V k{fabsf(q.x), q.y, q.z};
	for (int i = 0; i < 4; i++)
	{
		float a = .15f + i * .36f;
		if (i == 0)
			a = -.35f;
		V c = a > 0 ? V{cosf(a) * .66f, sinf(a) * .66f, .05f} : V{.64f, a, .05f};
		u(h, sph(k - c, .055f), SILVER);
	}
}

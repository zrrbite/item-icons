// The original twelve.
#pragma once
#include "sdf.h"
std::vector<V> CH;	   // amulet chain links: position
std::vector<float> CA; // and angle
V sword_at(V p)
{
	return ry(rz(p, PI / 4), .35f);
}
void sword(V p, H& h)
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
V battleaxe_at(V p)
{
	return ry(rz(p, PI / 5), .3f);
}
void battleaxe(V p, H& h)
{
	u(h, cap(p, {0, -1.12f, 0}, {0, .92f, 0}, .062f, .055f), WOOD);
	V q = p;
	q.y -= .50f;
	float x	 = fabsf(q.x);
	float d	 = len2(x + .02f, q.y) - .70f;
	d		 = max(d, (fabsf(q.y) - (.12f + .95f * x * x)) * .62f);
	float th = mix(.085f, .004f, cl(x / .69f));
	d		 = max(d, (fabsf(q.z) - th) * .95f);
	u(h, d, EDGE);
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
V morningstar_at(V p)
{
	return ry(rz(p, PI / 4), .2f);
}
void morningstar(V p, H& h)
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
V shield_at(V p)
{
	return ry(rx(p, .12f), .38f);
}
void shield(V p, H& h)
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
V helm_at(V p)
{
	return ry(rx(p, .12f), .45f);
}
void helm(V p, H& h)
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
V flask_at(V p)
{
	return rx(rz(p, -.12f), .22f);
}
void flask(V p, H& h)
{
	V b		= p + V{0, .28f, 0};
	float d = sph(b, .62f);
	d		= smin(d, cyl(p - V{0, .42f, 0}, .24f, .17f, .02f), .18f);
	d		= max(d, -(b.y + .55f));
	u(h, d, GLASS);
	u(h, tor(p - V{0, .66f, 0}, .18f, .055f), GLASS);
	u(h, cyl(p - V{0, .80f, 0}, .15f, .145f, .03f), CORK);
	u(h, tor(p - V{0, .36f, 0}, .185f, .035f), LEATHER);
}
V vial_at(V p)
{
	return rx(rz(p, .12f), .22f);
}
void vial(V p, H& h)
{
	V b		= p + V{0, .1f, 0};
	float r = mix(.50f, .15f, ss(-.75f, .62f, b.y));
	float d = max((len2(b.x, b.z) - r) * .85f, fabsf(b.y) - .80f);
	d		= smin(d, tor(b + V{0, .72f, 0}, .40f, .09f), .08f);
	u(h, d, GLASS);
	u(h, tor(b - V{0, .70f, 0}, .16f, .055f), GOLD);
	u(h, cyl(b - V{0, .80f, 0}, .07f, .13f, .02f), GOLD);
	u(h, sph(b - V{0, .95f, 0}, .13f), GEMC);
	u(h, tor(b + V{0, .80f, 0}, .45f, .055f), GOLD);
	u(h, tor(b - V{0, .26f, 0}, .235f, .035f), GOLD);
}
V scroll_at(V p)
{
	return ry(rz(p, PI / 3.4f), 0);
}
void scroll(V p, H& h)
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
V tome_at(V p)
{
	return ry(rx(rz(p * 1.12f, -.10f), -.50f), .48f);
}
void tome(V p, H& h)
{
	u(h, box(p - V{.03f, 0, 0}, {.60f, .77f, .17f}, .01f), PAGES);
	for (float z : {-.2f, .2f})
		u(h, box(p - V{0, 0, z}, {.68f, .84f, .045f}, .03f), TINT);
	V s = p + V{.62f, 0, 0};
	s.x *= 1.3f;
	u(h, cyl(s, .84f, .235f, .03f) * .77f, TINT);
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
	u(h, gemcut(g - V{0, 0, .02f}, .20f, .10f), GEMC);
	for (int i = 0; i < 4; i++)
	{
		V r = rz(g, i * PI / 2);
		u(h, ell(r - V{0, .38f, 0}, {.045f, .11f, .03f}), GOLD);
	}
	u(h, box(p - V{.68f, 0, 0}, {.035f, .10f, .25f}, .02f), GOLD);
}
V ring_at(V p)
{
	return ry(rx(p, .5f), .45f);
}
void ring(V p, H& h)
{
	V q		= p + V{0, .25f, 0};
	float R = len2(q.x, q.y);
	float d = len2((R - .62f) * 1.25f, q.z * .72f) - .105f - .03f * ss(-.1f, .6f, q.y);
	u(h, d * .75f, GOLD);
	V t = p - V{0, .46f, 0};
	V g = rx(t - V{0, .06f, .05f}, .85f); // stone leans toward the viewer
	u(h, cyl(t + V{0, .03f, 0}, .08f, .20f + .10f * cl(t.y * 4 + .5f), .02f) * .8f, GOLD);
	u(h, gemcut(g - V{0, 0, .10f}, .36f, .17f), GEMC);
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
V amulet_at(V p)
{
	return p;
}
void amulet(V p, H& h)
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
V pouch_at(V p)
{
	return rx(p, .25f);
}
void pouch(V p, H& h)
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
// Evenly spaced links along a teardrop loop.
void build_chain()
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

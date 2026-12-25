// Raymarches every item in items.h into raw RGBA files.
// usage: render --list | render <size> <outdir> [item...]
#include "items.h"

const Item* cur;
Look L;
V loc(V p)
{
	return cur->loc(p);
}
H map(V w)
{
	H h{1e9, 0};
	cur->model(loc(w), h);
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
V shade(V p, int m)
{
	V n = nrm(p), v{0, 0, 1}, o = loc(p);
	V al{.5f, .5f, .5f};
	float metal = 0, gl = 30, sp = .3f;
	bool glass = false, gem = false, big = false;
	float f = fbm(o * 7), ff = fbm(o * 22);
	switch (m)
	{
	case STEEL:
		al	  = {.78f, .81f, .88f};
		al	  = al * (.72f + .4f * fbm({o.x * 26, o.y * 4, o.z * 26}));
		metal = 1;
		gl	  = 50;
		sp	  = .9f;
		break;
	case EDGE: // dark forged cheek, bright where the blade thins out at z = 0
		al	  = V{.78f, .81f, .88f} * (.72f + .4f * fbm({o.x * 26, o.y * 4, o.z * 26}));
		al	  = al * mix(.92f, .40f + .22f * f, ss(.012f, .024f, fabsf(o.z) + .004f * ff));
		metal = 1;
		gl	  = 50;
		sp	  = .4f;
		break;
	case SILVER:
		al	  = V{.90f, .93f, 1.f} * (.70f + .42f * ff);
		metal = 1;
		gl	  = 45;
		sp	  = .9f;
		break;
	case MAIL:
	{
		float row = floorf(o.y * 13), k = sinf((o.x + o.z * .8f) * 40 + PI * row) * .5f + .5f, l = sinf(o.y * 13 * PI);
		al	  = V{.74f, .77f, .84f} * (.28f + .85f * k * fabsf(l));
		metal = .75f;
		gl	  = 20;
		sp	  = .5f;
		break;
	}
	case PLANK:
	{
		float g = fbm({o.x * 24, o.y * 3, o.z * 24}), c = o.x * 5.5f, e = fabsf(c - floorf(c) - .5f);
		al = mix({.24f, .13f, .06f}, {.62f, .39f, .19f}, g) * (.8f + .35f * h3(floorf(c), 3, 1)) *
			 (1 - .7f * ss(.42f, .47f, e));
		sp = .2f;
		break;
	}
	case TINT:
		al = mix(L.a, L.b, f * .5f + ff * .5f);
		sp = .28f;
		gl = 18;
		break;
	case TINT2:
		al = L.c * (.7f + .5f * f);
		sp = .2f;
		gl = 16;
		break;
	case ROPE:
		al = V{.78f, .62f, .38f} * (.45f + .6f * fabsf(sinf(atan2f(o.z, o.x) * 17 + o.y * 28 + len2(o.x, o.z) * 14)));
		sp = .05f;
		break;
	case MAPP:
	{
		al			= mix({.62f, .46f, .26f}, {.98f, .87f, .62f}, ss(.2f, .65f, f));
		float coast = fabsf(o.x + .22f + .13f * sinf(o.y * 7) + .06f * sinf(o.y * 17));
		if (coast < .022f)
			al = al * .35f;
		float path = fabsf(o.y - .05f - .22f * sinf(o.x * 6 + .6f));
		if (path < .03f && o.x > -.05f && o.x < .36f && sinf(o.x * 50) > -.2f)
			al = {.40f, .14f, .08f};
		V x{o.x - .40f, o.y - .30f, 0};
		if (max(fabsf(x.x), fabsf(x.y)) < .10f && fabsf(fabsf(x.x) - fabsf(x.y)) < .035f)
			al = {.70f, .06f, .05f};
		sp = .05f;
		break;
	}
	case ENVELOPE:
	{
		al		   = mix({.74f, .62f, .42f}, {.98f, .91f, .72f}, ss(.2f, .65f, f));
		float seam = o.y - (-.10f + .60f * fabsf(o.x) / .8f), low = o.y - (-.02f - .5f * fabsf(o.x) / .8f);
		if (fabsf(seam) < .022f)
			al = al * .45f;
		else if (seam < 0 && fabsf(low) < .016f)
			al = al * .65f;
		sp = .05f;
		break;
	}
	case WAXP:
		al = {.70f, .07f, .06f};
		sp = .6f;
		gl = 30;
		break;
	case BONE:
		al = mix({.52f, .42f, .27f}, {.95f, .89f, .72f}, ss(.15f, .6f, f * .6f + ff * .4f));
		sp = .2f;
		gl = 20;
		break;
	case BREAD:
		al = mix({.45f, .22f, .07f}, {.88f, .58f, .25f}, ss(.2f, .7f, f + .25f * (o.y)));
		sp = .12f;
		gl = 12;
		break;
	case CHEESE:
		al = V{.98f, .76f, .24f} * (.85f + .2f * f);
		sp = .2f;
		gl = 14;
		break;
	case APPLE:
		al = mix(
			{.72f, .05f, .05f}, {.86f, .62f, .16f}, ss(.52f, .75f, fbm({o.x * 9, o.y * 1.5f, o.z * 9}) + .15f * o.y));
		sp = .7f;
		gl = 40;
		break;
	case LEAF:
		al = mix({.10f, .26f, .06f}, {.34f, .58f, .16f}, ff);
		sp = .2f;
		break;
	case MEAT:
		al = mix({.32f, .12f, .05f}, {.76f, .38f, .15f}, f * .6f + ff * .4f);
		sp = .5f;
		gl = 24;
		break;
	case FOAM:
		al = V{.98f, .94f, .82f} * (.85f + .2f * ff);
		sp = .1f;
		break;
	case SHROOM:
		al = V{.74f, .09f, .05f} * (.75f + .4f * f);
		sp = .5f;
		gl = 30;
		break;
	case FLAME:
	{
		float k = cl(n.z * 1.15f - .1f - .22f * f);
		V c		= mix(V{.80f, .13f, .02f}, V{1.05f, .55f, .06f}, ss(.15f, .55f, k));
		return mix(c, V{1.3f, 1.15f, .60f}, ss(.6f, .92f, k));
	}
	case GLOW:
		return mix(V{.85f, .38f, .06f},
				   V{1.35f, 1.15f, .62f},
				   ss(.55f, .98f, n.z) * ss(.55f, .05f, fabsf(o.y + .08f))) +
			   V{1, 1, 1} * (.6f * ss(.93f, .965f, dot(n, norm({-.62f, .22f, .75f}))));
	case CRYSTAL:
	{
		float w = fbm({o.x * 4 + 2 * f, o.y * 4, 5}), rim = powf(1 - cl(n.z), 2);
		V c = mix(L.a, L.b, ss(.3f, .7f, w)) +
			  L.gem * (.9f * ss(.55f, .8f, w) + .8f * powf(max(dot(n, norm({.5f, -.6f, .6f})), 0.f), 3));
		return c * (1 - .5f * rim) + env(n * (2 * n.z) - v) * (.12f + .4f * rim) +
			   V{1, 1, 1} * (.8f * ss(.93f, .96f, dot(n, norm({-.55f, .5f, .67f}))));
	}
	case HOURGLASS:
	{
		bool sand = o.y < -.26f + .05f * n.z || (o.y > .06f && o.y < .34f) || (fabsf(o.x) < .03f && o.y < .1f);
		al		  = sand ? V{.90f, .68f, .34f} * (.75f + .35f * ff) : V{.34f, .42f, .46f};
		sp		  = .9f;
		gl		  = 60;
		break;
	}
	case DARK:
		al	  = {.42f, .41f, .44f};
		al	  = al * (.65f + .6f * ff);
		metal = .9f;
		gl	  = 30;
		sp	  = .5f;
		break;
	case GOLD:
		al	  = L.trim;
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
	case GEMC:
		al	= L.gem;
		gem = true;
		break;
	case GEMX:
		al	= L.gem;
		gem = big = true;
		break;
	case GLASS:
		al	  = L.liq;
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
		float lv   = L.level;
		float y	   = p.y + .02f * sinf(p.x * 9);
		bool liq   = y < lv;
		float deep = cl(n.z);
		V L2	   = norm({.5f, -.65f, .55f});
		float ca   = powf(max(dot(n, L2), 0.f), 2.2f);
		V hot	   = L.hot;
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
		if (big)
		{
			float a = floorf(atan2f(p.y, p.x) * 8 / PI), q = len2(p.x, p.y);
			sparkle = .10f + .60f * ns(n * 5.3f + V{7, 3, 1}) + .75f * h3(a, q > .20f + .08f * h3(a, 1, 1), 4);
		}
		c = c * (.65f + .8f * sparkle) + V{1, 1, 1} * (powf(nh, 40) * (big ? .28f : .9f)) +
			env(r) * (big ? .13f : .28f);
		return c * mix(.5f, 1.f, ao);
	}
	V dif = al * (V{1.18f, 1.10f, .98f} * (nl * sh) + V{.20f, .21f, .27f} * (ao * (.6f + .4f * n.y)) +
				  V{.16f, .10f, .07f} * (ao * max(n.x, 0.f)));
	V met = al * env(r) * (1.15f * ao * mix(.6f, 1.f, sh)) + al * (.28f * nl * sh) + al * (.05f);
	V c	  = mix(dif, met, metal);
	V sc  = metal > 0 ? mix(V{1, 1, 1}, al, .35f) : V{1, 1, 1};
	return c + sc * (sp * powf(nh, gl) * sh);
}
void render(int N, const std::string& pathname)
{
	const char* path = pathname.c_str();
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
					V q			= shade(p, h.m);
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
	FILE* f = fopen(path, "wb");
	fwrite(img.data(), 1, img.size(), f);
	fclose(f);
}
int main(int c, char** a)
{
	if (c == 2 && !strcmp(a[1], "--list"))
	{
		for (auto& it : ITEMS)
			puts(it.name);
		return 0;
	}
	if (c < 3)
	{
		fprintf(stderr, "usage: render --list | render <size> <outdir> [item...]\n");
		return 1;
	}
	build_chain();
	for (auto& it : ITEMS)
	{
		bool want = c == 3;
		for (int i = 3; i < c; i++)
			want |= !strcmp(a[i], it.name);
		if (!want)
			continue;
		cur = &it;
		L	= it.look;
		render(atoi(a[1]), std::string(a[2]) + "/" + it.name);
	}
}
